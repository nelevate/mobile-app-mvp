/*!
 @header BaseConnDelegate.h
 
 @brief This header defines delegate for BaseConn class.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/20.
 */

#ifndef BaseConnDelegate_h
#define BaseConnDelegate_h

#include "LibEnums.h"

NS_ASSUME_NONNULL_BEGIN

/*!
 @protocol BaseConnProtocol
 
 @brief This protocol defines tx/rx function for bluetooth.
 */
@protocol BaseConnDelegate <NSObject>

@required

/*!
 @brief Send data.
 
 @param uuid The designated peripheral.
 @param buffer The sending data.
 @return BOOL Result.
 */
- (BOOL)send:(NSUUID *)uuid buffer:(uint8_t *)buffer len:(int)len;

/*!
 @brief Receive data to designated length.
 
 @param uuid The designated peripheral.
 @param length The length of receiving data.
 @param recvBlock2 The result event.
 @return BOOL Result.
 */

- (BOOL)receive:(NSUUID *)uuid length:(int)length
      recvBlock2:(void(^)(uint8_t *, int8_t))recvBlock2;

/*!
 @brief Sending and receiving data.
 
 @param uuid The designated peripheral.
 @param buffer The sending buffer.
 @param len Buffer length
 @param recvLength The length of receiving buffer.
 @param recvBlock The result event.
 */
- (void)sendAndReceive:(NSUUID *)uuid buffer:(uint8_t *)buffer
            len:(int)len recvLength:(int)recvLength
             recvBlock:(void(^)(uint8_t *_Nullable, int8_t, ConnErr))recvBlock;

@end

NS_ASSUME_NONNULL_END

#endif /* BaseConnDelegate_h */
