/*!
 @header ScanBleDao.h
 
 @brief This class stores required parameters of BLE peripheral.
 @discussion This file will be use for BLE scanning process.
 It can receive callback event when BLE devices be searched or disappeard.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/6.
 */

#import <Foundation/Foundation.h>
#import "ScanBleDelegate.h"

NS_ASSUME_NONNULL_BEGIN

//@interface ScanBleDao : NSObject <NSCoding>
@interface ScanBleDao : NSObject <NSSecureCoding>

/*! This property register the delegate of ScanBleDelegate. */
@property (weak, nonatomic) id<ScanBleDelegate> delegate2;
/*! This property stores the UUID. */
@property (strong, nonatomic) NSUUID *uuid;
/*! This property stores the name. */
@property (strong, nonatomic) NSString *name;
/*! This property stores the mac. */
@property (strong, nonatomic) NSString *mac;
/*! This property stores the starting time of scanned device. */
@property (assign, atomic) long secs;
/*! This property stores the RSSI. */
@property (strong, nonatomic) NSNumber *RSSI;

/*!
  @brief Initial function with name, mac and the delegate of ScanBleDelegate.
  
  @param uuid The device UUID.
  @param name The device name.
  @param mac The device mac.
  @param RSSI The device RSSI.
  @param delegate2 The delegate of ScanBleDelegate.
  @return instancetype The initial instance.
  */
 - (instancetype)initUuid:(NSUUID *)uuid withName:(NSString *)name
                  withMac:(NSString *)mac RSSI:(NSNumber *)RSSI
             withDelegate:(id<ScanBleDelegate> _Nullable) delegate2;

 /*!
  @brief Initial function with name, mac, starting time and and the delegate of ScanBleDelegate.

  @param uuid The device UUID.
  @param name The device name.
  @param mac The device mac.
  @param secs The time will be updated when device is scanned.
  @param RSSI The device RSSI.
  @param delegate2 The delegate of ScanBleDelegate.
  @return instancetype The initial instance.
  */
 - (instancetype)initUuid:(NSUUID *)uuid withName:(NSString *)name
                  withMac:(NSString *)mac withSecs:(long)secs
                     RSSI:(NSNumber *)RSSI
         withDelegate:(id<ScanBleDelegate> _Nullable) delegate2;
@end

NS_ASSUME_NONNULL_END
