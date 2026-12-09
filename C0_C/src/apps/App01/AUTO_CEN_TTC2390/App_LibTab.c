//**************************************************************************************************
//! @crc        2611574851
//! @file       App_LibTab.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-09 07:50:00   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreLibTab.h>
#include <App_LibTab.h>

// GLOBAL VARIABLES ================================================================================
// STRUC-BLOCK-Itf
TCoreInp  gCore_tInp;
TCoreOut  gCore_tOut;
TBloCBus gCBus_tCAN_BUS0;
TBloErr gErr_tDST_InvalidApp01Err;
TBloErr gErr_tDST_Bank1_InvalidApp02Err;
TBloErr gErr_tDST_Bank2_InvalidApp02Err;
TBloErr gErr_tSYS_TrapApp01Err;
TBloErr gErr_tBrblUDSErr;
TBloCSnd gCSnd_tTest_1;
TBloSil gSil_tEcu0_Safety;
TBloSil gSil_tEcu1_Safety;
TBloSil gSil_tEcuSil;
TBloSil gSil_tSensorSupply;

#define OBJ_TAB_MAX 19

TObjTab g_atObjTab[OBJ_TAB_MAX];
TUint16 g_u16ObjTabMax = OBJ_TAB_MAX;

TVoid vAppAutoLibTable( TVoid )
{
    gCBus_tCAN_BUS0.tXAdr.cptCfg = &gCBus_ctCfg_CAN_BUS0;
    g_atObjTab[0].u16Type = (TUint16)STD_BLO_CBUS;
    g_atObjTab[0].pvBloAdr = &gCBus_tCAN_BUS0;

    gCSnd_tTest_1.tXAdr.cptCfg = &gCSnd_ctCfg_Test_1;
    g_atObjTab[1].u16Type = (TUint16)STD_BLO_CSND;
    g_atObjTab[1].pvBloAdr = &gCSnd_tTest_1;

    gErr_tDST_InvalidApp01Err.tXAdr.cptCfg = &gErr_ctCfg_DST_InvalidApp01Err;
    g_atObjTab[2].u16Type = (TUint16)STD_BLO_ERR;
    g_atObjTab[2].pvBloAdr = &gErr_tDST_InvalidApp01Err;

    gErr_tDST_Bank1_InvalidApp02Err.tXAdr.cptCfg = &gErr_ctCfg_DST_Bank1_InvalidApp02Err;
    g_atObjTab[3].u16Type = (TUint16)STD_BLO_ERR;
    g_atObjTab[3].pvBloAdr = &gErr_tDST_Bank1_InvalidApp02Err;

    gErr_tDST_Bank2_InvalidApp02Err.tXAdr.cptCfg = &gErr_ctCfg_DST_Bank2_InvalidApp02Err;
    g_atObjTab[4].u16Type = (TUint16)STD_BLO_ERR;
    g_atObjTab[4].pvBloAdr = &gErr_tDST_Bank2_InvalidApp02Err;

    gErr_tSYS_TrapApp01Err.tXAdr.cptCfg = &gErr_ctCfg_SYS_TrapApp01Err;
    g_atObjTab[5].u16Type = (TUint16)STD_BLO_ERR;
    g_atObjTab[5].pvBloAdr = &gErr_tSYS_TrapApp01Err;

    gErr_tBrblUDSErr.tXAdr.cptCfg = &gErr_ctCfg_BrblUDSErr;
    g_atObjTab[6].u16Type = (TUint16)STD_BLO_ERR;
    g_atObjTab[6].pvBloAdr = &gErr_tBrblUDSErr;

    gSil_tEcu0_Safety.tXAdr.cptCfg = &gSil_ctCfg_Ecu0_Safety;
    g_atObjTab[7].u16Type = (TUint16)STD_BLO_SIL;
    g_atObjTab[7].pvBloAdr = &gSil_tEcu0_Safety;

    gSil_tEcu1_Safety.tXAdr.cptCfg = &gSil_ctCfg_Ecu1_Safety;
    g_atObjTab[8].u16Type = (TUint16)STD_BLO_SIL;
    g_atObjTab[8].pvBloAdr = &gSil_tEcu1_Safety;

    gSil_tEcuSil.tXAdr.cptCfg = &gSil_ctCfg_EcuSil;
    g_atObjTab[9].u16Type = (TUint16)STD_BLO_SIL;
    g_atObjTab[9].pvBloAdr = &gSil_tEcuSil;

    gSil_tSensorSupply.tXAdr.cptCfg = &gSil_ctCfg_SensorSupply;
    g_atObjTab[10].u16Type = (TUint16)STD_BLO_SIL;
    g_atObjTab[10].pvBloAdr = &gSil_tSensorSupply;

    g_atObjTab[11].u16Type  = (TUint16)STD_STU_CREC;
    g_atObjTab[11].pvBloAdr = (TVoid*)&g_ctCanSigRecRootTab;

    g_atObjTab[12].u16Type  = (TUint16)STD_STU_DB_SYNC;
    g_atObjTab[12].pvBloAdr = (TVoid*)&gDb_ctSyncRoot;

    g_atObjTab[13].u16Type  = (TUint16)STD_STU_DB;
    g_atObjTab[13].pvBloAdr = (TVoid*)&gDb_ctRoot;

    g_atObjTab[14].u16Type  = (TUint16)STD_STU_VER;
    g_atObjTab[14].pvBloAdr = (TVoid*)&gVer_tInf;

    g_atObjTab[15].u16Type  = (TUint16)STD_STU_PIN;
    g_atObjTab[15].pvBloAdr = (TVoid*)&gPinInfo_ctAppPin;

    g_atObjTab[16].u16Type  = (TUint16)STD_STU_APP;
    g_atObjTab[16].pvBloAdr = (TVoid*)&gApp_tCfg;

    g_atObjTab[17].u16Type  = (TUint16)STD_STU_HCP_OUT;
    g_atObjTab[17].pvBloAdr = (TVoid*)&gCore_tOut;

    g_atObjTab[18].u16Type = (TUint16)STD_STU_HCP_INP;
    g_atObjTab[18].pvBloAdr = (TVoid*)&gCore_tInp;
}
