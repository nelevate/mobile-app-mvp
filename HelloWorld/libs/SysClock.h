/*!
 @header BaseRecord.h
 
 @brief This class record clock info.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/29.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface SysClock : BaseRecord

/*! Device date and time. */
@property (strong, nonatomic) NSDate *sysClock;

/*!
 @brief Initial function with latest record position.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length.
 @param len2 rxCmd2 length.
 @param sysClock Device data date and time.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2 sysClock:(NSDate *)sysClock;

@end

NS_ASSUME_NONNULL_END
