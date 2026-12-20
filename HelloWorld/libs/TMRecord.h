/*!
 @header TMRecord.h
 
 @brief This class defines TM propertys.
 Ex. 0x25, 0x26.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/30.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface TMRecord : BaseRecord

/*! Begin time of measuring. */
@property (assign, nonatomic) NSDate *beginTime;
/*! Object type */
@property (assign, nonatomic) MeasureType objType;
/*! isTxed value. */
@property (assign, nonatomic) double isTxed;
/*! Ambient temperature value. */
@property (assign, nonatomic) double ambValue;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length.
 @param len2 rxCmd2 length.
 @param user User number.
 @param mTime Measure time.
 @param value Sys value.
 @param beginTime Begin time of measuring.
 @param objType Object type.
 @param isTxed isTxed value.
 @param ambValue Ambient temperature value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2
                          user:(User)user mTime:(NSDate *)mTime value:(NSNumber*)value
                           beginTime:(NSDate *)beginTime objType:(MeasureType)objType
                      isTxed:(BOOL)isTxed ambValue:(double)ambValue;

/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

@end

NS_ASSUME_NONNULL_END
