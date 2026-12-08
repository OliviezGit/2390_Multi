//**************************************************************************************************
//! @crc        2902505346
//! @file       App_LibTab.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 21:12:59   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef __APP_LIBTAB_H__
#define __APP_LIBTAB_H__

// INCLUDES ========================================================================================
#include <ItfCoreAllObj.h>

#include <App_Db_Acc.h>

// GLOBAL VARIABLES ================================================================================

TVoid vAppAutoLibTable( TVoid );


// BLOCKs
extern        TBloCBus gCBus_tCAN_BUS0;
extern const TCBusCfg gCBus_ctCfg_CAN_BUS0;
extern        TBloErr gErr_tDST_InvalidApp01Err;
extern const TErrCfg gErr_ctCfg_DST_InvalidApp01Err;
extern        TBloErr gErr_tDST_Bank1_InvalidApp02Err;
extern const TErrCfg gErr_ctCfg_DST_Bank1_InvalidApp02Err;
extern        TBloErr gErr_tDST_Bank2_InvalidApp02Err;
extern const TErrCfg gErr_ctCfg_DST_Bank2_InvalidApp02Err;
extern        TBloErr gErr_tSYS_TrapApp01Err;
extern const TErrCfg gErr_ctCfg_SYS_TrapApp01Err;
extern        TBloErr gErr_tBrblUDSErr;
extern const TErrCfg gErr_ctCfg_BrblUDSErr;
extern        TBloCSnd gCSnd_tTest_1;
extern const TCSndCfg gCSnd_ctCfg_Test_1;
extern        TBloSil gSil_tEcu0_Safety;
extern const TSilCfg gSil_ctCfg_Ecu0_Safety;
extern        TBloSil gSil_tEcu1_Safety;
extern const TSilCfg gSil_ctCfg_Ecu1_Safety;
extern        TBloSil gSil_tEcuSil;
extern const TSilCfg gSil_ctCfg_EcuSil;
extern        TBloSil gSil_tSensorSupply;
extern const TSilCfg gSil_ctCfg_SensorSupply;

// STRUCTs


#endif // __APP_LIBTAB_H__

