//
//  JumpRateEstimatorTests.swift
//  JumpRateEstimatorTests
//
//  Created by Rafiq Whitley on 11/5/26.
//

import CoreBluetooth
import Testing
@testable import HelloWorld

struct JumpRateEstimatorTests {

    @Test
    func firstCountEstablishesBaselineWithoutProducingRate() {
        var estimator = JumpRateEstimator()

        let timestamp = Date(timeIntervalSince1970: 1_000)

        estimator.record(
            cumulativeCount: 100,
            at: timestamp
        )

        #expect(estimator.rate(at: timestamp) == nil)
    }
    
    @Test
    func calculatesConsistentJumpRate() {
        var estimator = JumpRateEstimator()

        let start = Date(timeIntervalSince1970: 1_000)

        estimator.record(cumulativeCount: 100, at: start)
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(1))
        estimator.record(cumulativeCount: 104, at: start.addingTimeInterval(2))

        let rate = estimator.rate(at: start.addingTimeInterval(2))

        #expect(rate != nil)
        #expect(abs((rate ?? 0) - 2.0) < 0.001)
    }
    
    @Test
    func calculatesRateWithIrregularIntervals() {
        var estimator = JumpRateEstimator()
        let start = Date(timeIntervalSince1970: 1_000)

        estimator.record(cumulativeCount: 100, at: start)
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(0.5))
        estimator.record(cumulativeCount: 104, at: start.addingTimeInterval(1.5))
        estimator.record(cumulativeCount: 106, at: start.addingTimeInterval(2.0))

        let rate = estimator.rate(at: start.addingTimeInterval(2.0))

        #expect(rate != nil)
        #expect(abs((rate ?? 0) - 3.0) < 0.001)
    }
    
    @Test
    func returnsNilWhenCadenceBecomesStale() {
        var estimator = JumpRateEstimator()
        let start = Date(timeIntervalSince1970: 1_000)

        estimator.record(cumulativeCount: 100, at: start)
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(1))
        estimator.record(cumulativeCount: 104, at: start.addingTimeInterval(2))

        let rate = estimator.rate(at: start.addingTimeInterval(5.1))

        #expect(rate == nil)
    }
    
    @Test
    func resetsCadenceWhenCumulativeCounterDecreases() {
        var estimator = JumpRateEstimator()
        let start = Date(timeIntervalSince1970: 1_000)

        estimator.record(cumulativeCount: 100, at: start)
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(1))
        estimator.record(cumulativeCount: 104, at: start.addingTimeInterval(2))

        // Simulate the rope resetting its cumulative counter.
        estimator.record(cumulativeCount: 0, at: start.addingTimeInterval(3))

        // The reset itself must not produce a cadence.
        #expect(estimator.rate(at: start.addingTimeInterval(3)) == nil)

        // Establish new cadence using the reset counter.
        estimator.record(cumulativeCount: 2, at: start.addingTimeInterval(4))

        let rate = estimator.rate(at: start.addingTimeInterval(4))

        #expect(rate != nil)
        #expect(abs((rate ?? 0) - 2.0) < 0.001)
    }
    
    @Test
    func duplicateCountsDoNotRefreshCadence() {
        var estimator = JumpRateEstimator()
        let start = Date(timeIntervalSince1970: 1_000)

        estimator.record(cumulativeCount: 100, at: start)
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(1))

        // Repeated readings without new jumps.
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(2))
        estimator.record(cumulativeCount: 102, at: start.addingTimeInterval(3))

        let rate = estimator.rate(at: start.addingTimeInterval(4.1))

        #expect(rate == nil)
    }
}
