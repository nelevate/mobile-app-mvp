import CoreBluetooth
import SwiftUI

#if DEBUG
/// Exercises the real ContentView -> WorkoutContainerView -> WorkoutSession path.
/// Only launched via -ui-testing-ble-integration.
@MainActor
final class WorkoutBLEIntegrationFixture {
    
    private let central: IntegrationMockCentral
    private let rope: IntegrationMockPeripheral

    let manager: BluetoothManager

    init() {
        let central = IntegrationMockCentral()
        let rope = IntegrationMockPeripheral()
        self.central = central
        self.rope = rope
        self.manager = BluetoothManager(
            centralManagerFactory: { central },
            reconnectDelay: { _ in 60 }
        )

        manager.centralDidUpdateState(.poweredOn)
        manager.centralDidDiscover(rope, advertisedName: rope.name, rssi: -45)

        // The simulated device is already connected and has a validated
        // baseline, so the user can enter the real workout from the list.
        guard let entry = manager.discoveredDevices.first else { return }
        entry.connectionState = .ready
        entry.hasValidatedCumulativeCount = true
        entry.repCount = 0
    }

    func reportCount(_ count: Int) {
        guard let entry = manager.discoveredDevices.first else { return }
        entry.repCount = count
    }

    func disconnect() {
        manager.centralDidDisconnect(rope, error: nil)
    }

    func reconnect() {
        // Actual BluetoothManager callback resets the BLE count and
        // validation before service discovery completes.
        manager.centralDidConnect(rope)
        guard let entry = manager.discoveredDevices.first else { return }
        entry.connectionState = .ready
        entry.hasValidatedCumulativeCount = true
        entry.repCount = 0
    }
}

struct WorkoutBLEIntegrationTestRoot: View {
    @State private var fixture = WorkoutBLEIntegrationFixture()

    var body: some View {
        VStack(spacing: 0) {
            ContentView(scanner: fixture.manager)

            // Test controls remain available below the NavigationStack,
            // even while the workout destination is pushed.
            HStack(spacing: 8) {
                Button("BLE 2") { fixture.reportCount(2) }
                    .accessibilityIdentifier("integrationBLE2")
                Button("BLE 4") { fixture.reportCount(4) }
                    .accessibilityIdentifier("integrationBLE4")
                Button("Disconnect") { fixture.disconnect() }
                    .accessibilityIdentifier("integrationDisconnect")
                Button("Reconnect") { fixture.reconnect() }
                    .accessibilityIdentifier("integrationReconnect")
                Button("BLE 3") { fixture.reportCount(3) }
                    .accessibilityIdentifier("integrationBLE3")
            }
            .buttonStyle(.bordered)
            .font(.caption2)
            .padding(.horizontal, 4)
            .padding(.bottom, 6)
        }
    }
}

private final class IntegrationMockCentral: BluetoothCentralManaging {
    var state: CBManagerState = .poweredOn
    weak var delegate: (any BluetoothCentralDelegate)?

    func scanForPeripherals() {}
    func stopScan() {}
    func connect(to peripheral: any BluetoothPeripheralManaging) {}
    func cancelConnection(to peripheral: any BluetoothPeripheralManaging) {}
}

private final class IntegrationMockPeripheral: BluetoothPeripheralManaging {
    let identifier = UUID()
    let name: String? = "Integration Jump Rope"
    weak var delegate: (any BluetoothPeripheralDelegate)?
    var services: [BluetoothService]? = []

    func discoverServices(_ serviceUUIDs: [CBUUID]?) {}
    func discoverCharacteristics(
        _ characteristicUUIDs: [CBUUID]?,
        for service: BluetoothService
    ) {}
    func setNotifyValue(
        _ enabled: Bool,
        for characteristic: BluetoothCharacteristic
    ) {}
    func readValue(for characteristic: BluetoothCharacteristic) {}
}
#endif

