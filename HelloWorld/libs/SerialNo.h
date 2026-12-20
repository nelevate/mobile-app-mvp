/*!
 @header SerialNo.h
 
 @brief This class defines serial number property.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/2.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface SerialNo : BaseRecord

/*! Serial number. */
@property (strong, nonatomic) NSString *serialNo;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length.
 @param len2 rxCmd2 length.
 @param serialNo Serial number.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                          len:(int)len len2:(int)len2 serialNo:(NSString *)serialNo;
@end

NS_ASSUME_NONNULL_END
