/*!
 @header TD3140.h
 
 @brief This class defiens custom property or function for TD3140.
 
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/4.
 */

#import "BPMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD3140 : BPMeter

/* @brief Start measuring.  */
- (void)startMeasure:(id<MeasureDelegate>)measureDelegate;

/* @brief Start measuring.  */
- (void)startMeasure:(BOOL)isAvgMode measureDelegate:(id<MeasureDelegate>)measureDelegate;

/*
 @brief Set unit.
 
 @param user User number.
 @param isKpa Kpa unit.
 @param resultBlock Return block.
 */
- (void)setBPUnit:(User)user isKpa:(BOOL)isKpa resultBlock
               :(void(^)(ConnErr error))resultBlock;

@end

NS_ASSUME_NONNULL_END
