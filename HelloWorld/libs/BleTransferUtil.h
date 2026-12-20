/*!
 @header BleTransferUtil.h
 
 @brief This class imlements transmission of BLE.
 @discussion This class used for scanning process, store paired devices
 and transfering/receiving data.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/7.
 */

#import <Foundation/Foundation.h>
#import <CoreBluetooth/CoreBluetooth.h>
#import "LibEnums.h"
#import "ScanBleDelegate.h"
#import "BaseConnDelegate.h"
#import "BaseMeter.h"
#import "BleDao.h"

NS_ASSUME_NONNULL_BEGIN

@interface BleTransferUtil : NSObject

/*! This property stores scanned peripheral */
@property (strong, atomic) NSMutableArray *scannedPerls;
/*! This property stores available peripheral */
@property (strong, atomic) NSMutableArray *availablePerls;
/*! This property stores paired peripheral */
@property (strong, atomic) NSMutableArray *pairedPerls;

/*!
 @brief The position of peripheral's UUID in array.
 
 @param perlUuid The designated uuid.
 @param array This array contains items which defined by ScanBleDao.
 @return int The position of array.
 */
- (int)indexOfPerlUuids:(NSUUID *)perlUuid inArray:(NSArray *)array;

/*!
 @brief Insert item to scanned array.
 
 @param perl The designated peripheral.
 @param mac The designated mac.
 @param delegate2 The type of ScanBleDelegate to receive scanning event.
 @return BOOL The result of inserting.
 */
- (BOOL)insertScannedPerls:(CBPeripheral *)perl withMac:(NSString *)mac
              withDelegate:(id<ScanBleDelegate>) delegate2;

/*!
 @brief Remove item to scanned array.
 
 @param uuid The designated uuid.
 @return BOOL The result of removing.
 */
- (BOOL)removeScannedPerls:(NSUUID *)uuid;

/*!
 @brief Position of paired array.
 
 @param perlUuid The designated uuid.
 @return int The position of paired array.
 */
- (int)indexOfPairedPerlUuid:(NSUUID *)perlUuid;

/*!
 @brief Insert item to paired array.
 
 @param perl The designated peripheral.
 @param state The designated state(type of BtConnType).
 @return int The position of paired peripheral.
 */
- (int)insertPairedPerl:(CBPeripheral *)perl withState:(BtConnType)state;

/*!
 @brief Insert item to paired array.
 
 @param perl The designated peripheral.
 @param meter The meter model.
 @return int The position of paired peripheral.
 */
- (int)updatePairedPerl:(CBPeripheral *)perl meter:(BaseMeter *_Nullable)meter;

- (int)updatePairedPerl:(CBPeripheral *)perl meterMgr:(MeterMgr *_Nullable)meterMgr;

/*!
 @brief Send data to designated uuid.
 
 @param uuid The designated uuid.
 @param data The sending data.
 */
//- (void)sendData:(NSUUID *)uuid withBuffer:(uint8_t *)data;

/*!
 @brief Receive data from designated peripheral.
 
 @param uuid The designated peripheral.
 @param charc The designated characteristic.
 @return BOOL The result of receiving.
 */
- (BOOL)recvData:(NSUUID *)uuid updateCharc:(CBCharacteristic *)charc;

/*! Removing all scanned peripherals. */
- (void)removeAllScanPerls;

/*! Removing all paired peripherals. */
- (void)removeAllPairedPerls;

/*! Get detected peripherals. */
- (NSArray *)getDetectedPerls;

- (BleDao *)getDetectedPerl;

/*! Get peripheral by name. */
- (BleDao *)getDetectedPerl:(NSString *)name;

/*! Get peripheral by uuid. */
- (BleDao *)getDetectedPerlByUuid:(NSUUID *)uuid;
@end

NS_ASSUME_NONNULL_END
