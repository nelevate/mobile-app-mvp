/*!
 @header BPRecord.h
 
 @brief This class defines BP propertys.
 Ex. 0x25, 0x26.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/30.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface BPRecord : BaseRecord

/*! Dia value. */
@property (assign, nonatomic) int dia;
/*! Map value. */
@property (assign, nonatomic) int mapValue;
/*! Pulse value. */
@property (assign, nonatomic) int pulse;
/*! Arrhy value. */
@property (assign, nonatomic) BOOL arrhy;
/*! Transmit value. */
@property (assign, nonatomic) BOOL transmit;
/*! Average value. */
@property (assign, nonatomic) BOOL avg;
/*! Eve value. */
@property (assign, nonatomic) BOOL eve;
/*! Ihb value. */
@property (assign, nonatomic) IHBType ihb;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length.
 @param len2 rxCmd2 length.
 @param user User number.
 @param mTime Measure time.
 @param value Sys value.
 @param dia Dia value.
 @param mapValue Map value.
 @param pulse Pulse value.
 @param arrhy Arrhy value.
 @param transmit Transmit value.
 @param avg Avg value.
 @param eve Eve value.
 @param ihb Ihb value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *)rxCmd2
                           len:(int)len len2:(int)len2
                          user:(User)user mTime:(NSDate *)mTime value:(NSNumber*)value
                           dia:(int)dia mapValue:(int)mapValue
                         pulse:(int)pulse arrhy:(BOOL)arrhy
                      transmit:(BOOL)transmit avg:(BOOL)avg eve:(BOOL)eve ihb:(IHBType)ihb;

/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

@end

NS_ASSUME_NONNULL_END
