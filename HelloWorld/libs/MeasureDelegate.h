/*!
@header BaseMeterDelegate.h

@brief This header defines delegate for TD3140 measuring.

@author Alvin Yang
@copyright © 2019 Taidoc. All rights reserved.
@version 2019/12/4.
*/

#ifndef MeasureProtocol_h
#define MeasureProtocol_h

/*!
 @protocol MeasureDelegate
 
 @brief This header defines delegate for TD3140 measuring.
 */
@protocol MeasureDelegate <NSObject>

@required

/*!
 @brief Get record.
 
 @param sys Sys
 */
- (void)measuring:(int)sys;

/*!
 @brief Remain seconds by average mode measurement.
 
 @param second Second
 */
- (void)remainSeconds:(int)second;

/*!
 @brief Get record.
 
 @param buffer output command
 */
- (void)measureCmd:(uint8_t *)buffer len:(int)len;

/*!
 @brief Get record.
 
 @param sys Sys
 @param dia Dia
 @param pulse Pulse
 @param map MAP
 @param error Error status.
 */
- (void)finishMeasuring:(int)sys dia:(int)dia pulse:(int)pulse
                    map:(int)map error:(int)error;

/*!
 @brief Get wave record.
 
 @param wave0 Wave0
 @param wave1 Wave1
 */
- (void)getPOWave:(int)wave0 wave1:(int)wave1;

/*!
 @brief Get PO record.
 
 @param po PO value
 @param pi PI value
 @param pulse Pulse value
 */
- (void)getPOHR:(int)po pi:(float)pi pulse:(int)pulse;

/*!
 @brief Finish record monitoring.
 
 @param error Error status.
 */
- (void)finishPOMonitor:(int)error;

@end


#endif /* MeasureProtocol_h */
