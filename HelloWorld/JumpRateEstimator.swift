//
//  JumpRateEstimator.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 11/5/26.
//


import Foundation

/// Estimates recent jump cadence from a rope's cumulative jump counter.
///
/// This component does not estimate jump counts itself. It only provides
/// a recent jumps-per-second rate for another component to use.
struct JumpRateEstimator {

    // MARK: - Configuration

    /// How far back to consider valid cadence samples.
    private let windowDuration: TimeInterval

    /// Maximum time between count increases before cadence is considered
    /// interrupted.
    private let staleAfter: TimeInterval

    // MARK: - Private state

    private struct RateSample {
        let jumps: Int
        let duration: TimeInterval
        let timestamp: Date
    }

    private var lastCount: Int?
    private var lastCountChangeAt: Date?
    private var lastIncreaseAt: Date?
    private var lastObservedAt: Date?
    private var samples: [RateSample] = []
    /// Most recent valid cadence, retained for disconnect fallback.
    private var lastKnownJumpRate: Double?

    // MARK: - Initialization

    init(
        windowDuration: TimeInterval = 5.0,
        staleAfter: TimeInterval = 3.0
    ) {
        precondition(windowDuration > 0)
        precondition(staleAfter > 0)
        self.windowDuration = windowDuration
        self.staleAfter = staleAfter
    }

    // MARK: - Recording

    /// Records a cumulative count received from the rope.
    ///
    /// The first count establishes a baseline. Subsequent increases
    /// contribute to cadence, including the first increase after baseline.
    mutating func record(
        cumulativeCount: Int,
        at timestamp: Date = Date()
    ) {
        let count = max(0, cumulativeCount)

        // Ignore out-of-order observations.
        if let lastObservedAt, timestamp < lastObservedAt {
            return
        }

        lastObservedAt = timestamp

        // Establish initial baseline.
        guard let previousCount = lastCount else {
            lastCount = count
            lastCountChangeAt = timestamp
            return
        }

        // A lower count indicates a counter reset.
        guard count >= previousCount else {
            lastCount = count
            lastCountChangeAt = timestamp
            lastIncreaseAt = nil
            samples.removeAll()
            return
        }

        let jumpDelta = count - previousCount
        lastCount = count

        // Duplicate counts do not contribute to cadence.
        guard jumpDelta > 0 else {
            return
        }

        if let lastCountChangeAt {
            let elapsed = timestamp.timeIntervalSince(lastCountChangeAt)

            if elapsed > 0 && elapsed <= staleAfter {
                samples.append(
                    RateSample(
                        jumps: jumpDelta,
                        duration: elapsed,
                        timestamp: timestamp
                    )
                )
            } else {
                // Previous cadence is no longer representative.
                samples.removeAll()
            }
        }

        // Update timestamps after processing the interval.
        lastCountChangeAt = timestamp
        lastIncreaseAt = timestamp

        pruneSamples(at: timestamp)
    }

    // MARK: - Estimation

    /// Returns the recent estimated jumps per second.
    ///
    /// Returns nil until valid cadence observations exist or when the
    /// most recent jump activity has become stale.
    func rate(at timestamp: Date = Date()) -> Double? {
        guard let lastIncreaseAt else {
            return nil
        }

        let timeSinceLastIncrease =
            timestamp.timeIntervalSince(lastIncreaseAt)

        guard timeSinceLastIncrease >= 0,
              timeSinceLastIncrease <= staleAfter else {
            return nil
        }

        let recentSamples = samples.filter { sample in
            let age = timestamp.timeIntervalSince(sample.timestamp)
            return age >= 0 && age <= windowDuration
        }

        let totalJumps = recentSamples.reduce(0) {
            $0 + $1.jumps
        }

        let totalDuration = recentSamples.reduce(0.0) {
            $0 + $1.duration
        }

        guard totalDuration > 0 else {
            return nil
        }

        return Double(totalJumps) / totalDuration
    }

    // MARK: - Reset

    /// Clears all cadence history.
    ///
    /// Optionally establishes a new cumulative counter baseline.
    mutating func reset(cumulativeCount: Int? = nil) {
        lastCount = cumulativeCount.map { max(0, $0) }
        lastCountChangeAt = nil
        lastIncreaseAt = nil
        lastObservedAt = nil
        samples.removeAll()
    }

    // MARK: - Helpers

    private mutating func pruneSamples(at timestamp: Date) {
        let duration = windowDuration

        samples.removeAll { sample in
            let age = timestamp.timeIntervalSince(sample.timestamp)
            return age < 0 || age > duration
        }
    }
}

