/*!
 @header TD1035.h
 
 @brief This class defiens base transmission properties for TD1035.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/4.
 */

#import "TMMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD1035 : TMMeter

/*!
 @brief Set unit.
 
 @param unit Unit mode.0:off, 1:Celcius, 2:Fehrenheit.
 @param resultBlock Return block.
 */
- (void)setUnit:(TMUNIT)unit resultBlock
               :(void(^)(ConnErr error))resultBlock;

/*!
 @brief Get record over burst mode.
 
 @param user User.
 @param start Start burst or stop.
 */
- (void)burstMode:(User)user start:(BOOL)start;

@end

NS_ASSUME_NONNULL_END
