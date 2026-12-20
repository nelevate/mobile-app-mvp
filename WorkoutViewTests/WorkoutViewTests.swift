
import XCTest

@MainActor
final class WorkoutViewTests: XCTestCase {

    private var app: XCUIApplication!

    override func setUpWithError() throws {
        continueAfterFailure = false

        app = XCUIApplication()
        app.launchArguments.append("-ui-testing-workout")
        app.launch()
    }

    override func tearDownWithError() throws {
        app = nil
    }

    // MARK: - Helpers

    private var workoutCounter: XCUIElement {
        app.staticTexts["workoutCounter"]
    }

    private var cancelButton: XCUIElement {
        app.buttons["cancelWorkoutButton"]
    }

    private var simulateFallbackButton: XCUIElement {
        app.buttons["simulateFallbackButton"]
    }

    private var simulateCompletionButton: XCUIElement {
        app.buttons["simulateCompletionButton"]
    }

    private func assertWorkoutIsVisible() {
        XCTAssertTrue(
            workoutCounter.exists,
            "The workout counter should remain visible."
        )

        XCTAssertTrue(
            cancelButton.exists,
            "The active workout controls should remain visible."
        )
    }

    // MARK: - Tests

    func testWorkoutDisplaysInitialCount() {
        assertWorkoutIsVisible()

        XCTAssertEqual(
            workoutCounter.label,
            "4 / 100"
        )
    }

    func testFallbackCountUpdatesWorkoutUI() {
        assertWorkoutIsVisible()

        XCTAssertEqual(
            workoutCounter.label,
            "4 / 100"
        )

        // Simulate the workout state receiving fallback progress.
        simulateFallbackButton.tap()

        XCTAssertTrue(
            workoutCounter.waitForExistence(timeout: 2)
        )

        XCTAssertEqual(
            workoutCounter.label,
            "24 / 100"
        )

        assertWorkoutIsVisible()
    }

    func testWorkoutRemainsVisibleDuringFallback() {
        simulateFallbackButton.tap()

        // The workout should not be replaced by BLE status UI.
        assertWorkoutIsVisible()

        XCTAssertEqual(
            workoutCounter.label,
            "24 / 100"
        )

        let reconnectingText = app.staticTexts.matching(
            NSPredicate(
                format: "label CONTAINS[c] %@",
                "reconnect"
            )
        )

        XCTAssertEqual(
            reconnectingText.count,
            0,
            "Reconnection UI should not replace an active workout."
        )
    }

    func testWorkoutCompletionDisplaysSummary() {
        simulateCompletionButton.tap()

        XCTAssertTrue(
            app.staticTexts["Done!"].waitForExistence(
                timeout: 2
            )
        )

        XCTAssertTrue(
            app.staticTexts["100 reps"].exists
        )

        XCTAssertTrue(
            app.buttons["New Workout"].exists
        )

        XCTAssertFalse(workoutCounter.exists)
    }

    func testCancelReturnsToIdle() {
        assertWorkoutIsVisible()

        cancelButton.tap()

        XCTAssertTrue(
            app.staticTexts["Set a target"].waitForExistence(
                timeout: 2
            )
        )

        XCTAssertTrue(
            app.buttons["Start Workout"].exists
        )

        XCTAssertFalse(workoutCounter.exists)
    }

    func testFallbackUpdatesExistingWorkoutInsteadOfRecreatingIt() {
        assertWorkoutIsVisible()

        simulateFallbackButton.tap()

        XCTAssertEqual(workoutCounter.label, "24 / 100")

        // The same workout remains interactive.
        XCTAssertTrue(cancelButton.isHittable)

        // The workout can still be cancelled.
        cancelButton.tap()

        XCTAssertTrue(
            app.buttons["Start Workout"].waitForExistence(
                timeout: 2
            )
        )
    }
}
