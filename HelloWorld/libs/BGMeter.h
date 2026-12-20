/*!
 @header BGMeter.h
 
 @brief This class defiens base transmission properties for BG.
 @discussion This class used for transmitting process.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/4.
 */

#import "TwoInOneMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface BGMeter : TwoInOneMeter

/*! -1: unspecified, 0->single param, 1->multiple params. */
@property (assign, nonatomic) int isMultiParam;

- (instancetype)initParentWithUUID:(NSUUID *)uuid name:(NSString *)name
                         meterUser:(MeterUser)meterUser
                         delegate2:(id<BaseConnDelegate>)delegate2;

- (void)didInitMultiParam;

- (void)getSpecRange:(int)mType resultBlock
                    :(void(^_Nullable)(int low, int high,
                                       ConnErr error))resultBlock;

- (void)getRange:(int)type base:(int)base isSpecRange:(BOOL)isSpecRange
     resultBlock:(void(^_Nullable)(int low, int high,
                                   ConnErr error))resultBlock;

- (void)getWarningRange:(BGType)type resultBlock
                    :(void(^_Nullable)(int low, int high,
                                       ConnErr error))resultBlock;
@end

NS_ASSUME_NONNULL_END
