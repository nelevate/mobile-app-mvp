/*!
 @header BGRecord.h
 
 @brief This class defines BG propertys.
 Ex. 0x25, 0x26.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/22.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface BGRecord : BaseRecord

/*! Support sim card. */
@property (assign, nonatomic) BOOL transmit;

/*! Ambient value during measurement. */
@property (assign, nonatomic) int ambientValue;

/*! Code number. */
@property (assign, nonatomic) int codeNo;

/*! Vet mode. */
@property (assign, nonatomic) int vetMode;

/*! Vet type. */
@property (assign, nonatomic) int vetType;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param user User number.
 @param mTime Measure time.
 @param type1 Main type..
 @param type2 Sub type.
 @param value Main value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *)rxCmd2
                        user:(User)user mTime:(NSDate *)mTime type1:(BGType)type1
                         type2:(BGType)type2 value:(NSNumber*)value codeNo:(int)codeNo
                         transmit:(BOOL)transmit ambientValue:(int)ambientValue;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param user User number.
 @param mTime Measure time.
 @param type1 Main type..
 @param type2 Sub type.
 @param value Main value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *)rxCmd2
                          user:(User)user mTime:(NSDate *)mTime type1:(BGType)type1
                         type2:(BGType)type2 value:(NSNumber*)value vetMode:(int)vetMode
                       vetType:(int)vetType;


/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

/*!
 @brief Calculate HB by hct
 
 @param value Hct value.
 @return float The Hb result.
 */
- (float)calHbByHct:(float)value;

@end

NS_ASSUME_NONNULL_END
