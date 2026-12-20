//
//  RiceLakeMeter.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2021/10/19.
//  Copyright © 2021 Taidoc. All rights reserved.
//

#import "WSMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface RiceLakeMeter : WSMeter

- (void)getRecord:(uint8_t *)buffer
      resultBlock:(void(^_Nullable)(BaseRecord *_Nullable record,
                              ConnErr error))resultBlock;

@end

NS_ASSUME_NONNULL_END
