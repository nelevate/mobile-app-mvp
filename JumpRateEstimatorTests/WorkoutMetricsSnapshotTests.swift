//
//  WorkoutMetricsSnapshotTests.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 12/14/26.
//


import Foundation
import Testing
@testable import HelloWorld

struct WorkoutMetricsSnapshotTests {

    @Test("Preview contains all five dashboard metrics")
    func previewMetrics() {
        let metrics = WorkoutMetricsSnapshot.preview

        #expect(metrics.jumpCount == 248)
        #expect(metrics.jumpTime == 155)
        #expect(metrics.caloriesBurned == 42)
        #expect(metrics.nelevateScore == 50)
        #expect(metrics.heartRate == 128)
    }

    @Test("Jump time formats as hours, minutes, and seconds")
    func formatsJumpTime() {
        let metrics = WorkoutMetricsSnapshot.preview

        #expect(metrics.formattedJumpTime == "00:02:35")
    }

    @Test("Jump time handles zero and hour boundaries")
    func formatsTimeBoundaries() {
        let zero = makeSnapshot(jumpTime: 0)
        let hour = makeSnapshot(jumpTime: 3661)

        #expect(zero.formattedJumpTime == "00:00:00")
        #expect(hour.formattedJumpTime == "01:01:01")
    }

    @Test("Negative jump time is clamped to zero")
    func negativeJumpTime() {
        let metrics = makeSnapshot(jumpTime: -10)

        #expect(metrics.formattedJumpTime == "00:00:00")
    }

    @Test("Calories are rounded to whole numbers")
    func formatsCalories() {
        let metrics = makeSnapshot(caloriesBurned: 42.6)

        #expect(metrics.formattedCalories == "43")
    }

    @Test("Heart rate displays a placeholder when unavailable")
    func missingHeartRate() {
        let metrics = makeSnapshot(heartRate: nil)

        #expect(metrics.formattedHeartRate == "--")
    }

    @Test("Heart rate displays its value when available")
    func availableHeartRate() {
        let metrics = makeSnapshot(heartRate: 128)

        #expect(metrics.formattedHeartRate == "128")
    }

    @Test("Nelevate Score remains fixed at 50 in preview")
    func defaultNelevateScore() {
        #expect(WorkoutMetricsSnapshot.preview.nelevateScore == 50)
    }

    private func makeSnapshot(
        jumpTime: TimeInterval = 0,
        caloriesBurned: Double = 0,
        heartRate: Int? = nil
    ) -> WorkoutMetricsSnapshot {
        WorkoutMetricsSnapshot(
            jumpCount: 0,
            jumpTime: jumpTime,
            caloriesBurned: caloriesBurned,
            nelevateScore: 50,
            heartRate: heartRate
        )
    }
}
