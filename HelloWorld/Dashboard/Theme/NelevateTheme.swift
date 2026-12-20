//
//  NelevateTheme.swift
//  HelloWorld
//
//  Created by Rafiq Whitley on 12/14/26.
//


import SwiftUI

/// Centralized visual styling for the Nelevate application.
enum NelevateTheme {

    // MARK: - Background Colors

    static let background = Color(hex: 0x001E25)
    static let primaryTeal = Color(hex: 0x0C5F5E)
    static let brightTeal = Color(hex: 0x25AAA7)
    static let mutedTeal = Color(hex: 0x426666)
    static let slateTeal = Color(hex: 0x1E4A55)

    // MARK: - Accent Colors

    static let accentGreen = Color(hex: 0x5DC480)
    static let accentOrange = Color(hex: 0xD14424)

    // MARK: - Text Colors

    static let primaryText = Color(hex: 0xDFDDD6)
    static let secondaryText = Color(hex: 0x888680)
    static let darkText = Color(hex: 0x1D1C1A)
    static let charcoal = Color(hex: 0x302F2C)
    static let lightGray = Color(hex: 0xF3F3F3)
    static let white = Color.white

    // MARK: - Components

    static let cardBackground = Color(hex: 0x081F20)

    static let buttonGradient = LinearGradient(
        colors: [
            primaryTeal,
            slateTeal
        ],
        startPoint: .leading,
        endPoint: .trailing
    )

    static let screenGradient = LinearGradient(
        colors: [
            background,
            Color(hex: 0x102F2B)
        ],
        startPoint: .top,
        endPoint: .bottom
    )
}

// MARK: - Hex Color Support

private extension Color {

    init(hex: UInt32) {
        self.init(
            .sRGB,
            red: Double((hex >> 16) & 0xFF) / 255,
            green: Double((hex >> 8) & 0xFF) / 255,
            blue: Double(hex & 0xFF) / 255,
            opacity: 1
        )
    }
}
