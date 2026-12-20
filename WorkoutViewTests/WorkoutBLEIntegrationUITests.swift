import XCTest

@MainActor
final class WorkoutBLEIntegrationUITests: XCTestCase {
    private var app: XCUIApplication!

    override func setUpWithError() throws {
        continueAfterFailure = false
        app = XCUIApplication()
        app.launchArguments = ["-ui-testing-ble-integration"]
        app.launch()
    }

    override func tearDownWithError() throws {
        app = nil
    }

    private var counter: XCUIElement {
        app.staticTexts["workoutCounter"]
    }

    private func openWorkout() {
        let rope = app.buttons.containing(
            .staticText, identifier: "Integration Jump Rope"
        ).firstMatch
        XCTAssertTrue(rope.waitForExistence(timeout: 5))
        rope.tap()

        let start = app.buttons["Start Workout"]
        XCTAssertTrue(start.waitForExistence(timeout: 5))
        start.tap()
        XCTAssertTrue(counter.waitForExistence(timeout: 5))
        XCTAssertEqual(counter.label, "0 / 20")
    }

    private func establishCadence() {
        // Allow sufficient wall-clock separation for JumpRateEstimator.
        // The first observed increment provides the first cadence sample.
        Thread.sleep(forTimeInterval: 0.8)
        app.buttons["integrationBLE2"].tap()
        XCTAssertTrue(waitForCounter("2 / 20"))

        Thread.sleep(forTimeInterval: 0.8)
        app.buttons["integrationBLE4"].tap()
        XCTAssertTrue(waitForCounter("4 / 20"))
    }

    private func waitForCounter(_ expected: String, timeout: TimeInterval = 5) -> Bool {
        let condition = XCTNSPredicateExpectation(
            predicate: NSPredicate(format: "label == %@", expected),
            object: counter
        )
        return XCTWaiter.wait(for: [condition], timeout: timeout) == .completed
    }

    func testDisconnectKeepsRealWorkoutVisibleAndAdvancesCounter() {
        openWorkout()
        establishCadence()

        app.buttons["integrationDisconnect"].tap()

        // A changing counter proves the real WorkoutSession fallback
        // timer propagated through the actual navigation hierarchy.
        let changes = XCTNSPredicateExpectation(
            predicate: NSPredicate(format: "label != %@", "4 / 20"),
            object: counter
        )
        XCTAssertEqual(XCTWaiter.wait(for: [changes], timeout: 5), .completed)
        XCTAssertTrue(counter.exists)
        XCTAssertTrue(app.buttons["cancelWorkoutButton"].exists)
        XCTAssertFalse(app.staticTexts["Set a target"].exists)
    }

    func testReconnectRetainsWorkoutAndResumesBLECounting() {
        openWorkout()
        establishCadence()
        app.buttons["integrationDisconnect"].tap()

        let changes = XCTNSPredicateExpectation(
            predicate: NSPredicate(format: "label != %@", "4 / 20"),
            object: counter
        )
        XCTAssertEqual(XCTWaiter.wait(for: [changes], timeout: 5), .completed)
        let beforeReconnect = Int(counter.label.split(separator: " ").first ?? "0") ?? 0

        app.buttons["integrationReconnect"].tap()
        XCTAssertTrue(counter.waitForExistence(timeout: 5))
        let afterReconnect = Int(counter.label.split(separator: " ").first ?? "0") ?? 0
        XCTAssertGreaterThanOrEqual(afterReconnect, beforeReconnect)

        app.buttons["integrationBLE3"].tap()
        let afterBLE = Int(counter.label.split(separator: " ").first ?? "0") ?? 0
        // Observation is asynchronous, so wait for the new BLE-driven update.
        let target = "\(afterReconnect + 3) / 20"
        XCTAssertTrue(waitForCounter(target))
        XCTAssertGreaterThanOrEqual(afterBLE, afterReconnect)
        XCTAssertTrue(app.buttons["cancelWorkoutButton"].exists)
    }
}
