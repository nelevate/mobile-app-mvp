
import XCTest

@MainActor
final class WorkoutViewTestsLaunchTests: XCTestCase {

    override class var runsForEachTargetApplicationUIConfiguration: Bool {
        true
    }

    override func setUpWithError() throws {
        continueAfterFailure = false
    }

    func testLaunch() throws {
        let app = XCUIApplication()
        app.launchArguments.append("-ui-testing-workout")
        app.launch()

        let counter = app.staticTexts["workoutCounter"]

        XCTAssertTrue(
            counter.waitForExistence(timeout: 5),
            "Workout screen should be visible after launch."
        )

        XCTAssertEqual(counter.label, "4 / 100")

        let attachment = XCTAttachment(
            screenshot: app.screenshot()
        )

        attachment.name = "Workout Screen - Initial State"
        attachment.lifetime = .keepAlways

        add(attachment)
    }
}
