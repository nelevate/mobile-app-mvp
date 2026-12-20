/*!
 @header TD8255.h
 
 @brief This class defiens custom property or function for TD8255.

 
 @author Alvin Yang
 @copyright © 2021 Taidoc. All rights reserved.
 @version 2021/6/16.
 */

#import "POMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD8255 : POMeter

/*!
 @brief Check whether the record is ready.
 
 @param resultBlock Return block.
 */
- (void)checkNewReading:(void(^_Nullable)(BaseRecord *_Nullable record,
                                          ConnErr error))resultBlock;

/*!
 @brief Set configuration of TD8255
 
 @param resultBlock Return block.
 */
- (void)setConfig:(void(^_Nullable)(ConnErr error))resultBlock;

/*!
 @brief Begin monitor data
 
 @param resultBlock Return block.
 */
- (void)enableMonitor:(id<MeasureDelegate>)measureDelegate
          resultBlock:(void(^_Nullable)(ConnErr error))resultBlock;

/*!
 @brief End monitor data
 
 @param resultBlock Return block.
 */
- (void)disableMonitor:(void(^_Nullable)(ConnErr error))resultBlock;

@end

NS_ASSUME_NONNULL_END
