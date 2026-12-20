//
//  WSRecord.h
//  PCLinkLibrary
//
//  Created by Alvin Yang on 2019/9/2.
//  Copyright © 2019 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface WSRecord : BaseRecord

/*! Stable time. */
@property (assign, nonatomic) int stableTime;
/*! Code. */
@property (assign, nonatomic) int code;
/*! Gender. */
@property (assign, nonatomic) int gender;
/*! Height. */
@property (assign, nonatomic) float height;
/*! Age. */
@property (assign, nonatomic) int iAge;
/*! Age. */
@property (assign, nonatomic) int age;
/*! Bmi. */
@property (assign, nonatomic) double bmi;
/*! Bmr. */
@property (assign, nonatomic) int bmr;
/*! Bf. */
@property (assign, nonatomic) double bf;
/*! Bw. */
@property (assign, nonatomic) double bw;
/*! offFal. */
@property (assign, nonatomic) double offFat;
/*! Amr. */
@property (assign, nonatomic) int amr;
/*! Moisture content. */
@property (assign, nonatomic) double moistureContent;
/*! Muscle ratio. */
@property (assign, nonatomic) double muscleRatio;
/*! Skeleton weight. */
@property (assign, nonatomic) double skeletonWeight;
/*! Knv meter. */
@property (assign, nonatomic) BOOL isKnv;

/*! RiceLake meter. */
@property (assign, nonatomic) BOOL isRiceLake;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length
 @param len2 rxCmd2 length.
 @param user User number.
 @param mTime Measure time.
 @param value Weight value.
 @param valueImperial Weight value.
 @param stableTime Stable time.
 @param code Code value.
 @param gender Gender value.
 @param height Height value.
 @param iAge Meter age value.
 @param age Estimated age value.
 @param bmi Bmi value.
 @param bmr Bmr value.
 @param bf Bf value.
 @param moistureContent Moisture content.
 @param muscleRatio Muscle ratio.
 @param skeletonWeight Skeleton weight.
 @param isKnv Knv meter.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2 len:(int)len
                          len2:(int)len2 user:(User)user mTime:(NSDate *)mTime value:(NSNumber*)value
                         valueImperial:(NSNumber*)valueImperial
                    stableTime:(int)stableTime code:(int)code gender:(GenderType)gender
                        height:(float)height iAge:(int)iAge age:(int)age bmi:(double)bmi
                           bmr:(int)bmr bf:(double)bf bw:(double)bw offFat:(double)offFat
                           amr:(int)amr moistureContent:(double)moistureContent
                   muscleRatio:(double)muscleRatio skeletonWeight:(double)skeletonWeight
                         isKnv:(BOOL)isKnv isRiceLake:(BOOL)isRiceLake;

/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

/*!
@brief Calculate bmi by height and weight

@param ws weight.
 @param height height.
@return float The bmi value.
*/
+ (double)calBmi:(float)ws height:(float)height;

@end

NS_ASSUME_NONNULL_END
