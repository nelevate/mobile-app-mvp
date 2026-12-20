/*!
 @header BleUtilDelegate.h
 
 @brief This header defines BleUtil delegates.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/5.
 */

#ifndef BleUtilDelegate_h
#define BleUtilDelegate_h

#import <CoreBluetooth/CoreBluetooth.h>
#import "WSRecord.h"

/*!
 @protocol BleUtilScanDelegate
 
 @brief This delegate used as the process of scanning BLE device.
 @discussion This delegate will be notified when device be scanned or losed.
 */
@protocol BleUtilScanDelegate <NSObject>

@required
/*! Triggered after scanned device signal lost */
- (void)didLoseDev:(NSUUID *)uuid withName:(NSString *)name;
/*! Triggered after device be scanned */
- (void)didScanDev:(NSUUID *)uuid withName:(NSString *)name
               mac:(NSString *)mac;

@end

/*!
 @protocol BleUtilDelegate
 
 @brief This delegate used as the connecting process of BLE device.
 @discussion This delegate will be notified when device
 state is changed.
 */
@protocol BleUtilDelegate <NSObject>

- (void)didScanDev:(NSUUID *)uuid withName:(NSString *)name
               mac:(NSString *)mac;

@required

/*! Triggered when Bluetooth switch is shut down. */
- (void)didUpdateState:(CBCentralManager *)cMgr;
/*! Triggered after Bluetooth connect. */
- (void)didConnectPeripheral:(CBPeripheral *)perl charc:(CBCharacteristic *)charc;
/*! Triggered after Bluetooth disconnect. */
- (void)didDisconnectPeripheral:(CBPeripheral *)perl;

@optional

- (void)didUpdateValue:(CBPeripheral *)perl charc:(CBCharacteristic *)charc;

/*! Triggered after gaining w200 data. */
- (void)didW200Measured:(WSRecord *)record;

/*! Triggered when BP meter is measuring. */
- (void)didBPMeasuring:(CBPeripheral *)peripheral is3261:(BOOL)is3261;

/*! Triggered after gaining RiceLake data. */
- (void)didRiceLakeMeasuring:(CBPeripheral *)record;

/*! Triggered after gaining RiceLake data. */
- (void)didRiceLakeMeasured:(WSRecord *)record;

/*! Triggered when PO meter is measuring. */
- (void)didPOMeasuring:(CBPeripheral *)peripheral;
@end


#endif /* BleUtilDelegate_h */
