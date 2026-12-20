//
//  TD2566.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2025/12/17.
//  Copyright © 2025 Taidoc. All rights reserved.
//

#import "TD2560.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD2566 : TD2560

- (void)getUserStatus:(void(^_Nullable)(NSArray *_Nullable userStatus,
                                        ConnErr error))resultBlock;

- (void)setUserProfile:(int)code gender:(GenderType)gender
                height:(int)height age:(int)age
               calUnit:(int)calUnit actLevel:(int)actLevel
              voiceVol:(int)voiceVol lang:(int)lang
           resultBlock:(void(^_Nullable)(WsUserProfile *_Nullable profile,
                                         ConnErr error))resultBlock;

- (void)turnOffMeterToMeasure:(void(^_Nullable)(ConnErr error))resultBlock;

@end

NS_ASSUME_NONNULL_END
