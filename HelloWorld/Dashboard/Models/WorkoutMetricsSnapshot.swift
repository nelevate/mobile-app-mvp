//
//  WorkoutMetricsSnapshot.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 12/14/26.
//


import Foundation

/// A point-in-time representation of workout metrics.
///
/// The dashboard consumes this model without needing to know
/// whether values came from BLE, HealthKit, or mock data.
struct WorkoutMetricsSnapshot: Equatable, Sendable {

    /// Total jumps completed during the workout.
    let jumpCount: Int

    /// Elapsed workout time in seconds.
    let jumpTime: TimeInterval

    /// Estimated energy expenditure in kilocalories.
    let caloriesBurned: Double

    /// Nelevate's proprietary workout score.
    let nelevateScore: Int

    /// Current heart rate in beats per minute.
    let heartRate: Int?

    // MARK: - Display Formatting

    var formattedJumpTime: String {
        let seconds = max(0, Int(jumpTime))
        let hours = seconds / 3600
        let minutes = (seconds % 3600) / 60
        let remainingSeconds = seconds % 60

        return String(
            format: "%02d:%02d:%02d",
            hours,
            minutes,
            remainingSeconds
        )
    }

    var formattedCalories: String {
        String(format: "%.0f", caloriesBurned)
    }

    var formattedHeartRate: String {
        heartRate.map(String.init) ?? "--"
    }

    // MARK: - Mock Data

    static let preview = WorkoutMetricsSnapshot(
        jumpCount: 248,
        jumpTime: 155,
        caloriesBurned: 42,
        nelevateScore: 50,
        heartRate: 128
    )
}
