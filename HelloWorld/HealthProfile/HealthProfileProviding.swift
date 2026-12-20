//
//  HealthProfileProviding.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 11/10/26.
//


import Foundation

/// Defines the operations required to retrieve
/// the user's health profile.
///
/// Implementations can use HealthKit or provide
/// controlled data for automated tests.
@MainActor
protocol HealthProfileProviding {

    /// Whether health data is available on this device.
    func isAvailable() -> Bool

    /// Request permission to read required health information.
    func requestReadAuthorization() async throws

    /// Retrieve the latest accessible profile data.
    func fetchProfile() async throws -> HealthProfileSnapshot
}
