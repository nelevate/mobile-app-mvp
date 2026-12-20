/*!
 @header TD3261.h
 
 @brief This class defiens custom property or function for TD3261.
 
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/5.
 */

#import "TwoInOneMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD3261 : TwoInOneMeter

/* @brief Start measuring.  */
- (void)startMeasure:(id<MeasureDelegate>)measureDelegate;

/* @brief Start measuring.  */
- (void)startMeasure:(BOOL)isAvgMode measureDelegate:(id<MeasureDelegate>)measureDelegate;

@end

NS_ASSUME_NONNULL_END
