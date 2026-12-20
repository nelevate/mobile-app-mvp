/*!
 @header LibEnums.h
 
 @brief Common enumeration.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/6.
 */

#ifndef LibEnums_h
#define LibEnums_h

/*!
 @typedef BtConnType
 
 @brief A enum about the state of connection of BLE peripheral.
 @discussion The values of this enum represent any phase of connection status.
 
 @field STATE_NONE Initial state.
 @field STATE_LISTEN Listening device.
 @field STATE_CONNECTING Connecting device.
 @field STATE_CONNECTED Device have been connected.
 @field STATE_CONNECTED_BY_LISTEN_MODE Device have been
 connected by listen mode.
 @field STATE_SCANED_DEVICE Device have been scanned.
 */
typedef enum : NSInteger {
    STATE_NONE,
    STATE_LISTEN,
    STATE_CONNECTING,
    STATE_CONNECTED,
    STATE_CONNECTED_BY_LISTEN_MODE,
    STATE_SCANED_DEVICE,
} BtConnType;

/*!
 @typedef BGType
 
 @brief Blood Glucose type
 
 @field GENERAL General type of BG.
 @field AC Mesuring before meal.
 @field PC Measuring after meal.
 @field QC Meauring by QC purpose.
 @field HEMATOCRIT Type of hematocrit.
 @field KETONE Type of ketone.
 @field HB Type of Hemoglobin.
 @field UA Type of Uric acid.
 @field CHOL Type of cholesterol.
 @field LACTATE Type of Lactate.
 @field TYPE_UNKNOWN Type of unknow.
 */
typedef enum : NSInteger {
    GENERAL = 0,
    AC = 1,
    PC = 2,
    QC = 3,
    HEMATOCRIT = 6,
    KETONE = 7,
    HB = 10,
    UA = 11,
    CHOL = 12,
    LACTATE = 13,
    TG = 14,
    TYPE_UNKNOWN = 99
} BGType;

/*!
 @typedef MeasureType
 
 @brief Type of measure.
 
 @field M_BG Type of BG.
 @field M_BP Type of BP.
 @field M_SPO2 Type of SpO2.
 @field M_BODY_WEIGHT Type of body weight.
 @field M_STEP Type of step.
 @field M_EAR Type of ear temperature.
 @field M_FORE_HEAD Type of forehead temperature.
 @field M_HEMATOCRIT Type of hematocrit.
 @field M_HB Type of Hemoglobin.
 @field M_KT Type of ketone.
 @field M_LACTATE Type of Lactate.
 @field M_UA Type of Uric acid.
 @field M_CHOL Type of cholesterol.
 */
typedef enum : NSInteger {
    M_BG = 1,
    M_BP = 2,
    M_SPO2 = 7,
    M_BODY_WEIGHT = 8,
    M_STEP = 9,
    M_TM_EAR = 60,
    M_TM_FOREHEAD = 61,
    M_TM_ARMPIT = 62,
    M_TM_RECTAL = 63,
    M_TM_OBJ_SURFACE = 64,
    M_TM_ROOM = 65,
    M_TM_CHILD = 66,
    M_HEMATOCRIT = 90,
    M_HB = 91,
    M_KT = 92,
    M_LACTATE = 93,
    M_UA = 94,
    M_CHOL = 95,
    M_TG = 96,
} MeasureType;

/*!
 @typedef MeterModel
 
 @brief Meter model.
 */
typedef enum : NSInteger {
    _UNKNOWN,
    /*! 2-in-1 */
    _TD3223, _TD3252, _TD3258, _TD3261, _TD3250,
    /*! BG */
    _TD4183, _TD4268, _TD4216, _TD4172, _TD4256, _TD4257, _TD4272, _TD4127, _TD4282, _TD4283, _TD4279,
    /*! BG. When 0x2b, basic buad rate is 19200 and basic index is 0xffff. */
    _TD4255, _TD4240, _TD4277,
    /*! BG. When 0x2b, basic buad rate is 9600 and basic index is 0xffff. */
    _TD4230,
    /*! BP */
    _TD3132, _TD3128, _TD3129, _TD3140, _TD3280,
    /*! IRT */
    _TD1261, _TD1107, _TD1035,
    /*! Nebulizer, Peak Flow */
    _TD7015, _TD7301,
    /*! SpO2 */
    _TD8002, _TD8201, _TD8255,
    /*! Weight scale */
    _TD2500, _TD2501, _TD2551, _TD2552, _TD2555, _TD2599, _TD2598, _TD2560, _TD2566
} MeterModel;

/*!
 @typedef MeterUser
 
 @brief User type for measuring.
 */
typedef enum : NSUInteger {
    SINGLE_USER_TYPE_ZERO = 0,
    SINGLE_USER_TYPE_ONE = 1,
    TWO_USERS = 2,
    FOUR_USERS = 4,
} MeterUser;


/*!
 @typedef MeterUser
 
 @brief User number for getting record.
 */
typedef enum : NSUInteger {
    CURR_USER = 0,
    USER1 = 1,
    USER2 = 2,
    USER3 = 3,
    USER4 = 4,
    USER5 = 5,
    USER6 = 6,
    USER7 = 7,
    USER8 = 8,
    USER9 = 9,
    USER10 = 10,
    ALL_USER = 0x7a,
} User;

/*!
 @typedef BatteryStatus
 
 @brief Status of battery.
 
 @field GOOD Good.
 @field LOW Low.
 @field DEAD Dead.
 */
typedef enum : NSInteger {
    BATTERY_NONE = 0,
    GOOD = 1,
    LOW = 2,
    DEAD = 3
} BatteryStatus;

/*!
 @typedef CmdType
 
 @brief Byte 3 of cmmmand22 for Taidoc-bus.
 */
typedef enum : NSInteger {
    WAKEUP_METER,
    PROJ_CODE,
    CLOCK_YEAR,
    CLOCK_MONTH_AND_DAY,
    CLOCK_HOUR_AND_MINUTE,
    ANIMAL_TYPE,
    USER_STATUS,
} CmdType;


/*!
 @typedef GenderType
 
 @brief Type of gender.
 
 @field FEMALE Female.
 @field MALE Male.
 @field NOT_DEFINE Not define.
 */
typedef enum : NSInteger {
    GEN_FEMALE = 0,
    GEN_MALE = 1,
    GEN_NOT_DEFINE = -1
} GenderType;

/*!
 @typedef IHBType
 
 @brief Type of IHB for BP.
 */
typedef enum : NSInteger {
    NORMAL = 0,
    IHB = 1,
    TACHYCARDIA_OR_BRADYCARDIA = 2,
    VARIED_HEART_RATE = 3,
    ATRAIL_FIBRILLATION = 4,
} IHBType;

/*!
 @typedef ABPWRITE_TYPE
 
 @brief Type of ABPWRITE_TYPE for BP.
 */
typedef enum : NSInteger {
    APB_GENERAL = 0,
    APB_DAY_TIME = 1,
    APB_NIGHT_TIME = 2,
    APB_SPECIAL_TIME = 3,
    APB_BACK_LIGHT = 4,
} ABPWRITE_TYPE;

/*!
 @typedef VALUE_STATE
 
 @brief State of value.
 */
typedef enum : NSInteger {
    VALUE_NORMAL = 0,
    VALUE_HIGH = 1,
    VALUE_LOW = 2,
    VALUE_INVALID = -1
} VALUE_STATE;

/*!
 @typedef ConnErr
 
 @brief A enum about the error of connection of BLE peripheral.
 
 @field ERR_NONE None error.
 @field ERR_CONN Connection error.
 @field ERR_TIMEOUT Communication timeout.
 */
typedef enum : NSInteger {
    ERR_NONE,
    ERR_CONN,
    ERR_TIMEOUT,
    ERR_CHECKSUM,
    ERR_INTERRUPT,
} ConnErr;

/*!
 @typedef TMUNIT
 
 @brief Unit of Temperature.
 
 @field OFF Disappear.
 @field UNIT_C Celcius.
 @field UNIT_F Fahrenheit.
 */
typedef enum : NSInteger {
    TMUNIT_OFF = 0,
    TMUNIT_UNIT_C = 1,
    TMUNIT_UNIT_F = 2
} TMUNIT;

/*!
 @typedef VetType
 
 @brief Type of vet.
 
 @field VET_UNKNOWN unknow type.
 @field VET_CAT Cat.
 @field VET_DOG Dog.
 @field VET_COW Cow.
 */
typedef enum : NSInteger {
    VET_UNKNOWN = 0,
    VET_CAT = 1,
    VET_DOG = 2,
    VET_COW = 3,
} VetType;

/*!
 @typedef Supported Type
 
 @brief Supported type.
 
 @field NO_SUPPORT no support.
 @field CAT_ENABLE Cat enabled.
 @field DOG_ENABLE Dog enabled.
 @field COW_ENABLE Cow enabled.
 */
typedef enum : NSInteger {
    NO_SUPPORT = 0,
    CAT_ENABLED = 1,
    DOG_ENABLED = 2,
    COW_ENABLED = 4,
} VetTypeEnabled;

/*!
 @typedef VetSRType
 
 @brief Spec range type of the animal type meter.
 
 @field VET_SP_BG_CAT Cat glucose.
 @field VET_SP_KT_CAT Cat ketone.
 @field VET_SP_BG_DOG Dog glucose.
 @field VET_SP_KT_DOG Dog ketone.
 */
typedef enum : NSInteger {
    VET_SP_BG_CAT = 0,
    VET_SP_KT_CAT = 1,
    VET_SP_BG_DOG = 7,
    VET_SP_KT_DOG = 9,
} VetSRType;

#endif /* Enums_h */
