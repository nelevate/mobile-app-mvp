//
//  TD4257.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2024/12/17.
//  Copyright © 2024 Taidoc. All rights reserved.
//

#import "BGMeter.h"

NS_ASSUME_NONNULL_BEGIN

@interface TD4257 : BGMeter

@property (strong, nonatomic) NSString *revNo;
@property (assign, nonatomic) VetType vetType;

- (instancetype)initWithUUID:(NSUUID *)uuid name:(NSString *)name
                   meterUser:(MeterUser)meterUser
                       revNo:(NSString *)revNo
                   delegate2:(id<BaseConnDelegate>)delegate2;

- (void)getAnimalType:(void(^)(VetType vetType,
                               ConnErr error))resultBlock;

- (void)getEnabledAnimalType:(void(^)(int enabledType,
                                      ConnErr error))resultBlock;
@end

NS_ASSUME_NONNULL_END
