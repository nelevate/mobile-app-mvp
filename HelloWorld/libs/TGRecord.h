//
//  TGRecord.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2021/8/17.
//  Copyright © 2021 Taidoc. All rights reserved.
//

#import "BGRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface TGRecord : BGRecord

/*!
@brief Convert to unit2.

@param value original value.
@return float The converted value.
*/
+ (float)convertToUnit2:(float)value;

@end

NS_ASSUME_NONNULL_END
