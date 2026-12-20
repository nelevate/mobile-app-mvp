/*!
 @header FWVer.h
 
 @brief This class defines serial number property.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/2.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface FWVer : BaseRecord

/*! Mask version. */
@property (assign, nonatomic) int maskVer;

/*!
 @param rxCmd Command buffer.
 @param rxCmd2 Command buffer2.
 @param mTime Measure time.
 @param value Firmware version.
 @param maskVer Mask version.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                         mTime:(NSDate *)mTime value:(NSNumber*)value
                       maskVer:(int)maskVer;

@end

NS_ASSUME_NONNULL_END
