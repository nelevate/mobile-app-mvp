/*!
 @header BleUtil.h
 
 @brief This class imlements BLE-related functions.
 @discussion This class pack necessary delegates(CBCentralManagerDelegate,
 CBPeripheralDelegate,ScanBleDelegate) and develops some connecting functions.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/5.
 */

#import <Foundation/Foundation.h>
#import "BleUtilDelegate.h"
#import "ScanBleDelegate.h"
#import "BaseMeter.h"

NS_ASSUME_NONNULL_BEGIN

@class UIView;
@class BleTransferUtil;

@interface BleUtil : NSObject <CBCentralManagerDelegate,
    CBPeripheralDelegate, ScanBleDelegate, BaseConnDelegate>

/*! This property register the delegate of BleUtilScanDelegate. */
@property (weak, nonatomic) id<BleUtilScanDelegate> bleUtilScanDelegate;
/*! This property register the delegate of BleUtilDelegate. */
@property (weak, nonatomic) id<BleUtilDelegate> bleUtilDelegate;
/*! This property used for transmission. */
@property (strong, nonatomic) BleTransferUtil *bleTransUtil;
/*! This property checked by didDiscoverPeripheral. If it's YES,
the next step(connectPerl) will be ignored. */
@property (assign, nonatomic) BOOL scanOnly;

/*! This property use to separate device model. */
@property (strong, nonatomic) MeterMgr *_Nullable meterMgr;

/*!
 @brief Initial function for scanning purpose.
 
 @param inDelegate The delegate of BleUtilScanDelegate.
 @return instancetype The initial instance.
 */
- (instancetype)initWithScan:(id<BleUtilScanDelegate>)inDelegate;

/*!
 @brief Initial function for scanning and connecting purpose.
 
 @param inDelegate The delegate of BleUtilDelegate.
 @return instancetype The initial instance.
 */
- (instancetype)initWithoutScan:(id<BleUtilDelegate>)inDelegate;

/*! Disconnect all peripherals */
- (void)cancelAllPerlConnect;

/*!
 @brief Disconnect peripheral
 
 @param perl The designated peripheral.
 @param needDisconn Does the peripheral need disconnecting.
 @return int The position of paired peripherals.
 */
- (int)cancelPerlConnect:(CBPeripheral *)perl needDisconn:(BOOL)needDisconn;

/*! Check the switch sttus of Bluetooth. */
- (BOOL)confirmBt;

/*! Swith to listen mode. */
- (void)switchToListen;

/*! Swith to pause mode. */
- (void)pauseListen;

/*!
 @brief The list of name that will be verified by BLE scanning.
 
 @param names The array of name.
 */
- (void)updateValidNames:(NSArray *)names;

- (void)updateValidServices:(NSArray *)services;

/*!
 @brief The list which can enable its notification of Characteristic after discovering service.
 
 @param uuids The array of allowed characteristic UUID.
 */
- (void)setCharcNotifyList:(NSArray *)uuids;

- (void)startCmdAnalyze;
- (void)endCmdAnalyze;
- (NSArray *)getAnalyzeThroughput;
@end

NS_ASSUME_NONNULL_END
