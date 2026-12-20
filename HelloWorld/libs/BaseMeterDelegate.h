/*!
 @header BaseMeterDelegate.h
 
 @brief This header defines delegate for BaseMeter class.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/9/3.
 */

#ifndef BaseMeterDelegate_h
#define BaseMeterDelegate_h

#import "BaseRecord.h"

/*!
 @protocol BaseMeterProtocol
 
 @brief This protocol defines getRecord function for meter.
 */
@protocol BaseMeterDelegate <NSObject>

@required

/*!
 @brief Get record.
 
 @param user User.
 @param pos Record position.
 */
- (void)getRecord:(User)user pos:(int)pos resultBlock
                         :(void(^_Nullable)(BaseRecord *_Nullable record,
                                   ConnErr error))resultBlock;

@end

#endif /* BaseMeterDelegate_h */
