//
//  WorkoutSessionTests.swift
//  WorkoutSessionTests
//
//  Created by Rafiq Whitley on 11/10/26.
//


import CoreBluetooth
import Foundation
import Testing
@testable import HelloWorld

@MainActor
struct WorkoutSessionTests {

    // MARK: - Test helpers

    private func makePeripheral(
        count: Int = 0
    ) -> DiscoveredPeripheral {
        let device = MockWorkoutPeripheral()

        let peripheral = DiscoveredPeripheral(
            peripheral: device,
            rssi: -50
        )

        peripheral.connectionState = .ready
        peripheral.hasValidatedCumulativeCount = true
        peripheral.repCount = count

        return peripheral
    }

    // MARK: - Tests
    
    
    @Test("Fallback continues counting after BLE disconnect")
    func fallbackContinuesCounting() {
        var currentTime = Date(
            timeIntervalSince1970: 1_000
        )

        let session = WorkoutSession(
            now: { currentTime }
        )

        let peripheral = makePeripheral()

        session.arm(
            target: 100,
            peripheral: peripheral
        )

        // Establish a cadence of 2 jumps per second.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 2
        session.handlePeripheralChange()

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 4,
                target: 100,
                baseline: 0
            )
        )

        // Disconnect the rope.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Simulate 10 seconds passing instantly.
        currentTime.addTimeInterval(10)

        session.updateFallbackCount()

        // 4 existing jumps + (2 jumps/sec × 10 sec)
        // = 24 jumps.
        #expect(
            session.state == .inProgress(
                current: 24,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }


    @Test("Normal BLE counting increases workout count")
    func normalBLECounting() {
        let peripheral = makePeripheral()
        let session = WorkoutSession()

        session.arm(target: 100, peripheral: peripheral)

        #expect(
            session.state == .inProgress(
                current: 0,
                target: 100,
                baseline: 0
            )
        )

        peripheral.repCount = 5
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 5,
                target: 100,
                baseline: 0
            )
        )

        peripheral.repCount = 10
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 10,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }

    @Test("Disconnect without cadence keeps workout active")
    func disconnectWithoutCadence() {
        let peripheral = makePeripheral()
        let session = WorkoutSession()

        session.arm(target: 100, peripheral: peripheral)

        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false

        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 0,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }

    @Test("BLE counter reset on reconnect preserves progress")
    func reconnectAfterCounterReset() {
        let peripheral = makePeripheral()
        let session = WorkoutSession()

        session.arm(target: 100, peripheral: peripheral)

        peripheral.repCount = 5
        session.handlePeripheralChange()

        // Simulate disconnection.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Simulate a rope whose counter resets on reconnect.
        peripheral.repCount = 0
        peripheral.connectionState = .ready
        peripheral.hasValidatedCumulativeCount = true

        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 5,
                target: 100,
                baseline: 0
            )
        )

        // New BLE counts should increase the existing total.
        peripheral.repCount = 3
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 8,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }
    
    
    @Test("Fallback completes workout while BLE is disconnected")
    func fallbackCompletesWorkout() {
        var currentTime = Date(
            timeIntervalSince1970: 1_000
        )

        let session = WorkoutSession(
            now: { currentTime }
        )

        let peripheral = makePeripheral()

        session.arm(
            target: 20,
            peripheral: peripheral
        )

        // Establish a cadence of 2 jumps per second.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 2
        session.handlePeripheralChange()

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4
        session.handlePeripheralChange()

        // Disconnect the rope.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Simulate 8 seconds passing while disconnected.
        currentTime.addTimeInterval(8)
        session.updateFallbackCount()

        // 4 existing jumps + (2 jumps/sec × 8 sec) = 20.
        #expect(
            session.state == .summary(
                WorkoutSummary(
                    resultType: .completed,
                    finalCount: 20,
                    target: 20
                )
            )
        )

        // Additional fallback updates must not increase the count.
        currentTime.addTimeInterval(5)
        session.updateFallbackCount()

        #expect(
            session.state == .summary(
                WorkoutSummary(
                    resultType: .completed,
                    finalCount: 20,
                    target: 20
                )
            )
        )

        session.reset()
    }
    
    
    @Test("Reconnect does not double-count fallback jumps")
    func reconnectDoesNotDoubleCountFallback() {
        var currentTime = Date(timeIntervalSince1970: 1_000)
        let session = WorkoutSession(now: { currentTime })
        let peripheral = makePeripheral()

        session.arm(target: 100, peripheral: peripheral)

        // Establish a cadence of 2 jumps per second.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 2
        session.handlePeripheralChange()

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4
        session.handlePeripheralChange()

        // Disconnect at 4 jumps.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Estimate 20 more jumps while disconnected.
        currentTime.addTimeInterval(10)
        session.updateFallbackCount()

        #expect(
            session.state == .inProgress(
                current: 24,
                target: 100,
                baseline: 0
            )
        )

        // BLE reconnects with a continuing cumulative count.
        // Rope reports 10 additional jumps during disconnect.
        peripheral.repCount = 14
        peripheral.connectionState = .ready
        peripheral.hasValidatedCumulativeCount = true
        session.handlePeripheralChange()

        // Estimated count (24) is greater than BLE-derived count (14).
        // Preserve 24 without adding both sources together.
        #expect(
            session.state == .inProgress(
                current: 24,
                target: 100,
                baseline: 0
            )
        )

        // Three additional BLE jumps after reconnection.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 17
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 27,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }
    
    
    @Test("Reconnect after BLE reset preserves fallback progress")
    func reconnectAfterResetPreservesFallback() {
        var currentTime = Date(timeIntervalSince1970: 1_000)

        let session = WorkoutSession(now: { currentTime })
        let peripheral = makePeripheral()

        session.arm(target: 100, peripheral: peripheral)

        // Establish a cadence of 2 jumps per second.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 2
        session.handlePeripheralChange()

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4
        session.handlePeripheralChange()

        // Disconnect at 4 jumps.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Estimate 20 additional jumps.
        currentTime.addTimeInterval(10)
        session.updateFallbackCount()

        #expect(
            session.state == .inProgress(
                current: 24,
                target: 100,
                baseline: 0
            )
        )

        // Reconnect with a reset BLE counter.
        peripheral.repCount = 0
        peripheral.connectionState = .ready
        peripheral.hasValidatedCumulativeCount = true
        session.handlePeripheralChange()

        // Preserve all estimated progress.
        #expect(
            session.state == .inProgress(
                current: 24,
                target: 100,
                baseline: 0
            )
        )

        // New BLE readings add to the preserved count.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 3
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 27,
                target: 100,
                baseline: 0
            )
        )

        currentTime.addTimeInterval(1)
        peripheral.repCount = 5
        session.handlePeripheralChange()

        #expect(
            session.state == .inProgress(
                current: 29,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }

    
    @Test("Reset stops fallback counting")
    func resetStopsFallback() {
        var currentTime = Date(timeIntervalSince1970: 1_000)

        let session = WorkoutSession(now: { currentTime })
        let peripheral = makePeripheral()

        session.arm(target: 100, peripheral: peripheral)

        // Establish a cadence of 2 jumps per second.
        currentTime.addTimeInterval(1)
        peripheral.repCount = 2
        session.handlePeripheralChange()

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4
        session.handlePeripheralChange()

        // Disconnect and begin fallback.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        session.handlePeripheralChange()

        // Simulate 5 seconds of fallback.
        currentTime.addTimeInterval(5)
        session.updateFallbackCount()

        #expect(
            session.state == .inProgress(
                current: 14,
                target: 100,
                baseline: 0
            )
        )

        // Reset the workout.
        session.reset()

        #expect(session.state == .idle)

        // Advance simulated time and trigger another update.
        currentTime.addTimeInterval(10)
        session.updateFallbackCount()

        // The previous workout must not resume.
        #expect(session.state == .idle)
    }
    
    
    @Test("WorkoutSession automatically observes BLE count changes")
    func automaticallyObservesBLEChanges() async throws {
        let peripheral = makePeripheral()
        let session = WorkoutSession()

        session.arm(target: 100, peripheral: peripheral)

        // Do not manually invoke handlePeripheralChange().
        peripheral.repCount = 5

        let clock = ContinuousClock()
        let deadline = clock.now + .seconds(1)

        while session.state != .inProgress(
            current: 5,
            target: 100,
            baseline: 0
        ) && clock.now < deadline {
            try await Task.sleep(for: .milliseconds(10))
        }

        #expect(
            session.state == .inProgress(
                current: 5,
                target: 100,
                baseline: 0
            )
        )

        // Verify observation continues after the first notification.
        peripheral.repCount = 10

        let secondDeadline = clock.now + .seconds(1)

        while session.state != .inProgress(
            current: 10,
            target: 100,
            baseline: 0
        ) && clock.now < secondDeadline {
            try await Task.sleep(for: .milliseconds(10))
        }

        #expect(
            session.state == .inProgress(
                current: 10,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }
    
    
    @Test("Rapid BLE disconnect activates fallback automatically")
    func rapidDisconnectActivatesFallback() async throws {
        var currentTime = Date(timeIntervalSince1970: 1_000)

        let session = WorkoutSession(now: { currentTime })
        let peripheral = makePeripheral()

        session.arm(target: 100, peripheral: peripheral)

        // Establish a cadence through automatic observation.
        peripheral.repCount = 2

        let clock = ContinuousClock()
        let firstDeadline = clock.now + .seconds(1)

        while session.state != .inProgress(
            current: 2,
            target: 100,
            baseline: 0
        ) && clock.now < firstDeadline {
            try await Task.sleep(for: .milliseconds(10))
        }

        #expect(
            session.state == .inProgress(
                current: 2,
                target: 100,
                baseline: 0
            )
        )

        currentTime.addTimeInterval(1)
        peripheral.repCount = 4

        let secondDeadline = clock.now + .seconds(1)

        while session.state != .inProgress(
            current: 4,
            target: 100,
            baseline: 0
        ) && clock.now < secondDeadline {
            try await Task.sleep(for: .milliseconds(10))
        }

        #expect(
            session.state == .inProgress(
                current: 4,
                target: 100,
                baseline: 0
            )
        )

        // Rapidly change peripheral properties, as the BLE manager does.
        peripheral.connectionState = .disconnected
        peripheral.hasValidatedCumulativeCount = false
        peripheral.repCount = 0

        // Let the observation callback run.
        await Task.yield()

        // Advance simulated time after disconnect.
        currentTime.addTimeInterval(5)
        session.updateFallbackCount()

        // 4 jumps + 2 jumps/sec × 5 sec = 14.
        #expect(
            session.state == .inProgress(
                current: 14,
                target: 100,
                baseline: 0
            )
        )

        session.reset()
    }



}

// MARK: - Mock BLE peripheral

private final class MockWorkoutPeripheral:
    BluetoothPeripheralManaging {

    let identifier = UUID()
    let name: String? = "Mock Jump Rope"

    weak var delegate: (any BluetoothPeripheralDelegate)?

    var services: [BluetoothService]?

    func discoverServices(
        _ serviceUUIDs: [CBUUID]?
    ) {}

    func discoverCharacteristics(
        _ characteristicUUIDs: [CBUUID]?,
        for service: BluetoothService
    ) {}

    func setNotifyValue(
        _ enabled: Bool,
        for characteristic: BluetoothCharacteristic
    ) {}

    func readValue(
        for characteristic: BluetoothCharacteristic
    ) {}
}
