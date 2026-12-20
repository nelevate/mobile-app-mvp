
//
// TaiDocGATTInspector.swift
// HelloWorld
//

import Foundation
import CoreBluetooth
import PCLinkLibKit

final class TaiDocGATTInspector: NSObject {

    static let shared = TaiDocGATTInspector()

    private var centralManager: CBCentralManager!
    private var connectedPeripheral: CBPeripheral?
    private var scanRequested = false
    
    // MARK: - Weight Scale UUIDs

    private let weightScaleServiceUUID =
        CBUUID(string: "181D")

    private let weightMeasurementUUID =
        CBUUID(string: "2A9D")

    private var oximeterRequestSent = false

    // MARK: - Supported Devices

    private let targetModels = [
        "TD3128",
        "TD8255",
        "TD2555"
    ]

    // MARK: - Blood Pressure UUIDs

    private let bloodPressureServiceUUID =
        CBUUID(string: "1810")

    private let bloodPressureMeasurementUUID =
        CBUUID(string: "2A35")

    // MARK: - Oximeter UUIDs

    private let oximeterServiceUUID = CBUUID(
        string: "00001523-1212-EFDE-1523-785FEABCD123"
    )

    private let oximeterMeasurementUUID = CBUUID(
        string: "00001524-1212-EFDE-1523-785FEABCD123"
    )

    // MARK: - Initialization

    private override init() {
        super.init()

        centralManager = CBCentralManager(
            delegate: self,
            queue: nil
        )
    }

    // MARK: - Scanning

    func startScanning() {
        scanRequested = true

        guard centralManager.state == .poweredOn else {
            print("[TAIDOC] Waiting for Bluetooth")
            return
        }

        guard connectedPeripheral == nil,
              !centralManager.isScanning else {
            return
        }

        print("[TAIDOC] Scanning for supported devices...")

        centralManager.scanForPeripherals(
            withServices: nil,
            options: nil
        )
    }

    func stopScanning() {
        scanRequested = false
        centralManager.stopScan()

        print("[TAIDOC] Scan stopped")
    }

    func disconnect() {
        guard let peripheral = connectedPeripheral else {
            return
        }

        centralManager.cancelPeripheralConnection(peripheral)
    }
}

// MARK: - CBCentralManagerDelegate

extension TaiDocGATTInspector: CBCentralManagerDelegate {

    func centralManagerDidUpdateState(
        _ central: CBCentralManager
    ) {
        print("[TAIDOC] Bluetooth state: \(central.state.rawValue)")

        if central.state == .poweredOn && scanRequested {
            startScanning()
        }
    }

    // MARK: - Device Discovery

    func centralManager(
        _ central: CBCentralManager,
        didDiscover peripheral: CBPeripheral,
        advertisementData: [String: Any],
        rssi RSSI: NSNumber
    ) {
        let name =
            advertisementData[CBAdvertisementDataLocalNameKey] as? String
            ?? peripheral.name
            ?? "Unknown"

        guard isSupportedDevice(name) else {
            return
        }

        guard connectedPeripheral == nil else {
            return
        }

        print("""
        [TAIDOC] Device discovered
          Name: \(name)
          UUID: \(peripheral.identifier)
          RSSI: \(RSSI) dBm
          Advertisement: \(advertisementData)
        """)

        stopScanning()

        connectedPeripheral = peripheral
        peripheral.delegate = self

        oximeterRequestSent = false

        print("[TAIDOC] Connecting to \(name)")

        central.connect(peripheral, options: nil)
    }

    // MARK: - Connection

    func centralManager(
        _ central: CBCentralManager,
        didConnect peripheral: CBPeripheral
    ) {
        print("[TAIDOC] Connected: \(peripheral.name ?? "Unknown")")

        peripheral.discoverServices(nil)
    }

    func centralManager(
        _ central: CBCentralManager,
        didFailToConnect peripheral: CBPeripheral,
        error: Error?
    ) {
        print("[TAIDOC] Connection failed: \(String(describing: error))")

        connectedPeripheral = nil
        oximeterRequestSent = false
    }

    func centralManager(
        _ central: CBCentralManager,
        didDisconnectPeripheral peripheral: CBPeripheral,
        error: Error?
    ) {
        print("[TAIDOC] Disconnected: \(peripheral.name ?? "Unknown")")

        if let error {
            print("[TAIDOC] Disconnect error: \(error)")
        }

        connectedPeripheral = nil
        oximeterRequestSent = false
    }
}

// MARK: - CBPeripheralDelegate

extension TaiDocGATTInspector: CBPeripheralDelegate {

    // MARK: - Service Discovery

    func peripheral(
        _ peripheral: CBPeripheral,
        didDiscoverServices error: Error?
    ) {
        if let error {
            print("[GATT] Service discovery error: \(error)")
            return
        }

        guard let services = peripheral.services else {
            return
        }

        print("[GATT] Found \(services.count) services")

        for service in services {
            print("[GATT] Service: \(service.uuid.uuidString)")

            peripheral.discoverCharacteristics(
                nil,
                for: service
            )
        }
    }

    // MARK: - Characteristic Discovery

    func peripheral(
        _ peripheral: CBPeripheral,
        didDiscoverCharacteristicsFor service: CBService,
        error: Error?
    ) {
        if let error {
            print("[GATT] Characteristic discovery error: \(error)")
            return
        }

        guard let characteristics = service.characteristics else {
            return
        }

        print("""
        [GATT] Service: \(service.uuid.uuidString)
          Characteristics: \(characteristics.count)
        """)

        for characteristic in characteristics {

            print("""
              Characteristic: \(characteristic.uuid.uuidString)
              Properties: \(describeProperties(characteristic.properties))
            """)

            subscribeToMeasurement(
                peripheral,
                service: service,
                characteristic: characteristic
            )

            peripheral.discoverDescriptors(
                for: characteristic
            )

            if characteristic.properties.contains(.read) {
                peripheral.readValue(for: characteristic)
            }
        }
    }

    // MARK: - Subscription State

    func peripheral(
        _ peripheral: CBPeripheral,
        didUpdateNotificationStateFor characteristic: CBCharacteristic,
        error: Error?
    ) {
        if let error {
            print("""
            [GATT] Subscription failed
              UUID: \(characteristic.uuid.uuidString)
              Error: \(error)
            """)
            return
        }

        print("""
        [GATT] Subscription state
          UUID: \(characteristic.uuid.uuidString)
          Active: \(characteristic.isNotifying)
        """)

        guard characteristic.isNotifying else {
            return
        }

        // Send the oximeter request only after notifications
        // have been successfully enabled.

        if isOximeterCharacteristic(
            peripheral,
            characteristic: characteristic
        ) {
            requestOximeterMeasurement(
                peripheral,
                characteristic: characteristic
            )
        }
    }

    // MARK: - Write Confirmation

    func peripheral(
        _ peripheral: CBPeripheral,
        didWriteValueFor characteristic: CBCharacteristic,
        error: Error?
    ) {
        if let error {
            print("""
            [GATT] Write failed
              UUID: \(characteristic.uuid.uuidString)
              Error: \(error)
            """)

            if isOximeterCharacteristic(
                peripheral,
                characteristic: characteristic
            ) {
                oximeterRequestSent = false
            }

            return
        }

        print("""
        [GATT] Write successful
          UUID: \(characteristic.uuid.uuidString)
        """)
    }

    // MARK: - Descriptor Discovery

    func peripheral(
        _ peripheral: CBPeripheral,
        didDiscoverDescriptorsFor characteristic: CBCharacteristic,
        error: Error?
    ) {
        if let error {
            print("[GATT] Descriptor discovery error: \(error)")
            return
        }

        for descriptor in characteristic.descriptors ?? [] {

            print("""
            [GATT] Descriptor: \(descriptor.uuid.uuidString)
              Characteristic: \(characteristic.uuid.uuidString)
            """)

            peripheral.readValue(for: descriptor)
        }
    }

    // MARK: - Characteristic Updates

    func peripheral(
        _ peripheral: CBPeripheral,
        didUpdateValueFor characteristic: CBCharacteristic,
        error: Error?
    ) {
        if let error {
            print("[GATT] Characteristic update error: \(error)")
            return
        }

        guard let data = characteristic.value else {
            return
        }

        logCharacteristicValue(
            characteristic,
            data: data
        )

        routeMeasurement(
            peripheral,
            characteristic: characteristic,
            data: data
        )
    }

    // MARK: - Descriptor Updates

    func peripheral(
        _ peripheral: CBPeripheral,
        didUpdateValueFor descriptor: CBDescriptor,
        error: Error?
    ) {
        if let error {
            print("[GATT] Descriptor read error: \(error)")
            return
        }

        print("""
        [GATT] Descriptor value
          UUID: \(descriptor.uuid.uuidString)
          Value: \(String(describing: descriptor.value))
        """)
    }
}

// MARK: - Device Filtering

extension TaiDocGATTInspector {

    private func normalizeName(
        _ name: String
    ) -> String {
        name.uppercased()
            .replacingOccurrences(of: "-", with: "")
            .replacingOccurrences(of: " ", with: "")
    }

    private func isSupportedDevice(
        _ name: String
    ) -> Bool {
        let normalizedName = normalizeName(name)

        return targetModels.contains {
            normalizedName.contains($0)
        }
    }

    private func isOximeterCharacteristic(
        _ peripheral: CBPeripheral,
        characteristic: CBCharacteristic
    ) -> Bool {
        let name = normalizeName(peripheral.name ?? "")

        return name.contains("TD8255")
            && characteristic.service?.uuid == oximeterServiceUUID
            && characteristic.uuid == oximeterMeasurementUUID
    }
}

// MARK: - Measurement Subscriptions

extension TaiDocGATTInspector {

   
    private func subscribeToMeasurement(
        _ peripheral: CBPeripheral,
        service: CBService,
        characteristic: CBCharacteristic
    ) {
        let isBloodPressure =
            service.uuid == bloodPressureServiceUUID &&
            characteristic.uuid == bloodPressureMeasurementUUID

        let isOximeter = isOximeterCharacteristic(
            peripheral,
            characteristic: characteristic
        )

        let isWeightScale =
            service.uuid == weightScaleServiceUUID &&
            characteristic.uuid == weightMeasurementUUID

        guard isBloodPressure || isOximeter || isWeightScale else {
            return
        }

        guard characteristic.properties.contains(.indicate)
                || characteristic.properties.contains(.notify) else {
            return
        }

        guard !characteristic.isNotifying else {
            return
        }

        let measurementType: String

        if isBloodPressure {
            measurementType = "blood pressure"
        } else if isOximeter {
            measurementType = "oximeter"
        } else {
            measurementType = "weight scale"
        }

        print("[TAIDOC] Subscribing to \(measurementType) measurements")

        peripheral.setNotifyValue(
            true,
            for: characteristic
        )
    }
    
    // MARK: - Weight Scale Parser

    private func handleWeightMeasurement(_ data: Data) {

        let bytes = Array(data)

        guard bytes.count >= 3 else {
            print("[SCALE] Invalid measurement payload")
            return
        }

        let flags = bytes[0]

        let usesImperial = (flags & 0x01) != 0
        let hasTimestamp = (flags & 0x02) != 0
        let hasUserID = (flags & 0x04) != 0
        let hasBMIAndHeight = (flags & 0x08) != 0

        // MARK: - Weight

        let rawWeight = UInt16(bytes[1])
            | (UInt16(bytes[2]) << 8)

        guard rawWeight != 0xFFFF else {
            print("[SCALE] Measurement unsuccessful")
            return
        }

        let kilograms: Double
        let pounds: Double

        if usesImperial {
            pounds = Double(rawWeight) * 0.01
            kilograms = pounds * 0.45359237
        } else {
            kilograms = Double(rawWeight) * 0.005
            pounds = kilograms / 0.45359237
        }

        var offset = 3

        // MARK: - Timestamp

        var timestamp = "Unavailable"

        if hasTimestamp {
            guard bytes.count >= offset + 7 else {
                print("[SCALE] Invalid timestamp")
                return
            }

            let year = UInt16(bytes[offset])
                | (UInt16(bytes[offset + 1]) << 8)

            timestamp = String(
                format: "%04d-%02d-%02d %02d:%02d:%02d",
                Int(year),
                Int(bytes[offset + 2]),
                Int(bytes[offset + 3]),
                Int(bytes[offset + 4]),
                Int(bytes[offset + 5]),
                Int(bytes[offset + 6])
            )

            offset += 7
        }

        // MARK: - User ID

        var userID = "Unknown"

        if hasUserID {
            guard bytes.count >= offset + 1 else {
                print("[SCALE] Invalid user ID")
                return
            }

            if bytes[offset] != 0xFF {
                userID = String(bytes[offset])
            }

            offset += 1
        }

        // MARK: - BMI and Height

        var bmi: Double?
        var heightMeters: Double?

        if hasBMIAndHeight {
            guard bytes.count >= offset + 4 else {
                print("[SCALE] Invalid BMI and height fields")
                return
            }

            let rawBMI = UInt16(bytes[offset])
                | (UInt16(bytes[offset + 1]) << 8)

            let rawHeight = UInt16(bytes[offset + 2])
                | (UInt16(bytes[offset + 3]) << 8)

            bmi = Double(rawBMI) * 0.1

            heightMeters = usesImperial
                ? Double(rawHeight) * 0.1 * 0.0254
                : Double(rawHeight) * 0.001
        }

        // MARK: - Human-readable output

        let bmiText = bmi.map {
            String(format: "%.1f", $0)
        } ?? "Unavailable"

        let heightText = heightMeters.map {
            String(format: "%.2f m", $0)
        } ?? "Unavailable"

        print("""

        ========================================
        [TAIDOC] TD-2555 Weight Scale
        ========================================
        Weight (kg):  \(String(format: "%.2f", kilograms))
        Weight (lbs): \(String(format: "%.2f", pounds))
        BMI:          \(bmiText)
        Height:       \(heightText)
        User ID:      \(userID)
        Timestamp:    \(timestamp)
        ========================================

        """)
    }


    private func routeMeasurement(
        _ peripheral: CBPeripheral,
        characteristic: CBCharacteristic,
        data: Data
    ) {
        if characteristic.service?.uuid == bloodPressureServiceUUID,
           characteristic.uuid == bloodPressureMeasurementUUID {

            handleBloodPressureMeasurement(data)
            return
        }

        if isOximeterCharacteristic(
            peripheral,
            characteristic: characteristic
        ) {
            handleOximeterMeasurement(data)
            return
        }

        if characteristic.service?.uuid == weightScaleServiceUUID,
           characteristic.uuid == weightMeasurementUUID {

            handleWeightMeasurement(data)
            return
        }
    }
}

// MARK: - Oximeter Commands

extension TaiDocGATTInspector {

    private func requestOximeterMeasurement(
        _ peripheral: CBPeripheral,
        characteristic: CBCharacteristic
    ) {
        guard characteristic.properties.contains(.write),
              characteristic.isNotifying else {
            print("[OXIMETER] Characteristic not ready")
            return
        }

        // Prevent duplicate requests.
        guard !oximeterRequestSent else {
            return
        }

        let commandBuilder = TaidocBusCmd()

        var buffer = [UInt8](
            repeating: 0,
            count: 8
        )

        buffer.withUnsafeMutableBufferPointer { pointer in
            guard let address = pointer.baseAddress else {
                return
            }

            commandBuilder.createCmd49(bySpo2: address)
        }

        let command = Data(buffer)

        oximeterRequestSent = true

        print("""
        [OXIMETER] Requesting measurement
          Command: 0x49
          TX HEX: \(hexString(command))
          Bytes: \(command.count)
        """)

        peripheral.writeValue(
            command,
            for: characteristic,
            type: .withResponse
        )
    }

    // MARK: - Oximeter Response

    
    private func handleOximeterMeasurement(
        _ data: Data
    ) {
        var bytes = Array(data)

        guard bytes.count == 8 else {
            print("[OXIMETER] Invalid response length")
            return
        }

        guard bytes[0] == 0x51,
              bytes[1] == 0x49 else {
            print("[OXIMETER] Unexpected response command")
            return
        }

        // Validate packet checksum.
        let checksum = bytes.dropLast().reduce(UInt8(0)) {
            $0 &+ $1
        }

        guard checksum == bytes[7] else {
            print("[OXIMETER] Invalid checksum")
            return
        }

        let parser = TaidocBusCmd()

        bytes.withUnsafeMutableBufferPointer { pointer in
            guard let address = pointer.baseAddress else {
                return
            }

            let record = parser.parseCmd49(
                address,
                user: CURR_USER
            )

            print("""

            ========================================
            [TAIDOC] TD-8255 Pulse Oximeter
            ========================================
            SpO2:  \(record.value.intValue)%
            Pulse: \(record.pulse) BPM
            ========================================

            """)
        }
    }

}

// MARK: - Blood Pressure Parser

extension TaiDocGATTInspector {

    private func handleBloodPressureMeasurement(
        _ data: Data
    ) {
        let bytes = Array(data)

        guard bytes.count >= 7 else {
            print("[TAIDOC] Invalid blood pressure payload")
            return
        }

        let flags = bytes[0]

        let usesKPa = (flags & 0x01) != 0
        let hasTimestamp = (flags & 0x02) != 0
        let hasPulseRate = (flags & 0x04) != 0
        let hasUserID = (flags & 0x08) != 0
        let hasMeasurementStatus = (flags & 0x10) != 0

        guard let systolic = decodeSFloat(bytes, at: 1),
              let diastolic = decodeSFloat(bytes, at: 3) else {
            print("[TAIDOC] Blood pressure values unavailable")
            return
        }

        let meanArterialPressure = decodeSFloat(
            bytes,
            at: 5
        )

        let pressureUnit = usesKPa ? "kPa" : "mmHg"

        var offset = 7

        // MARK: Optional Timestamp

        if hasTimestamp {
            guard bytes.count >= offset + 7 else {
                print("[TAIDOC] Invalid timestamp field")
                return
            }

            offset += 7
        }

        // MARK: Optional Pulse Rate

        var heartRate: Double?

        if hasPulseRate {
            guard bytes.count >= offset + 2 else {
                print("[TAIDOC] Invalid pulse rate field")
                return
            }

            heartRate = decodeSFloat(
                bytes,
                at: offset
            )

            offset += 2
        }

        // MARK: Optional User ID

        if hasUserID {
            guard bytes.count >= offset + 1 else {
                print("[TAIDOC] Invalid user ID field")
                return
            }

            offset += 1
        }

        // MARK: Optional Measurement Status

        if hasMeasurementStatus {
            guard bytes.count >= offset + 2 else {
                print("[TAIDOC] Invalid measurement status field")
                return
            }
        }

        // MARK: Human-Readable Output

        print("""

        ========================================
        [TAIDOC] TD-3128 Blood Pressure Monitor
        ========================================
        Systolic:  \(formatMeasurement(systolic)) \(pressureUnit)
        Diastolic: \(formatMeasurement(diastolic)) \(pressureUnit)
        Heart Rate: \(formatOptional(heartRate, unit: "BPM"))
        MAP: \(formatOptional(meanArterialPressure, unit: pressureUnit))
        ========================================

        """)
    }
}

// MARK: - IEEE 11073 SFLOAT Decoder

extension TaiDocGATTInspector {

    private func decodeSFloat(
        _ bytes: [UInt8],
        at offset: Int
    ) -> Double? {
        guard offset >= 0,
              offset + 1 < bytes.count else {
            return nil
        }

        let raw = UInt16(bytes[offset])
            | (UInt16(bytes[offset + 1]) << 8)

        // IEEE 11073 reserved and special values.
        switch raw {
        case 0x07FF,
             0x0800,
             0x07FE,
             0x0802,
             0x0801:
            return nil

        default:
            break
        }

        var mantissa = Int(raw & 0x0FFF)
        var exponent = Int((raw >> 12) & 0x000F)

        if (mantissa & 0x0800) != 0 {
            mantissa -= 0x1000
        }

        if (exponent & 0x08) != 0 {
            exponent -= 0x10
        }

        return Double(mantissa)
            * pow(10.0, Double(exponent))
    }
}

// MARK: - Logging Utilities

extension TaiDocGATTInspector {

    private func hexString(
        _ data: Data
    ) -> String {
        data.map {
            String(format: "%02X", $0)
        }.joined(separator: " ")
    }

    private func formatMeasurement(
        _ value: Double
    ) -> String {
        if value.rounded() == value {
            return String(format: "%.0f", value)
        }

        return String(format: "%.2f", value)
    }

    private func formatOptional(
        _ value: Double?,
        unit: String
    ) -> String {
        guard let value else {
            return "Unavailable"
        }

        return "\(formatMeasurement(value)) \(unit)"
    }

    private func logCharacteristicValue(
        _ characteristic: CBCharacteristic,
        data: Data
    ) {
        print("""
        [GATT] Characteristic value
          Service: \(characteristic.service?.uuid.uuidString ?? "Unknown")
          UUID: \(characteristic.uuid.uuidString)
          Bytes: \(data.count)
          HEX: \(hexString(data))
          Decimal: \(Array(data))
        """)
    }

    private func describeProperties(
        _ properties: CBCharacteristicProperties
    ) -> String {
        let mapping: [(CBCharacteristicProperties, String)] = [
            (.broadcast, "Broadcast"),
            (.read, "Read"),
            (.write, "Write"),
            (.writeWithoutResponse, "Write Without Response"),
            (.notify, "Notify"),
            (.indicate, "Indicate"),
            (.authenticatedSignedWrites, "Authenticated Signed Writes"),
            (.extendedProperties, "Extended Properties"),
            (.notifyEncryptionRequired, "Notify Encryption Required"),
            (.indicateEncryptionRequired, "Indicate Encryption Required")
        ]

        return mapping
            .filter { properties.contains($0.0) }
            .map { $0.1 }
            .joined(separator: ", ")
    }
}


