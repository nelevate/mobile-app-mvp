/*!
 @header BaseRecord.h
 
 @brief This class record data from get-data-command.
 Ex. 0x25, 0x26.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/22.
 */

#import <Foundation/Foundation.h>
#import "LibEnums.h"
#import "LibConsts.h"

NS_ASSUME_NONNULL_BEGIN

@interface BaseRecord : NSObject

/*! Rx buffers. */
@property (assign, nonatomic) uint8_t *rxCmd;
@property (assign, nonatomic) uint8_t *rxCmd2;
@property (assign, nonatomic) int len;
@property (assign, nonatomic) int len2;

/*! Measurement time. */
@property (assign, nonatomic) NSDate *mTime;
/*! User. */
@property (assign, nonatomic) User user;
/*! State of value. */
@property (assign, nonatomic) VALUE_STATE valueState;
@property (assign, nonatomic) VALUE_STATE outOfSpec;
/*! Main type. */
@property (assign, nonatomic) BGType type1;
/*! Sub type. */
@property (assign, nonatomic) BGType type2;
/*! Sub argument type. */
@property (assign, nonatomic) BGType subArgType1;
/*! Sub type of sub argument. */
@property (assign, nonatomic) BGType subArgType2;
/*! Sub argument2 type. */
@property (assign, nonatomic) BGType subArg2Type1;
/*! Sub type of sub argument2. */
@property (assign, nonatomic) BGType subArg2Type2;


/*! Main value. */
@property (strong, nonatomic) NSNumber *value;
/*! Main value. */
@property (strong, nonatomic) NSNumber *valueImperial;
/*! Highest value. */
@property (strong, nonatomic) NSNumber *high;
/*! Lowest value. */
@property (strong, nonatomic) NSNumber *low;

/*! Sub argument value. */
@property (strong, nonatomic) NSNumber *subArgValue;
/*! Sub arguemnt highest value. */
@property (strong, nonatomic) NSNumber *subArgHigh;
/*! Sub argument lowest value. */
@property (strong, nonatomic) NSNumber *subArgLow;

/*! Sub argument2 value. */
@property (strong, nonatomic) NSNumber *subArg2Value;
/*! Sub arguemnt2 highest value. */
@property (strong, nonatomic) NSNumber *subArg2High;
/*! Sub argument2 lowest value. */
@property (strong, nonatomic) NSNumber *subArg2Low;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length
 @param len2 rxCmd2 length
 @param user User number.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t * _Nullable)rxCmd2
                          len:(int)len len2:(int)len2 user:(User)user;

/*!
 @brief Initial function.
 
 @param rxCmd command buffer.
 @param rxCmd2 command buffer2.
 @param len rxCmd length
 @param len2 rxCmd2 length
 @param user User number.
 @param mTime Measure time.
 @param type1 Main type..
 @param type2 Sub type.
 @param value Main value.
 @return instancetype The initial instance.
 */
- (instancetype)initWithRxCmds:(uint8_t *)rxCmd rxCmd2:(uint8_t *_Nullable)rxCmd2
                           len:(int)len len2:(int)len2
                          user:(User)user mTime:(NSDate *)mTime type1:(BGType)type1
                         type2:(BGType)type2 value:(NSNumber*)value;

- (void)initRange;
- (void)initSpecRange:(NSNumber *)specHi specLo:(NSNumber *)specLo;

/*!
 @brief Convert rxCmds to string.
 
 @return NSString The converted string.
 */
- (NSString *)convertRxCmdsToString;

/*!
 @brief Removing unnecessary symbols, except ',' and string.
 
 @param cmd Requested command.
 @param len cmd length.
 @return uint8_t The converted string.
 */
- (NSString *)convertToFmtString:(uint8_t *)cmd len:(int)len;

/*!
 @brief Trim header and tail string.
 
 @return NSString Converted string.
 */
- (NSString *)trimHeaderAndTail;

@end

NS_ASSUME_NONNULL_END
