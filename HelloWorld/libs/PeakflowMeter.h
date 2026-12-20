//
//  PeakflowMeter.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2023/6/28.
//  Copyright © 2023 Taidoc. All rights reserved.
//

#import "TwoInOneMeter.h"
#import "PefFev1Interval.h"
#import "PefFev1Standard.h"

NS_ASSUME_NONNULL_BEGIN

@interface PeakflowMeter : TwoInOneMeter

- (void)getRecord:(int)cnt pos:(int)pos resultBlock
                 :(void(^_Nullable)(BaseRecord *_Nullable record,
                                    ConnErr error))resultBlock;

/*!
 @brief Read Peakflow PEF/FEV interval.
 
 @param resultBlock Return block.
 */
- (void)ReadPefFev1Interval:(void(^)(PefFev1Interval *_Nullable pefFev1Interval,
                                     ConnErr error))resultBlock;

/*!
 @brief Read Peakflow PEF/FEV standard.
 
 @param resultBlock Return block.
 */
- (void)ReadPefFev1Standard:(void(^)(PefFev1Standard *_Nullable pefFev1Standard,
                                     ConnErr error))resultBlock;

/*!
 @brief Read Peakflow PEF/FEV default standard.
 
 @param resultBlock Return block.
 */
- (void)ReadPefFev1DefStandard:(void(^)(PefFev1Standard *_Nullable pefFev1Standard,
                                     ConnErr error))resultBlock;

/*!
 @brief Write Peakflow PEF/FEV standard.
 
 @param pef PEF standard
 @param fev1 FEV1 standard
 @param resultBlock Return block.
 */
- (void)WritePefFev1DefStandard:(int)pef fev1:(int)fev1
                    resultBlock:(void(^)(PefFev1Standard *_Nullable pefFev1Standard,
                                         ConnErr error))resultBlock;
@end

NS_ASSUME_NONNULL_END
