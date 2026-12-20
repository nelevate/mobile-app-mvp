/*!
 @header TwoInOneMeter.h
 
 @brief This class defiens base transmission properties for 2-in-1 meter.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/4.
 */

#import <Foundation/Foundation.h>
#import "BaseMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TwoInOneMeter : BaseMeter<BaseMeterDelegate>

/*! Without type2 for BG. */
@property (assign, nonatomic) BOOL withoutType2;

/*! IRB support for BP. */
@property (assign, nonatomic) BOOL supportIRB;

/*! Mask of kpa unit. */
@property (assign, nonatomic) int kpaMask;

/*! Mask of mmhg unit. */
@property (assign, nonatomic) int mmhgMask;

/*!
 @brief Parse command 0x25 and 0x26.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return BaseRecord Result of BP record.
 */
- (BaseRecord *)parseBuffer:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                      user:(User)user;

@end

NS_ASSUME_NONNULL_END
