import Foundation
import Observation

/// Represents one workout attempt and owns the authoritative jump count.
/// Bluetooth supplies raw cumulative counts; this session handles cadence,
/// fallback estimation, reconciliation, and workout completion.
@Observable
@MainActor
final class WorkoutSession {

    // MARK: - State

    enum State: Equatable {
        case idle
        case armed(target: Int)
        case inProgress(current: Int, target: Int, baseline: Int)
        case summary(WorkoutSummary)
    }

    // MARK: - Observable state

    private(set) var state: State = .idle

    // MARK: - Dependencies

    /// Inject a controllable clock in tests; production defaults to wall time.
    @ObservationIgnored
    private let now: () -> Date

    // MARK: - Counting

    private var jumpRateEstimator = JumpRateEstimator()
    private var lastKnownJumpRate: Double?

    /// The authoritative workout count, independent of BLE counter resets.
    private var workoutCount = 0

    /// The peripheral being observed during an active workout.
    private var peripheral: DiscoveredPeripheral?

    // MARK: - Fallback

    /// Periodically refreshes the displayed count during BLE loss.
    private var fallbackTask: Task<Void, Never>?
    private var fallbackRate: Double?
    private var fallbackStartCount = 0
    private var fallbackStartDate: Date?

    // MARK: - BLE reconciliation

    private var bleAnchorCount: Int?
    private var workoutCountAtBLEAnchor = 0
    private var lastHealthyBLECount: Int?
    private var workoutCountAtLastHealthyBLE = 0
    private var needsBLEReconciliation = false
    
    var isUsingCalculatedCadence: Bool {
        guard case .inProgress = state else {
            return false
        }

        return fallbackRate != nil
    }
    

    // MARK: - Lifecycle

    init(now: @escaping () -> Date = Date.init) {
        self.now = now
    }

    // MARK: - Public API

    func arm(target: Int, peripheral: DiscoveredPeripheral) {
        precondition(target > 0, "Workout target must be positive; got \(target)")
        precondition(state == .idle, "arm() called from non-idle state: \(state)")

        self.peripheral = peripheral
        workoutCount = 0
        lastKnownJumpRate = nil

        bleAnchorCount = nil
        workoutCountAtBLEAnchor = 0
        lastHealthyBLECount = nil
        workoutCountAtLastHealthyBLE = 0
        needsBLEReconciliation = false

        jumpRateEstimator.reset()

        if peripheral.hasValidatedCumulativeCount {
            let baseline = peripheral.repCount
            jumpRateEstimator.record(cumulativeCount: baseline, at: now())

            state = .inProgress(
                current: 0,
                target: target,
                baseline: baseline
            )
        } else {
            state = .armed(target: target)
        }

        observePeripheral()
    }

    func reset() {
        stopFallback()

        bleAnchorCount = nil
        workoutCountAtBLEAnchor = 0
        lastHealthyBLECount = nil
        workoutCountAtLastHealthyBLE = 0
        needsBLEReconciliation = false

        jumpRateEstimator.reset()
        lastKnownJumpRate = nil
        workoutCount = 0
        peripheral = nil
        state = .idle

        print("🏋️ WorkoutSession → idle (reset)")
    }

    // MARK: - Observation

    private func observePeripheral() {
        guard let peripheral else { return }

        withObservationTracking {
            _ = peripheral.hasValidatedCumulativeCount
            _ = peripheral.repCount
            _ = peripheral.connectionState
        } onChange: { [weak self] in
            Task { @MainActor [weak self] in
                self?.handlePeripheralChange()
                self?.observePeripheral()
            }
        }
    }

    // MARK: - Fallback

    private func startFallback(rate: Double) {
        guard rate.isFinite, rate > 0, fallbackTask == nil else { return }

        fallbackRate = rate
        fallbackStartCount = workoutCount
        fallbackStartDate = now()

        print("🏋️ Fallback started (rate: \(rate) jumps/sec, starting count: \(workoutCount))")

        fallbackTask = Task { @MainActor [weak self] in
            while !Task.isCancelled {
                do {
                    try await Task.sleep(nanoseconds: 250_000_000)
                } catch {
                    break
                }

                guard !Task.isCancelled, let self else { break }
                self.updateFallbackCount()
            }
        }
    }

    /// Internal so tests can advance an injected clock and tick immediately.
    /// Production calls this from the fallback task every 250 milliseconds.
    func updateFallbackCount() {
        guard
            let rate = fallbackRate,
            let startDate = fallbackStartDate,
            case .inProgress(_, let target, let baseline) = state
        else {
            if fallbackTask != nil { stopFallback() }
            return
        }

        let elapsed = max(0, now().timeIntervalSince(startDate))
        let estimatedJumps = Int((rate * elapsed).rounded(.down))
        let estimatedCount = fallbackStartCount + estimatedJumps

        workoutCount = max(workoutCount, estimatedCount)
        let current = workoutCount

        if current >= target {
            stopFallback()
            state = .summary(
                WorkoutSummary(
                    resultType: .completed,
                    finalCount: current,
                    target: target
                )
            )
            print("🏋️ WorkoutSession → summary(.completed) via fallback (final: \(current))")
        } else {
            state = .inProgress(
                current: current,
                target: target,
                baseline: baseline
            )
        }
    }

    private func stopFallback() {
        fallbackTask?.cancel()
        fallbackTask = nil
        fallbackRate = nil
        fallbackStartDate = nil
        fallbackStartCount = 0
        print("🏋️ Fallback stopped")
    }

    // MARK: - BLE state processing

    /// Internal for deterministic state-transition tests.
    func handlePeripheralChange() {
        guard let peripheral else { return }

        let peripheralIsHealthy =
            peripheral.connectionState == .ready &&
            peripheral.hasValidatedCumulativeCount

        if !peripheralIsHealthy {
            switch state {
            case .armed(let target):
                if peripheral.connectionState != .ready {
                    state = .summary(
                        WorkoutSummary(
                            resultType: .disconnected,
                            finalCount: 0,
                            target: target
                        )
                    )
                    print("🏋️ WorkoutSession → summary(.disconnected) from .armed")
                }
                return

            case .inProgress:
                if !needsBLEReconciliation {
                    needsBLEReconciliation = true
                    let rate = jumpRateEstimator.rate(at: now())
                        ?? lastKnownJumpRate

                    if let rate {
                        startFallback(rate: rate)
                    } else {
                        print("🏋️ BLE unavailable; no cadence available for fallback")
                    }
                }
                // An active workout remains active during BLE loss.
                return

            case .idle, .summary:
                return
            }
        }

        // Only resume BLE counting when both connection and counter are valid.
        if fallbackTask != nil {
            stopFallback()
        }

        switch state {
        case .idle, .summary:
            break

        case .armed(let target):
            let rawCount = peripheral.repCount

            jumpRateEstimator.reset()
            jumpRateEstimator.record(cumulativeCount: rawCount, at: now())
            lastKnownJumpRate = nil

            bleAnchorCount = rawCount
            workoutCountAtBLEAnchor = workoutCount
            lastHealthyBLECount = rawCount
            workoutCountAtLastHealthyBLE = workoutCount
            needsBLEReconciliation = false

            state = .inProgress(
                current: workoutCount,
                target: target,
                baseline: rawCount
            )
            print("🏋️ WorkoutSession → inProgress (baseline: \(rawCount), target: \(target))")

        case .inProgress(_, let target, let baseline):
            let rawCount = peripheral.repCount

            // A workout may have begun with an already-validated counter.
            if bleAnchorCount == nil {
                bleAnchorCount = baseline
                workoutCountAtBLEAnchor = 0
                lastHealthyBLECount = baseline
                workoutCountAtLastHealthyBLE = 0
            }

            if needsBLEReconciliation {
                let previousRaw = lastHealthyBLECount ?? baseline

                if rawCount >= previousRaw {
                    // Continuous BLE counter: compare true BLE progress
                    // with the estimated progress during disconnection.
                    let bleJumps = rawCount - previousRaw
                    let bleTotal = workoutCountAtLastHealthyBLE + bleJumps
                    workoutCount = max(workoutCount, bleTotal)
                } else {
                    // Reset BLE counter: preserve fallback progress.
                    print("🏋️ BLE counter reset detected on reconnect")
                }

                bleAnchorCount = rawCount
                workoutCountAtBLEAnchor = workoutCount
                needsBLEReconciliation = false

                jumpRateEstimator.reset()
                jumpRateEstimator.record(cumulativeCount: rawCount, at: now())
                lastKnownJumpRate = nil

                print("🏋️ BLE reconciled; workout count: \(workoutCount)")
            } else {
                let previousRaw = lastHealthyBLECount ?? rawCount

                if rawCount < previousRaw {
                    bleAnchorCount = rawCount
                    workoutCountAtBLEAnchor = workoutCount

                    jumpRateEstimator.reset()
                    jumpRateEstimator.record(cumulativeCount: rawCount, at: now())
                    lastKnownJumpRate = nil
                    print("🏋️ BLE counter reset detected while connected")
                } else {
                    jumpRateEstimator.record(
                        cumulativeCount: rawCount,
                        at: now()
                    )

                    if let rate = jumpRateEstimator.rate(at: now()) {
                        lastKnownJumpRate = rate
                    }

                    let anchor = bleAnchorCount ?? rawCount
                    let bleJumps = max(0, rawCount - anchor)
                    let newCount = workoutCountAtBLEAnchor + bleJumps
                    workoutCount = max(workoutCount, newCount)
                }
            }

            lastHealthyBLECount = rawCount
            workoutCountAtLastHealthyBLE = workoutCount

            let current = workoutCount

            if current >= target {
                state = .summary(
                    WorkoutSummary(
                        resultType: .completed,
                        finalCount: current,
                        target: target
                    )
                )
                print("🏋️ WorkoutSession → summary(.completed) (final: \(current), target: \(target))")
            } else {
                state = .inProgress(
                    current: current,
                    target: target,
                    baseline: baseline
                )
                print("🏋️ WorkoutSession → inProgress update (current: \(current) / \(target))")
            }
        }
    }
}
