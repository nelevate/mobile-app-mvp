/*!
 @header KTRecord.h
 
 @brief This class defines KT propertys.
 Ex. 0x25, 0x26.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/30.
 */

#import <Foundation/Foundation.h>
#import "BGRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface KTRecord : BGRecord

/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

@end

NS_ASSUME_NONNULL_END
