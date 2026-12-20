/*!
 @header BPMeter.h
 
 @brief This class defiens base transmission properties.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/3.
 */

#import "TwoInOneMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface BPMeter : TwoInOneMeter

/*! Sub model. */
@property (strong, nonatomic) NSString *subModel;

/*!
 @brief Initial function.
 
 @param uuid UUID which meter desire to transfer.
 @param name Connected peripheral name.
 @param meterUser checking for get record.
 @param subModel Sub-model of the meter.
 @param delegate2 Using for Tx/Rx.
 @return instancetype The initial instance.
 */
- (instancetype)initWithUUID:(NSUUID *)uuid name:(NSString *)name
                   meterUser:(MeterUser)meterUser subModel:(NSString *)subModel
                   delegate2:(id<BaseConnDelegate>)delegate2;

@end

NS_ASSUME_NONNULL_END
