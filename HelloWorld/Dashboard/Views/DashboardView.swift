//
//  DashboardView.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 12/14/26.
//


import SwiftUI

struct DashboardView: View {
    let metrics: WorkoutMetricsSnapshot

    // UI-only state for Phase 2.
    // Real workout and BLE state comes in Phase 3.
    @State private var isRunning = false

    var body: some View {
        ZStack {
            NelevateTheme.background
                .ignoresSafeArea()

            ScrollView {
                VStack(spacing: 24) {
                    header

                    scoreSection

                    workoutControls

                    metricsSection

                    connectionSection
                }
                .padding(.horizontal, 20)
                .padding(.vertical, 24)
            }
        }
        .preferredColorScheme(.dark)
    }

    // MARK: - Header

    private var header: some View {
        HStack {
            Text("NELEVATE")
                .font(.headline)
                .fontWeight(.bold)
                .tracking(2)
                .foregroundStyle(NelevateTheme.white)

            Spacer()

            Text("Home")
                .font(.subheadline)
                .foregroundStyle(NelevateTheme.primaryText)
                .padding(.horizontal, 18)
                .padding(.vertical, 10)
                .background(
                    NelevateTheme.primaryTeal,
                    in: Capsule()
                )
        }
    }

    // MARK: - Score and Timer

    private var scoreSection: some View {
        VStack(spacing: 12) {
            Text("NELEVATE SCORE")
                .font(.caption)
                .tracking(3)
                .foregroundStyle(NelevateTheme.secondaryText)

            Text("\(metrics.nelevateScore)")
                .font(.system(size: 76, weight: .bold, design: .rounded))
                .foregroundStyle(NelevateTheme.accentGreen)

            Text("JUMP TIME")
                .font(.caption)
                .tracking(2)
                .foregroundStyle(NelevateTheme.secondaryText)

            Text(metrics.formattedJumpTime)
                .font(.system(size: 34, weight: .semibold, design: .monospaced))
                .foregroundStyle(NelevateTheme.white)
                .monospacedDigit()
        }
        .frame(maxWidth: .infinity)
        .padding(.vertical, 30)
    }

    // MARK: - Workout Controls

    private var workoutControls: some View {
        Button {
            isRunning.toggle()
        } label: {
            HStack(spacing: 10) {
                Image(systemName: isRunning ? "stop.fill" : "play.fill")

                Text(isRunning ? "Stop Workout" : "Start Workout")
                    .fontWeight(.semibold)
            }
            .foregroundStyle(NelevateTheme.white)
            .frame(maxWidth: .infinity)
            .padding(.vertical, 18)
            .background(
                NelevateTheme.buttonGradient,
                in: RoundedRectangle(cornerRadius: 18)
            )
        }
        .buttonStyle(.plain)
    }

    // MARK: - Metrics

    private var metricsSection: some View {
        VStack(alignment: .leading, spacing: 16) {
            Text("Workout Metrics")
                .font(.title3)
                .fontWeight(.semibold)
                .foregroundStyle(NelevateTheme.primaryText)

            LazyVGrid(
                columns: [
                    GridItem(.flexible(), spacing: 12),
                    GridItem(.flexible(), spacing: 12)
                ],
                spacing: 12
            ) {
                DashboardMetricCard(
                    title: "Jump Count",
                    value: "\(metrics.jumpCount)",
                    symbol: "figure.jumprope"
                )

                DashboardMetricCard(
                    title: "Calories",
                    value: metrics.formattedCalories,
                    symbol: "flame.fill",
                    unit: "kcal"
                )

                DashboardMetricCard(
                    title: "Heart Rate",
                    value: metrics.formattedHeartRate,
                    symbol: "heart.fill",
                    unit: "BPM"
                )

                DashboardMetricCard(
                    title: "Jump Time",
                    value: metrics.formattedJumpTime,
                    symbol: "timer"
                )
            }
        }
    }

    // MARK: - Connection

    private var connectionSection: some View {
        VStack(alignment: .leading, spacing: 12) {
            Text("Connected Devices")
                .font(.title3)
                .fontWeight(.semibold)
                .foregroundStyle(NelevateTheme.primaryText)

            HStack {
                Image(systemName: "bluetooth")
                    .foregroundStyle(NelevateTheme.brightTeal)

                Text("No devices connected")
                    .foregroundStyle(NelevateTheme.secondaryText)

                Spacer()
            }
            .padding(16)
            .background(
                NelevateTheme.cardBackground,
                in: RoundedRectangle(cornerRadius: 16)
            )

            // BLE connection actions will be wired in Phase 3.
            Text("Device connection controls coming next")
                .font(.caption)
                .foregroundStyle(NelevateTheme.secondaryText)
        }
    }
}

// MARK: - Reusable Metric Card

private struct DashboardMetricCard: View {
    let title: String
    let value: String
    let symbol: String
    var unit: String? = nil

    var body: some View {
        VStack(alignment: .leading, spacing: 14) {
            HStack {
                Image(systemName: symbol)
                    .font(.system(size: 20))
                    .foregroundStyle(NelevateTheme.accentGreen)

                Spacer()
            }

            Text(title)
                .font(.caption)
                .foregroundStyle(NelevateTheme.secondaryText)

            HStack(alignment: .firstTextBaseline, spacing: 5) {
                Text(value)
                    .font(.system(size: 24, weight: .bold, design: .rounded))
                    .minimumScaleFactor(0.65)
                    .lineLimit(1)

                if let unit {
                    Text(unit)
                        .font(.caption2)
                        .foregroundStyle(NelevateTheme.secondaryText)
                }
            }
            .foregroundStyle(NelevateTheme.white)
        }
        .frame(maxWidth: .infinity, alignment: .leading)
        .padding(18)
        .background(
            NelevateTheme.cardBackground,
            in: RoundedRectangle(cornerRadius: 20)
        )
    }
}

// MARK: - Preview

#Preview {
    DashboardView(metrics: .preview)
}
