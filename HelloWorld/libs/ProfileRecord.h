/*!
 @header ProfileRecord.h
 
 @brief This class record profile info.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/29.
 */

#import <Foundation/Foundation.h>
#import "BaseRecord.h"

NS_ASSUME_NONNULL_BEGIN

@interface ProfileRecord : BaseRecord

/*! Gateway type. */
@property (strong, nonatomic) NSString *gatewayType;
/*! Gateway id */
@property (strong, nonatomic) NSString *gatewayId;
/*! Device type */
@property (strong, nonatomic) NSString *devType;
/*! APN */
@property (strong, nonatomic) NSString *apn;
/*! Data post address. */
@property (strong, nonatomic) NSString *dataPostAddr;
/*! Data post address. */
@property (strong, nonatomic) NSString *timePostAddr;
/*! Data gets address. */
@property (strong, nonatomic) NSString *dataGetsAddr;
/*! Time gets address */
@property (strong, nonatomic) NSString *timeGetsAddr;

/*!
 @brief Initial function with latest record position.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param args All properties.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *)rxCmd2
                          args:(NSArray *)args;

@end

NS_ASSUME_NONNULL_END
