
import SwiftUI

#if DEBUG
struct WorkoutUITestHarness: View {

    @State private var state: WorkoutSession.State = .inProgress(
        current: 4,
        target: 100,
        baseline: 0
    )

    var body: some View {
        VStack(spacing: 20) {

            WorkoutView(
                state: state,
                onStart: { target in
                    state = .inProgress(
                        current: 0,
                        target: target,
                        baseline: 0
                    )
                },
                onReset: {
                    state = .idle
                }
            )

            // Controls are available only in the UI test harness.
            HStack(spacing: 12) {

                Button("Simulate Fallback") {
                    state = .inProgress(
                        current: 24,
                        target: 100,
                        baseline: 0
                    )
                }
                .accessibilityIdentifier(
                    "simulateFallbackButton"
                )

                Button("Simulate Completion") {
                    state = .summary(
                        WorkoutSummary(
                            resultType: .completed,
                            finalCount: 100,
                            target: 100
                        )
                    )
                }
                .accessibilityIdentifier(
                    "simulateCompletionButton"
                )
            }
            .buttonStyle(.bordered)
            .padding(.bottom)
        }
    }
}
#endif

