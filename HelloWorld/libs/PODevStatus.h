/*!
 @header PODevStatus.h
 
 @brief This class record profile info.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/29.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface PODevStatus : BaseRecord

/*! Global flag. */
@property (assign, nonatomic) int globalFlag;

/*! Status code. */
@property (assign, nonatomic) int statusCode;

/*!
 @brief Initial function with latest record position.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param globalFlag global flag.
 @param statusCode Status code.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
        globalFlag:(int)globalFlag statusCode:(int)statusCode;

@end

NS_ASSUME_NONNULL_END
