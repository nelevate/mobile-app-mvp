//
//  PORecord.h
//  PCLinkLibrary
//
//  Created by Alvin Yang on 2019/9/2.
//  Copyright © 2019 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface PORecord : BaseRecord

/*! Pulse value. */
@property (assign, nonatomic) int pulse;

/*! Pi value. */
@property (assign, nonatomic) int pi;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length.
 @param len2 rxCmd2 length.
 @param user User number.
 @param mTime Measure time.
 @param value PO value.
 @param pulse Pulse value.
 @param pi Pi value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2 user:(User)user
                         mTime:(NSDate *)mTime value:(NSNumber*)value
                         pulse:(int)pulse pi:(int)pi;

@end

NS_ASSUME_NONNULL_END
