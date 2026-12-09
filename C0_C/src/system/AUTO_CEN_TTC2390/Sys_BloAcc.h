//**************************************************************************************************
//! @crc        3464429115
//! @file       Sys_BloAcc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-09 07:50:00   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef _SYS_BLOACC_
#define _SYS_BLOACC_
#include <ItfTypes.h>
#include <Sys_AppAcc.h>
// All block instances
typedef enum
{
    INST_APP_APP01_CBUS_CAN_BUS0,
    INST_APP_APP01_ERR_DST_INVALIDAPP01ERR,
    INST_APP_APP01_ERR_DST_BANK1_INVALIDAPP02ERR,
    INST_APP_APP01_ERR_DST_BANK2_INVALIDAPP02ERR,
    INST_APP_APP01_ERR_SYS_TRAPAPP01ERR,
    INST_APP_APP01_ERR_BRBLUDSERR,
    INST_APP_APP01_CSND_TEST_1,
    INST_APP_APP01_SIL_ECU0_SAFETY,
    INST_APP_APP01_SIL_ECU1_SAFETY,
    INST_APP_APP01_SIL_ECUSIL,
    INST_APP_APP01_SIL_SENSORSUPPLY,
    INST_BLO_MAX
} EBloInst;

// Struct with information about master application and applications with access
typedef struct
{
    TChar       achBloType[32]; // [STR] block type
    EBloInst    eBloInst;       // [ENU] block instance
    EAppId      eMaster;        // [ENU] Master application
    TUint32     u32Access;      // [DEF] Applications with access
} TAppBloAcc;

extern const TAppBloAcc g_atBloAppAccess[INST_BLO_MAX];

#endif
