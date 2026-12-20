/*!
 @header StorageNum.h
 
 @brief This class defines storage number and position.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/22.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface StorageNum : BaseRecord

/*! Latest record position */
@property (assign, nonatomic) int storageNum;

/*! Latest record position */
@property (assign, nonatomic) int latestPos;

/*!
 @brief Initial function with latest record position.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param user User number.
 @param storageNum Storage number.
 @param latestPos Latest index.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                          user:(User)user storageNum:(int)storageNum latestPos:(int)latestPos;

@end

NS_ASSUME_NONNULL_END
