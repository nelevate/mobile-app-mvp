/*!
 @header W200.h
 
 @brief This class defiens base transmission properties for WS(KNV).
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/12/17.
 */

#import "WSMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface W200 : WSMeter

- (void)getRecord:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
      resultBlock:(void(^_Nullable)(BaseRecord *_Nullable record,
                              ConnErr error))resultBlock;

@end

NS_ASSUME_NONNULL_END
