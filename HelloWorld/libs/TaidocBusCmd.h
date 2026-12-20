/*
 @header BaseMeter.h
 
 @brief This class defiens Taidoc-bus related function.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/20.
 */

#import <Foundation/Foundation.h>
#import "StorageNum.h"
#import "DevModel.h"
#import "ProfileRecord.h"
#import "PODevStatus.h"
#import "SysClock.h"
#import "BGRecord.h"
#import "HCTRecord.h"
#import "KTRecord.h"
#import "UARecord.h"
#import "CHOLRecord.h"
#import "HBRecord.h"
#import "TGRecord.h"
#import "LACRecord.h"
#import "BPRecord.h"
#import "TMRecord.h"
#import "PORecord.h"
#import "NebulizerRecord.h"
#import "PeakflowRecord.h"
#import "SerialNo.h"
#import "FWVer.h"
#import "WSRecord.h"
#import "PefFev1Interval.h"
#import "PefFev1Standard.h"
#import "WsUserProfile.h"

NS_ASSUME_NONNULL_BEGIN

@interface TaidocBusCmd : NSObject

/*
 @brief Checksum calculates.
 
 @param buffer Source data.
 @param length Length.
 @return uint8_t Result of checksum.
 */
- (uint8_t)calCheckSum:(unsigned char *)buffer length:(int)length;

/*
 @brief Read PEF/FEV1 standard
 
 @param buffer Command buffer.
 */
- (void)createCmd12:(uint8_t *)buffer;

/*
 @brief Read PEF/FEV1 default standard
 
 @param buffer Command buffer.
 */
- (void)createCmd13:(uint8_t *)buffer;

/*
 @brief Write PEF/FEV1 standard
 
 @param buffer Command buffer.
 */
- (void)createCmd14:(uint8_t *)buffer pefStandard:(int)pefStandard
       fev1Standard:(int)fev1Standard;

/*
 @brief Read device date
 
 @param buffer Command buffer.
 */
- (void)createCmd15:(uint8_t *)buffer dataCnt:(int)dataCnt
            dataIdx:(int)dataIdx;

/*
 @brief Read device PEF, FEV1/FEV6
 
 @param buffer Command buffer.
 */
- (void)createCmd16:(uint8_t *)buffer dataCnt:(int)dataCnt
            dataIdx:(int)dataIdx;

/*
 @brief Read device FEV1, FEV1% and FEV1_interval
 
 @param buffer Command buffer.
 */
- (void)createCmd17:(uint8_t *)buffer dataCnt:(int)dataCnt
            dataIdx:(int)dataIdx;

/*
 @brief Read device FEV6, COPD_interval and PEF%
 
 @param buffer Command buffer.
 */
- (void)createCmd18:(uint8_t *)buffer dataCnt:(int)dataCnt
            dataIdx:(int)dataIdx;

/*
 @brief Read device COPD_interval
 
 @param buffer Command buffer.
 */
- (void)createCmd19:(uint8_t *)buffer dataCnt:(int)dataCnt
            dataIdx:(int)dataIdx;

/*
 @brief Read PEF/FEV1 interval
 
 @param buffer Command buffer.
 */
- (void)createCmd20:(uint8_t *)buffer;

/*
 @brief Read device status
 
 @param buffer Command buffer.
 */
- (void)createCmd21:(uint8_t *)buffer;

/*
 @brief Read SpO@ device status
 
 @param buffer Command buffer.
 */
- (void)createCmd21:(uint8_t *)buffer isSpO2:(BOOL)isSpO2;

/*
 @brief Get project code and time for specific meter.
 
 @param buffer Command buffer.
 @param cmdType Command type.
 */
- (void)createCmd22:(uint8_t *)buffer cmdType:(CmdType)cmdType;

/*
 @brief Read system clock.
 
 @param buffer Command buffer.
 */
- (void)createCmd23:(uint8_t *)buffer;

/*
 @brief Read project code and reversion number.
 
 @param buffer Command buffer.
 */
- (void)createCmd24:(uint8_t *)buffer;

/*
 @brief Read storage data over index and user.
 
 @param buffer Command buffer.
 @param dataIdx Data index.
 @param user User.
 */
- (void)createCmd25:(uint8_t *)buffer dataIdx:(int)dataIdx user:(User)user;

/*
 @brief Read target range or spec range.
 
 @param buffer Command buffer.
 @param isSpecRange Differentiate between types of spec or target ranges
 @param type target range byte2 or spec range byte3
 */
- (void)createCmd2f:(uint8_t *)buffer isSpecRange:(BOOL)isSpecRange
               type:(int)type;
/*
 @brief Read storage data over burst mode for 1035.
 
 @param buffer Command buffer.
 @param user User.
 */
- (void)createBurstModeStart:(uint8_t *)buffer user:(User)user;

/*
 @brief Finish to read storage data over burst mode for 1035.
 
 @param buffer Command buffer.
 @param user User.
 */
- (void)createBurstModeEnd:(uint8_t *)buffer user:(User)user;

/*
 @brief Read storage data by index and user.
 
 @param buffer Command buffer.
 @param dataIdx Data index.
 @param user User.
 */
- (void)createCmd26:(uint8_t *)buffer dataIdx:(int)dataIdx user:(User)user;

/*
 @brief Read serial number.
 
 @param buffer Command buffer.
 */
- (void)createCmd27:(uint8_t *)buffer;

/*
 @brief Read serial number.
 
 @param buffer Command buffer.
 */
- (void)createCmd28:(uint8_t *)buffer;

/*
 @brief Read firmware version.
 
 @param buffer Command buffer.
 @param isPO For SpO2.
 */
- (void)createCmd29:(uint8_t *)buffer isPO:(BOOL)isPO;

/*
 @brief Confirm TD3018C wake-up status.
 @discussion TD3018C issues this command per second,
 and get answer if master is waken up.
 
 @param buffer Command buffer.
 @param abpType Assign to byte 2.
 */
- (void)createCmd2a:(uint8_t *)buffer abpType:(ABPWRITE_TYPE)abpType;

/*
 @brief Read storage count.
 
 @param buffer Command buffer.
 @param user User.
 */
- (void)createCmd2b:(uint8_t *)buffer user:(User)user;

/*
 @brief Read error code.
 
 @param buffer Command buffer.
 */
- (void)createCmd2e:(uint8_t *)buffer;

/*
 @brief Write system flag.
 
 @param rxCmd21 Use received command 21 as argument.
 */
- (void)createCmd31:(uint8_t *)rxCmd21;

/*
 @brief Save date and time.
 
 @param buffer Command buffer.
 */
- (void)createCmd33:(uint8_t *)buffer;

/*
 @brief Creating command 37 by serial number.
 
 @param buffer Command 37 buffer.
 @param buffer2 Command 38 buffer.
 @param serialNo Serial number.
 @throw NSException Serial number is in wrong length.
 */
- (void)createCmd3738:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
             serialNo:(NSString *)serialNo;

/*
 @brief Index to decide which part of system configuration.
 
 @param buffer Command buffer.
 @param datas Datas for byte2~byte4
 */
- (void)createCmd3a:(uint8_t *)buffer datas:(uint8_t *)datas;

/*
 @brief Index to decide which part of system configuration.
 
 @param buffer Command buffer.
 @param datas Datas for byte2~byte4
 @param abpType Type of ABPWRITE_TYPE.
 */
- (void)createCmd3a:(uint8_t *)buffer datas:(uint8_t *)datas
                len:(int)len abpType:(ABPWRITE_TYPE)abpType;

/*
 @brief Read storage data.
 
 @param buffer Command buffer.
 @param interval Datas for byte2~byte4
 @param isReset Type of ABPWRITE_TYPE.
 */
- (void)createCmd41:(uint8_t *)buffer interval:(int)interval
            isReset:(BOOL)isReset;

/*
 @brief Create command 43
 
 @param buffer Command buffer.
 @param datas Byte1:pressure, byte2:hold time, byte3:mode, byte4:neonate
 */
- (void)createCmd43:(uint8_t *)buffer datas:(uint8_t *)datas;

/*
 @brief Get battery status.
 
 @param buffer Command buffer.
 */
- (void)createCmd46:(uint8_t *)buffer;

/*
 @brief SpO2 transfer mode.
 
 @param buffer Command buffer.
 @param datas Byte1:fast transfer, byte2:slow transfer.
 */
- (void)createCmd47:(uint8_t *)buffer datas:(uint8_t *)datas;

/*
 @brief Generate command 49.
 
 @param buffer Command buffer.
 */
- (void)createCmd49:(uint8_t *)buffer;

/*
 @brief Generate command 49 by SpO2.
 
 @param buffer Command buffer.
 */
- (void)createCmd49BySpo2:(uint8_t *)buffer;

/*
 @brief Turn off meter.
 
 @param buffer Command buffer.
 */
- (void)createCmd50:(uint8_t *)buffer;

/*
 @brief Force slave device goes to sleep.
 
 @param buffer Command buffer.
 @param devIdx 0:turn off meter, 1:turn off Bluetooth module.
 */
- (void)createCmd50:(uint8_t *)buffer devIdx:(int)devIdx;

/*
 @brief Clear all memory storage.
 
 @param buffer Command buffer.
 */
- (void)createCmd52:(uint8_t *)buffer;

/*
 @brief Clear all memory storage.
 
 @param buffer Command buffer.
 @param user Which user's memory to be clear.
 */
- (void)createCmd52:(uint8_t *)buffer user:(User)user;

/*
 @brief Dummy frame to master that slave is ready for data transfer.
 
 @param buffer Command buffer.
 */
- (void)createCmd54:(uint8_t *)buffer;

/*
 @brief SpO2 measurement command.
 
 @param buffer Command buffer.
 */
- (void)createCmd61:(uint8_t *)buffer;

/*
 @brief Set TD3261 unit.
 
 @param buffer Command buffer.
 */
- (void)createCmd70:(uint8_t *)buffer;

/*
 @brief Read device storage data with index.
 
 @param buffer Command buffer.
 @param dataIdx Data index.
 */
- (void)createCmd71:(uint8_t *)buffer dataIdx:(int)dataIdx;

/*
 @brief Set weight scale user profile. Buffer size is 22.
 
 @param buffer Command buffer.
 @param datas Arguments buffer. indicates code, gender, height, age, unit
 */
- (void)createCmd7278:(uint8_t *)buffer len:(int)len datas:(uint8_t *)datas;

/*
 @brief Unit setting for TD1035.
 
 @param buffer Command buffer.
 @param tmUnit 1:C, 2:F, 0:disappear.
 */
- (void)createCmd74:(uint8_t *)buffer tmUnit:(int)tmUnit;

/*
 @brief Read device storage data with index.
 
 @param buffer Command buffer.
 @param dataIdx Data index.
 */
- (void)createCmd7278:(uint8_t *)buffer len:(int)len datas:(uint8_t *)datas;

/*
 @brief Read device storage data with index.
 
 @param buffer Command buffer. Buffer size is 22.
 @param dataIdx Data index.
 @param bgType Blood glucose type.
 @param user User.
 */
- (void)createCmd84:(uint8_t *)buffer dataIdx:(int)dataIdx
             bgType:(BGType)bgType user:(User)user;

/*
 @brief Read device 16-bytes serial number.
 
 @param buffer Command buffer. Buffer size is 22.
 */
- (void)createCmd86:(uint8_t *)buffer dataIdx:(int)dataIdx
             bgType:(BGType)bgType user:(User)user;

/*
 @brief Write device 16-bytes serial number..
 
 @param buffer Command buffer. Buffer size is 22.
 @param serialNo Serial number.
 @throw NSException Serial number is in wrong length.
 */
- (void)createCmd87:(uint8_t *)buffer serialNo:(NSString *)serialNo
             bgType:(BGType)bgType user:(User)user;

/*
 @brief Checking the distance of bluetooth device.
 
 @param buffer Command buffer.
 */
- (void)createCmdBa:(uint8_t *)buffer;

/*
 @brief BP unit setting.
 
 @param buffer Command buffer.
 */
- (void)createCmdBd:(uint8_t *)buffer;

/*
 @brief Parse command 0x15 to 0x19.
 
 @param buffer15 Command 15 buffer.
 @param buffer16 Command 16 buffer.
 @param buffer17 Command 17 buffer.
 @param buffer18 Command 18 buffer.
 @param buffer19 Command 19 buffer.
 @return BaseRecord Record defines peakflow data.
*/
- (BaseRecord *)parseCmd15To19:(uint8_t *)buffer15 buffer16:(uint8_t *)buffer16
                      buffer17:(uint8_t *)buffer17 buffer18:(uint8_t *)buffer18
                      buffer19:(uint8_t *)buffer19;

/*
 @brief Parse command 0x12.
 
 @param buffer Command buffer.
 @param byte1 Byte1
 @return PefFev1Standard Result defines Peakflow PEF/FEV1 standard.
 */
- (PefFev1Standard *)parseCmd12:(uint8_t *)buffer byte1:(int)byte1;

/*
 @brief Parse command 0x16.
 
 @param inBuffer Command buffer.
 @param inBuffer2 Command buffer2.
 @return ProfileRecord Result defines protocol info.
 */
- (ProfileRecord *)parseCmd16:(uint8_t *)inBuffer len:(int)len
                    inBuffer2:(uint8_t *)inBuffer2;

/*
 @brief Parse Peakflow PEF/FEV interval.
 
 @param buffer Command buffer.
 @return PefFev1Interval Instance of PEF/FEV interval.
 */
- (PefFev1Interval *)parseCmd20:(uint8_t *)buffer;

/*
 @brief Parse SpO2 device status.
 
 @param buffer Command buffer.
 @return DevModel Result of SpO2.
 */
- (PODevStatus *)parseCmd21ForPO:(uint8_t *)buffer;

/*
 @brief Parse command 0x22.
 
 @param buffer Command buffer.
 @return DevModel Result defines project code, revision number.
 */
- (DevModel *)parseCmd22:(uint8_t *)buffer;

/*
 @brief Parse command 0x22 for system clock purpose.
 
 @param inBuffer command buffer.
 @param inBuffer2 command buffer2.
 @return SysClock Clock detail.
 */
- (SysClock *)parseCmd22ForClock:(uint8_t *)inBuffer len:(int)len
                       inBuffer2:(uint8_t *)inBuffer2;

/*
 @brief Parse command 0x22.
 
 @param buffer Command buffer.
 @return VetType the animal type.
 */
- (VetType)parseCmd22ForVet:(uint8_t *)buffer;

/*
 @brief Parse command 0x22.
 
 @param buffer Command buffer.
 @return An array of user status.
 */
- (NSArray *)parseCmd22ForUserStatus:(uint8_t *)buffer;

/*
 @brief Parse command 0x23 for system clock purpose.
 
 @param buffer Command buffer.
 @return SysClock Clock detail.
 */
- (SysClock *)parseCmd23:(uint8_t *)buffer;

/*
 @brief Parse command 0x24.
 
 @param buffer Command buffer.
 @return DevModel Result defines project code, revision number.
 */
- (DevModel *)parseCmd24:(uint8_t *)buffer;

/*
 @brief Parse command 0x24.
 
 @param buffer Command buffer.
 @return DevModel Result defines project code, revision number.
 */
- (DevModel *)parseCmd24ForPeakflow:(uint8_t *)buffer;

/*
 @brief Parse command 0x25 and 0x26 for BG.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return BaseRecord Result of BG record.
 */
- (BaseRecord *)parseCmd2526ForBg:(uint8_t *)buffer buffer2:(uint8_t *_Nullable)buffer2
                             user:(User)user;

/*
 @brief Parse command 0x25 and 0x26 for BG.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param withoutType2 Require to parse sub type. Ex. KT, HCT etc.
 @return BaseRecord Result of BG record.
 */
- (BaseRecord *)parseCmd2526ForBg:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                             user:(User)user withoutType2:(BOOL)withoutType2;

/*
 @brief Parse command 0x25 and 0x26 for Vet.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param revNo Sub model.
 @return BaseRecord Result of BG record.
 */
- (BaseRecord *)parseCmd2526ForVet:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                              user:(User)user revNo:(NSString *)revNo;

/*
 @brief Parse command 0x25 and 0x26 for BP.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return BaseRecord Result of BP record.
 */
- (BaseRecord *)parseCmd2526ForBp:(uint8_t *)buffer buffer2:(uint8_t *_Nullable)buffer2
                             user:(User)user;

/*
 @brief Parse command 0x25 and 0x26 for BP.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param haveIrb Irb support.
 @return BaseRecord Result of BP record.
 */
- (BPRecord *)parseCmd2526ForBp:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                           user:(User)user haveIrb:(BOOL)haveIrb;

/*
 @brief Parse command 0x25 and 0x26 for 2-in1 meter.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param withoutType2 Require to parse sub type. Ex. KT, HCT etc.
 @param supportIrb Support irb parsing.
 @return BaseRecord Result of BP record.
 */
- (BaseRecord *)parseCmd2526For2in1:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                             user:(User)user withoutType2:(BOOL)withoutType2
                           supportIrb:(BOOL)supportIrb;

/*
 @brief Parse command 0x25 and 0x26 for BP.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return BPRecord Result of BP record.
 */
- (BPRecord *)ParseCmd2526ForBp3140:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                                 user:(User)user;

/*
 @brief Parse command 0x25 and 0x26 for TM.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)ParseCmd2526ForTm:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                             user:(User)user;

/*
 @brief Parse command 0x25 and 0x26 for TM1035.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param is1035 For 1035.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)ParseCmd2526ForTm:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                           user:(User)user is1035:(BOOL)is1035;

/*
 @brief Parse command 0x25 and 0x26 for TM1035.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param is1035 For 1035.
 @param is1261 For 1261.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)ParseCmd2526ForTm:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                           user:(User)user is1035:(BOOL)is1035 is1261:(BOOL)is1261;

/*
 @brief Parse command 0x25 and 0x26 for TM1035.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @param is1035 For 1035.
 @param is1261 For 1261.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)postParseCmd2526ForTm:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                               user:(User)user is1035:(BOOL)is1035
                             is1261:(BOOL)is1261
                            isCmd84:(BOOL)isCmd84;

/*
 @brief Parse command 0x25 and 0x41.
 
 @param buffer Command25 buffer.
 @param buffer2 command41 buffer.
 @param user User.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)ParseCmd2541ForTm:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                           user:(User)user;

/*
 @brief Parse command 0x25 and 0x26/0x41.
 
 @param buffer Input buffer.
 @param user User.
 @param date Measure date.
 @param value Object temperature.
 @param ambValue Ambient temperature.
 @return TMRecord Result of TM record.
 */
- (TMRecord *)parseTmValue:(uint8_t *)buffer
                      user:(User)user date:(NSDate *)date
                     value:(double)value ambValue:(double)ambValue;

/*
 @brief Parse command 0x25 and 0x26 for SpO2.
 
 @param buffer Command25 buffer.
 @param buffer2 command26 buffer.
 @param user User.
 @return PORecord Result of SpO2 record.
 */
- (PORecord *)parseCmd2526ForPo:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                               user:(User)user;

/*
 @brief Parse command 0x27 and 0x28.
 
 @param buffer Command27 buffer.
 @param buffer2 Command28 buffer.
 @param user User.
 @return NebulizerRecord Result of measurement.
 */
- (NebulizerRecord *)parseCmd2526ForNebulizer:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                                  user:(User)user;

/*
 @brief Parse command 0x27 and 0x28.
 
 @param buffer Command27 buffer.
 @param buffer2 Command28 buffer.
 @param user User.
 @return SerialNo Result of measurement.
 */
- (SerialNo *)parseCmd2728:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                            user:(User)user;

/*
 @brief Parse command 0x29.
 
 @param buffer Command29 buffer.
 @return FWVer Result of firmware version.
 */
- (FWVer *)parseCmd29:(uint8_t *)buffer;

/*
 @brief Parse command 0x2b.
 
 @param buffer Command buffer.
 @param user User.
 @return StorageNum Result defines latest idex, count.
 */
- (StorageNum *)parseCmd2b:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x2b.
 
 @param buffer Command buffer.
 @param user User.
 @param isBaseFFFF Base index is ffff.
 @return StorageNum Result defines latest idex, count.
 */
- (StorageNum *)parseCmd2b:(uint8_t *)buffer user:(User)user
                isBaseFFFF:(BOOL)isBaseFFFF;

/*
 @brief Parse command 0x49.
 
 @param buffer Command49 buffer.
 @param user User.
 @return PORecord Result of SpO2.
 */
- (PORecord *)parseCmd49:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x61.
 
 @param buffer Command61 buffer.
 @param user User.
 @return PORecord Result of SpO2.
 */
- (PORecord *)parseCmd61:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x71.
 
 @param buffer Command71 buffer.
 @param user User.
 @return WSRecord Result of weight.
 */
- (WSRecord *)parseCmd71:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x72/0x78.
 
 @param buffer Command72/78 buffer.
 @param user User.
 @return WsUserProfile Result of user profile.
 */
- (WsUserProfile *)parseCmd7278:(uint8_t *)buffer len:(int)len;

/*
 @brief Parse command 0x77.
 
 @param buffer Command77 buffer.
 @param user User.
 @return WSRecord Result of weight.
 */
- (WSRecord *)parseCmd77:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse W200 record
 
 @param buffer Command 33 buffer.
 @param buffer2 Command 55 buffer
 @param len buffer length
 @param len2 buffer length2

 */
- (WSRecord *)parseW200Cmd:(uint8_t *)buffer buffer2:(uint8_t *)buffer2
                       len:(int)len len2:(int)len2;

/*
 @brief Parse RiceLake record
 
 @param buffer Command buffer.
 */
- (WSRecord *)parseRiceLakeCmd:(uint8_t *)buffer;

/*
 @brief Parse command 0x84.
 
 @param buffer Command84 buffer.
 @param user User.
 @return BaseRecord Result of BG record.
 */
- (BaseRecord *)parseCmd84ForBg:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x84.
 
 @param buffer Command84 buffer.
 @param user User.
 @return BPRecord Result of Bp record.
 */
- (BPRecord *)parseCmd84ForBp:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x84.
 
 @param buffer Command84 buffer.
 @param user User.
 @return BPRecord Result of Tm record.
 */
- (TMRecord *)parseCmd84ForTm:(uint8_t *)buffer user:(User)user;

/*
 @brief Parse command 0x86.
 
 @param buffer Command86 buffer.
 @param len buffer length.
 @param user User.
 @return SerialNo Result of serial number.
 */
- (SerialNo *)parseCmd86:(uint8_t *)buffer len:(int)len user:(User)user;

/*
 @brief Parse command.
 
 @param buffer Command buffer.
 */
- (void)parseCmd:(uint8_t *)buffer byte1:(uint8_t)byte1;

/*
 @brief Generate NSDate over args
 
 @param year Year.
 @param month Month.
 @param day Day.
 @param hour Hour.
 @param minute Minute.
 */
- (NSDate *)genDate:(int)year month:(int)month day:(int)day hour:(int)hour minute:(int)minute;

@end

NS_ASSUME_NONNULL_END
