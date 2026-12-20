//
//  HealthProfileSnapshot.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 11/10/26.
//


import Foundation

/// A snapshot of the user's available health information.
///
/// Values are optional because HealthKit may not contain
/// the requested information or may not permit reading it.
struct HealthProfileSnapshot: Equatable, Sendable {

    let age: Int?
    let weightKilograms: Double?
    let weightRecordedAt: Date?

    /// Whether both requested health metrics are available.
    var isComplete: Bool {
        age != nil && weightKilograms != nil
    }

    /// Weight converted to pounds for optional UI display.
    var weightPounds: Double? {
        guard let weightKilograms else {
            return nil
        }

        return weightKilograms * 2.2046226218
    }
}
