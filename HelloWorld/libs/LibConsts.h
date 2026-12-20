/*!
 @header LibConsts.h
 
 @brief This header defines common definition.
 
 @author Alvin Yang
 @copyright © 2019 Taidoc. All rights reserved.
 @version 2019/8/6.
 */

#ifndef LibConsts_h
#define LibConsts_h

#define DEBUG_SHOW_TAIDOCBUS_CMD 1
#define DEBUG_ANALYSIS_BP_PKG 0
#define DEBUG_ONETIME_RETRY 0

// bt uuids
/*! THE uuid of SPP. */
#define SPP_UUID @"00001101-0000-1000-8000-00805F9B34FB"

/*! THE uuid of service of temperature. */
#define TM_SERVICE_UUID @"00001809-0000-1000-8000-00805f9b34fb"
/*! THE uuid of characteristic of temperature. */
#define TM_CHARC_UUID @"00002a1c-0000-1000-8000-00805f9b34fb"

/*! THE uuid of service of battery. */
#define BATTERY_SERVICE_UUID @"0000180f-0000-1000-8000-00805f9b34fb"
/*! THE uuid of characteristic of battery. */
#define BATTERY_CHARC_UUID @"00002a19-0000-1000-8000-00805f9b34fb"

/*! THE uuid of service of taidoc-bus. */
#define TAIDOCBUS_SERVICE_UUID @"00001523-1212-EFDE-1523-785FEABCD123"
/*! THE uuid of characteristic of taidoc-bus. */
#define TAIDOCBUS_CHARAC_UUID @"00001524-1212-EFDE-1523-785FEABCD123"

/*! THE uuid of service of KNV. */
#define KNV_SERVICE_UUID @"0000fff0-0000-1000-8000-00805f9b34fb"
/*! THE uuid of characteristic of KNV. */
#define KNV_CHARC_UUID @"0000fff1-0000-1000-8000-00805f9b34fb"

/*! THE uuid of service of Rice Lake. */
#define RICELAKE_SERVICE_UUID @"1248181D-8421-1000-8000-00805F9B34FA"
/*! THE uuid of characteristic of Rice Lake. */
#define RICELAKE_CHARC_UUID @"12482A9D-8421-1000-8000-00805F9B34FA"

#define RICELAKE_DEVICE_ID @"0000000000000000"
#define RICELAKE_DEVICE_TYPE @"RICELAKE"

/*#define BG_LOW      20.0
#define BG_HIGH     600.0
#define KT_LOW      0.1
#define KT_HIGH     8.0
#define HB_LOW      6.8
#define HB_HIGH     24.0
#define LAC_LOW     0.3
#define LAC_HIGH    23.0
#define UA_LOW      3.0
#define UA_HIGH     20.0
#define CHOL_LOW    100.0
#define CHOL_HIGH   500.0
#define HCT_LOW     0.0
#define HCT_HIGH    70.0
#define TG_LOW      70.0
#define TG_HIGH     600.0*/

// Use raw data range instead
#define BG_LOW      20
#define BG_HIGH     600
#define KT_LOW      3
#define KT_HIGH     240
#define HB_LOW      68
#define HB_HIGH     240
#define LAC_LOW     3
#define LAC_HIGH    198
#define UA_LOW      30
#define UA_HIGH     200
#define CHOL_LOW    100
#define CHOL_HIGH   400
#define HCT_LOW     10
#define HCT_HIGH    70
#define TG_LOW      70
#define TG_HIGH     600

#endif /* Consts_h */
