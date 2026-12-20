//
//  PeakflowRecord.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2023/6/28.
//  Copyright © 2023 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface PeakflowRecord : BaseRecord

@property (assign, nonatomic) uint8_t *rxCmd17;
@property (assign, nonatomic) uint8_t *rxCmd18;
@property (assign, nonatomic) uint8_t *rxCmd19;

/*! PEF */
@property (assign, nonatomic) int pef;

/*! FEV1/FEV6_Percent */
@property (assign, nonatomic) int fev1_6Percent;

/*! FEV1_Interval */
@property (assign, nonatomic) int fev1Interval;

/*! FEV1 */
@property (assign, nonatomic) int fev1;

/*! FEV1 Percent */
@property (assign, nonatomic) int fev1Percent;

/*! FEV6 */
@property (assign, nonatomic) int fev6;

/*! PEF Percent */
@property (assign, nonatomic) int pefPercent;

/*! COPD_Interval */
@property (assign, nonatomic) int copdInterval;

/*! PEF_Interval */
@property (assign, nonatomic) int pefInterval;

/*!
 @brief Initial function.
 
 @param rxCmd command 15 buffer.
 @param rxCmd2 command 16 buffer.
 @param rxCmd17 command 17 buffer.
 @param rxCmd18 command 18 buffer.
 @param rxCmd19 command 19 buffer.
 @param mTime Measure time.
 @param value PEF
 @param fev1_6Percent FEV1/FEV6_Percent
 @param fev1Interval FEV1_Interval
 @param fev1 FEV1
 @param fev1Percent FEV1 Percent
 @param fev6 FEV6
 @param pefPercent PEF Percent
 @param copdInterval COPD_Interval
 @param pefInterval PEF_Interval
 
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *)rxCmd2
                        rxCmd17:(uint8_t *)rxCmd17 rxCmd18:(uint8_t *)rxCmd18
                        rxCmd19:(uint8_t *)rxCmd19 mTime:(NSDate *)mTime
                         value:(NSNumber*)value fev1_6Percent:(int)fev1_6Percent
                  fev1Interval:(int)fev1Interval fev1:(int)fev1
                   fev1Percent:(int)fev1Percent fev6:(int)fev6
                    pefPercent:(int)pefPercent copdInterval:(int)copdInterval
                   pefInterval:(int)pefInterval;

@end

NS_ASSUME_NONNULL_END
