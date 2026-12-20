//
//  HelloWorldApp.swift
//  HelloWorld
//
//  Created by Robert Nelson on 8/8/26.
//

//import SwiftUI

//@main
//struct HelloWorldApp: App {
//    
//    init() {
//        TaiDocGATTInspector.shared.startScanning()
////        TaiDocOximeterManager.shared.startScanning()
//    }
//    
//    var body: some Scene {
//        WindowGroup {
//            #if DEBUG
//            if ProcessInfo.processInfo.arguments.contains("-ui-testing-ble-integration") {
//                WorkoutBLEIntegrationTestRoot()
//            } else if ProcessInfo.processInfo.arguments.contains("-ui-testing-workout") {
//                WorkoutUITestHarness()
//            } else {
//                ContentView()
//            }
//            #else
//            ContentView()
//            #endif
//        }
//    }
//}
import SwiftUI

@main
struct HelloWorldApp: App {

    init() {
        TaiDocGATTInspector.shared.startScanning()
    }

    var body: some Scene {
        WindowGroup {
            DashboardView(metrics: .preview)
        }
    }
}
