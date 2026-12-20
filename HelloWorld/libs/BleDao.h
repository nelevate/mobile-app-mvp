/*!
 @header BleDao.h
 
 @brief This class handles transmission of BLE peripheral.
 @discussion This file offers designated BLE peripheral's state
 of connection, TX data, RX data.

 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/6.
 */

#import <Foundation/Foundation.h>
#import <CoreBluetooth/CoreBluetooth.h>
#import "LibEnums.h"
#import "MeterMgr.h"

NS_ASSUME_NONNULL_BEGIN

@class BaseMeter;

@interface BleDao : NSObject

/*! This property stores the state of conenction. */
@property (assign, nonatomic) BtConnType connState;
/*! This property stores the peripheral. */
@property (retain, nonatomic) CBPeripheral *perl;
/*! This property stores the buffer of receiving data. */
@property (strong, atomic) NSMutableData *tmpBuff;
/*! This property stores the buffer of receiving data. */
@property (strong, atomic) NSMutableData *recvBuff;
/*! This property stores the buffer of sending data. */
@property (strong, atomic) NSMutableData *sendBuff;
/*! Connected meter that use to process taidoc-bus commands. */
@property (strong, nonatomic) BaseMeter *_Nullable meter;

/*! This property use to separate device model. */
@property (strong, nonatomic) MeterMgr *_Nullable meterMgr;

/*!
 @brief Initial function with peripheral.
 
 @param perl The BLE peripheral.
 @return instancetype The initial instance.
 */
- (instancetype)initWithPerl:(CBPeripheral *)perl;

/*!
 @brief Get characteristic of peripheral.
 
 @return CBCharacteristic The charcteristic of peripheral.
 */
- (CBCharacteristic *)getTaidocWriteCharc;

@end

NS_ASSUME_NONNULL_END
