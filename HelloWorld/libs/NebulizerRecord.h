//
//  NebulizerRecord.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2023/6/28.
//  Copyright © 2023 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface NebulizerRecord : BaseRecord

/*! Total time. */
@property (assign, nonatomic) int totalTime;

- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2 user:(User)user
                         mTime:(NSDate *)mTime value:(NSNumber*)value
                     totalTime:(int)totalTime;
@end

NS_ASSUME_NONNULL_END
