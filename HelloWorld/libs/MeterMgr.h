/*!
 @header MeterMgr.h
 
 @brief This class use to identify meter model and transfer to specific class.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/29.
 */

#import <Foundation/Foundation.h>
#import "BaseConnDelegate.h"
#import "TaidocBusCmd.h"
#import "MeasureDelegate.h"

NS_ASSUME_NONNULL_BEGIN

@class BaseMeter;

@interface MeterMgr : NSObject

/*! This property register the delegate of BaseConnDelegate. */
@property (weak, nonatomic) id<BaseConnDelegate> delegate2;

/*! This property register the delegate of BaseConnDelegate. */
@property (weak, nonatomic) id<MeasureDelegate> measureDelegate;
@property (assign, nonatomic) BOOL isMeasuring;
@property (assign, nonatomic) BOOL startMeasuring;


/*! Designated peripheral UUID. */
@property (retain, nonatomic) NSUUID *uuid;
/*! Connected peripheral name. */
@property (strong, nonatomic) NSString *name;
/*! Checking for get record. */
@property (assign, nonatomic) MeterUser meterUser;

/*! Object for taidoc-bus command. */
@property (strong, nonatomic) TaidocBusCmd *taidocBusCmd;

/*! Delay per every tx byte. */
@property (assign, nonatomic) long txOneByteMillis;
/*! Delay per every command. */
@property (assign, nonatomic) long txCommandMillis;
/*! Timeout duration. */
@property (assign, nonatomic) long txRxTimeoutMillis;
/*! Retry time. */
@property (assign, nonatomic) int retryTime;

/*! Initial delay-related properties. */
- (void)initTimes;

/*!
 @brief Initial function.
 
 @param uuid UUID which meter desire to transfer.
 @param name Connected peripheral name.
 @param meterUser checking for get record.
 @param delegate2 Using for Tx/Rx.
 @return instancetype The initial instance.
 */
- (instancetype)initWithUUID:(NSUUID *)uuid name:(NSString *)name
                   meterUser:(MeterUser)meterUser
                   delegate2:(id<BaseConnDelegate>)delegate2;

- (instancetype)initWithV3:(MeterUser)meterUser
                   delegate2:(id<BaseConnDelegate>)delegate2;


/*!
 @brief Detect meter type.
 
 @param resultBlock Return block.
 */
- (void)detectMeter:(void(^)(BaseMeter *_Nullable meter,
                             ConnErr error))resultBlock;

/*!
 @brief Sending and receiving data.
 
 @param buffer The sending buffer.
 @param len Buffer length
 @param recvLength The length of receiving buffer.
 @param recvBlock The result event.
 */
- (void)sendAndReceive:(uint8_t *)buffer
                   len:(int)len recvLength:(int)recvLength
             recvBlock:(void(^_Nullable)(uint8_t *_Nullable recvBuffer,
                                         int8_t recvBufferLen,
                                         ConnErr error))recvBlock;

/*!
 @brief Sending data.
 
 @param buffer The sending buffer.
 @param len Buffer length
 */
- (void)send:(uint8_t *)buffer len:(int)len;

@end

NS_ASSUME_NONNULL_END
