//
//  HealthProfileTests.swift
//  HealthProfileTests
//
//  Created by Rafiq Whitley on 11/10/26.
//


import Foundation
import Testing
@testable import HelloWorld

@MainActor
struct HealthProfileTests {

    @Test("Complete health profile contains age and weight")
    func completeProfile() {
        let profile = HealthProfileSnapshot(
            age: 30,
            weightKilograms: 75,
            weightRecordedAt: Date()
        )

        #expect(profile.isComplete)
        #expect(profile.age == 30)
        #expect(profile.weightKilograms == 75)
    }

    @Test("Missing weight produces an incomplete profile")
    func missingWeight() {
        let profile = HealthProfileSnapshot(
            age: 30,
            weightKilograms: nil,
            weightRecordedAt: nil
        )

        #expect(!profile.isComplete)
        #expect(profile.weightPounds == nil)
    }

    @Test("Weight conversion from kilograms to pounds")
    func convertsWeight() {
        let profile = HealthProfileSnapshot(
            age: 30,
            weightKilograms: 75,
            weightRecordedAt: Date()
        )

        let pounds = profile.weightPounds ?? 0

        #expect(abs(pounds - 165.3467) < 0.001)
    }

    @Test("Mock service returns configured health profile")
    func mockFetchesProfile() async throws {
        let service = MockHealthProfileService()

        let result = try await service.fetchProfile()

        #expect(result.age == 30)
        #expect(result.weightKilograms == 75)
        #expect(service.fetchCount == 1)
    }

    @Test("Mock service records authorization requests")
    func mockAuthorization() async throws {
        let service = MockHealthProfileService()

        try await service.requestReadAuthorization()

        #expect(service.authorizationRequested)
    }

    @Test("Unavailable health data is reported")
    func unavailableHealthData() {
        let service = MockHealthProfileService()
        service.available = false

        #expect(!service.isAvailable())
    }
}
