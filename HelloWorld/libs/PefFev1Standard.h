//
//  PefFev1Standard.h
//  PCLinkLibrary
//
//  Created by CHENG KAI YANG on 2023/7/3.
//  Copyright © 2023 Taidoc. All rights reserved.
//

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface PefFev1Standard : BaseRecord

/*! PEF standard */
@property (assign, nonatomic) int pefStandard;

/*! FEV1 standard */
@property (assign, nonatomic) int fev1Standard;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param pefStandard PEF standard
 @param fev1Standard FEV1 standard
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd pefStandard:(int)pefStandard
                  fev1Standard:(int)fev1Standard;

@end

NS_ASSUME_NONNULL_END
