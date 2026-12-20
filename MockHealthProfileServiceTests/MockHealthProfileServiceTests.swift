//
//  MockHealthProfileServiceTests.swift
//  MockHealthProfileServiceTests
//
//  Created by Rafiq Whitley on 11/10/26.
//


import Foundation
@testable import HelloWorld

@MainActor
final class MockHealthProfileService: HealthProfileProviding {

    var available = true
    var authorizationRequested = false
    var fetchCount = 0

    var profile = HealthProfileSnapshot(
        age: 30,
        weightKilograms: 75,
        weightRecordedAt: Date(
            timeIntervalSince1970: 1_000
        )
    )

    var authorizationError: Error?
    var fetchError: Error?

    func isAvailable() -> Bool {
        available
    }

    func requestReadAuthorization() async throws {
        authorizationRequested = true

        if let authorizationError {
            throw authorizationError
        }
    }

    func fetchProfile() async throws -> HealthProfileSnapshot {
        fetchCount += 1

        if let fetchError {
            throw fetchError
        }

        return profile
    }
}
