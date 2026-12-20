/*!
 @header BaseMeter.h
 
 @brief This class defiens base transmission properties.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/20.
 */

#import <Foundation/Foundation.h>
#import "BaseMeterDelegate.h"
#import "StorageNum.h"
#import "MeterMgr.h"
#import "DevModel.h"
#import "FWVer.h"
#import "SerialNo.h"
#import "SysClock.h"

NS_ASSUME_NONNULL_BEGIN

@interface BaseMeter : MeterMgr

/*! This property register the delegate of BaseMeterDelegate. */
@property (weak, nonatomic) id<BaseMeterDelegate> meterDelegate;

/*!
 @brief Wakeup meter.
 
 @param resultBlock Return block.
 */
- (void)wakeup:(void(^)(ConnErr error))resultBlock;

/*!
 @brief Get meter clock.
 
 @param resultBlock Return block.
 */
- (void)getSysClock:(void(^)(SysClock *_Nullable sysClock,
                             ConnErr error))resultBlock;

/*!
 @brief Read meter model, include project code, sub model and user.
 
 @param resultBlock Return block.
 */
- (void)getDevModel:(void(^)(DevModel *_Nullable devModel,
                             ConnErr error))resultBlock;

/*!
 @brief Get Serial number.
 
 @param user User number.
 @param resultBlock Return block.
 */
- (void)getSerialNo:(User)user resultBlock
                   :(void(^)(SerialNo *_Nullable fwVer,
                             ConnErr error))resultBlock;

/*!
 @brief Get firmware version.
 
 @param isPO For SpO2.
 @param resultBlock Return block.
 */
- (void)getFWVer:(BOOL)isPO resultBlock
                :(void(^)(FWVer *_Nullable fwVer,
                          ConnErr error))resultBlock;

/*!
 @brief Get records.
 
 @param user User number.
 @param resultBlock Return block.
 */
- (void)getRecords:(User)user resultBlock
                  :(void(^)(NSArray *records,
                            ConnErr error))resultBlock;

/*!
 @brief Get record.
 
 @param user User.
 @param pos Record position.
 */
- (void)getRecord:(User)user pos:(int)pos resultBlock
                         :(void(^_Nullable)(BaseRecord *_Nullable record,
                                   ConnErr error))resultBlock;

/*!
 @brief Get storage count.
 @discussion Command 0x2b
 
 @param user User number.
 @param resultBlock Return block.
 */
- (void)getStorageCount:(User)user resultBlock
                       :(void(^)(StorageNum *_Nullable storageNum,
                                 ConnErr error))resultBlock;

/*!
 @brief Set meter date.
 
 @param resultBlock Return block.
 */
- (void)setSysClock:(void(^)(ConnErr error))resultBlock;

/*!
 @brief Get battery status.
 
 @param resultBlock Return block.
 */
- (void)getBattery:(void(^)(BatteryStatus status, ConnErr error))resultBlock;

/*! Turn off meter. */
- (void)turnOffMeter;

/*!
 @brief Clear storage data.
 
 @param user User number.
 @param resultBlock Return block.
 */
- (void)clearRecords:(User)user resultBlock
                    :(void(^)(ConnErr error))resultBlock;

/*!
 @brief Check user type. Using for get record.
 
 @param user User type can not be AllUser.
 @throw NSException Method can't be invoke.
 */
- (void)checkUserType:(User)user;

- (void)getUnit:(void(^_Nullable)
                 (int unit, ConnErr error))resultBlock;
@end

NS_ASSUME_NONNULL_END
