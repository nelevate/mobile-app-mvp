//
//  UUIDUtil.h
//  PCLinkLibraryDemo
//
//  Created by CHENG KAI YANG on 2023/8/23.
//  Copyright © 2023 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

@interface UUIDUtil : NSObject

+ (NSString *)getUUID:(NSString *)key;
+ (NSString *)getUUID:(NSString *)key renew:(BOOL)renew;

@end

NS_ASSUME_NONNULL_END
