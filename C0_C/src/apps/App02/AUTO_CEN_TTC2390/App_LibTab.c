//**************************************************************************************************
//! @crc        3601863782
//! @file       App_LibTab.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 20:53:53   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreLibTab.h>
#include <App_LibTab.h>

// GLOBAL VARIABLES ================================================================================
// STRUC-BLOCK-Itf
TCoreInp  gCore_tInp;
TCoreOut  gCore_tOut;
TBloCBus gCBus_tCAN_BUS0;

#define OBJ_TAB_MAX 8

TObjTab g_atObjTab[OBJ_TAB_MAX];
TUint16 g_u16ObjTabMax = OBJ_TAB_MAX;

TVoid vAppAutoLibTable( TVoid )
{
    gCBus_tCAN_BUS0.tXAdr.cptCfg = &gCBus_ctCfg_CAN_BUS0;
    g_atObjTab[0].u16Type = (TUint16)STD_BLO_CBUS;
    g_atObjTab[0].pvBloAdr = &gCBus_tCAN_BUS0;

    g_atObjTab[1].u16Type  = (TUint16)STD_STU_DB_SYNC;
    g_atObjTab[1].pvBloAdr = (TVoid*)&gDb_ctSyncRoot;

    g_atObjTab[2].u16Type  = (TUint16)STD_STU_DB;
    g_atObjTab[2].pvBloAdr = (TVoid*)&gDb_ctRoot;

    g_atObjTab[3].u16Type  = (TUint16)STD_STU_VER;
    g_atObjTab[3].pvBloAdr = (TVoid*)&gVer_tInf;

    g_atObjTab[4].u16Type  = (TUint16)STD_STU_PIN;
    g_atObjTab[4].pvBloAdr = (TVoid*)&gPinInfo_ctAppPin;

    g_atObjTab[5].u16Type  = (TUint16)STD_STU_APP;
    g_atObjTab[5].pvBloAdr = (TVoid*)&gApp_tCfg;

    g_atObjTab[6].u16Type  = (TUint16)STD_STU_HCP_OUT;
    g_atObjTab[6].pvBloAdr = (TVoid*)&gCore_tOut;

    g_atObjTab[7].u16Type = (TUint16)STD_STU_HCP_INP;
    g_atObjTab[7].pvBloAdr = (TVoid*)&gCore_tInp;
}
