//
//  WsUserProfile.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2025/12/18.
//  Copyright © 2025 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface WsUserProfile : BaseRecord

/*! Device date and time. */
@property (assign, nonatomic) int code;
@property (assign, nonatomic) GenderType gender;
@property (assign, nonatomic) float height;
@property (assign, nonatomic) int age;
@property (assign, nonatomic) int calUnit;
@property (assign, nonatomic) int actLevel;
@property (assign, nonatomic) int voiceVol;
@property (assign, nonatomic) int lang;

/*!
 @param rxCmd Command buffer.
 @param rxCmd2 Command buffer2.
 @param code Guest = 0, User ID start from 1
 @param gender Female = 0, Male =1
 @param height in cm
 @param age integer value
 @param calUnit kg = 0, lb = 1, st = 2
 @param actLevel activity level
 @param voiceVol Value = 0~3 (mute = 0 , volume max = 3)
 @param lang l1 = 1, l2 = 2, ln = n
 
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2
                          code:(int)code gender:(GenderType)gender
                        height:(int)height inch:(int)inch age:(int)age calUnit:(int)calUnit
                      actLevel:(int)actLevel voiceVol:(int)voiceVol
                          lang:(int)lang;

@end

NS_ASSUME_NONNULL_END
