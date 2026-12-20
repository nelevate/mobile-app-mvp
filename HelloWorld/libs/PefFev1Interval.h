/*!
 @header PefFev1Interval.h
 
 @brief This class defines PEF/FEV1 interval.
 
 @author Alvin Yang
 @copyright © 2023 Taidoc. All rights reserved.
 @version 2023/7/3.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface PefFev1Interval : BaseRecord

/*! FEV1 upper limit. */
@property (assign, nonatomic) int fev1UpperLimit;

/*! FEV1 Middle limit. */
@property (assign, nonatomic) int fev1MidLimit;

/*! FEV1 lower limit. */
@property (assign, nonatomic) int fev1LowerLimit;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param fev1UpperLimit PEF/FEV1 Upper limit
 @param fev1MidLimit FEV1 Middle limit
 @param fev1LowerLimit FEV1 lower limit.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd fev1UpperLimit:(int)fev1UpperLimit
                  fev1MidLimit:(int)fev1MidLimit fev1LowerLimit:(int)fev1LowerLimit;

@end

NS_ASSUME_NONNULL_END
