//**************************************************************************************************
//! @crc        2053079090
//! @file       App_LibTab.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 20:04:17   HYDAC/HCP-CC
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

