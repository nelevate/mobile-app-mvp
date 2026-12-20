/*!
 @header BleUtil.h
 
 @brief This class imlements Bluetooth-related functions.
 @discussion This class pack necessary delegates(CBCentralManagerDelegate,
 CBPeripheralDelegate,ScanBleDelegate) and develops some connecting functions.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2020/9/18.
 */

#import <Foundation/Foundation.h>
#import <ExternalAccessory/ExternalAccessory.h>
#import "BleUtil.h"

NS_ASSUME_NONNULL_BEGIN

extern NSString *EADSessionDataReceivedNotification;
extern NSString *EADSessionTimeoutNotification;

@interface BtUtil : NSObject <EAAccessoryDelegate,
    NSStreamDelegate, BaseConnDelegate>

/*! This property use to separate device model. */
@property (strong, nonatomic) MeterMgr *_Nullable meterMgr;
@property (strong, nonatomic) BaseMeter *_Nullable meter;

+ (BtUtil *)sharedBtUtil;

- (void)setupForAccessory: (nullable EAAccessory *)inAccessory
          withProtocolStr: (nullable NSString *)inStrProtocol;

- (BOOL)openSession;
- (void)closeSession;

- (void)writeData;
- (void)writeData: (NSData *)data;
- (NSUInteger)readBytesAvailable;
- (void)readData;
- (NSData *)readData: (NSUInteger)len;

@end

NS_ASSUME_NONNULL_END
