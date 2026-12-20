/*!
 @header POMeter.h
 
 @brief This class defiens base transmission properties for PO.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/4.
 */

#import "TwoInOneMeter.h"
#import "PODevStatus.h"

NS_ASSUME_NONNULL_BEGIN

@interface POMeter : TwoInOneMeter

/*!
 @brief Get device status.
 
 @param resultBlock Return block.
 */
- (void)getDevStatus:(void(^)(PODevStatus *devStatus, ConnErr error))resultBlock;

/*!
 @brief Get firmware version.
 
 @param resultBlock Return block.
 */
- (void)getFWVer:(void (^)(FWVer * _Nullable, ConnErr))resultBlock;

@end

NS_ASSUME_NONNULL_END
