/*!
 @header DevModel.h
 
 @brief This class defines model info.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/28.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface DevModel : BaseRecord

/*! Project code. */
@property (assign, nonatomic) MeterUser mUser;

/*! Project code. */
@property (strong, nonatomic) NSString *projCode;

/*! Revision number. */
@property (strong, nonatomic) NSString * revNo;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param mUser Meter user.
 @param projCode Project code.
 @param revNo Revision number.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                         mUser:(MeterUser)mUser projCode:(NSString *)projCode revNo:(NSString *)revNo;
@end

NS_ASSUME_NONNULL_END
