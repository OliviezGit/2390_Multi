//**************************************************************************************************
//! @crc        2728314212
//! @file       App_Db.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-09 07:50:00   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreDb.h>
#include <App_Db.h>
#include <App_AppAcc.h>

//RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_2 gDb_tNvParamGeneral_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{0,(TVoid*)&gDb_catList[0],{NULL,0},DB_STAMP}}, //!< tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    21,                                                     //!< u8NewVariable_2
    21,                                                     //!< u8NewVariable_3
    21,                                                     //!< u8NewVariable_4
    21,                                                     //!< u8NewVariable_5
    21                                                      //!< u8NewVariable_6
};

TDbNvParamGeneral_2_2 gDb_tNvParamGeneral_2_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{1,(TVoid*)&gDb_catList[1],{NULL,0},DB_STAMP}}, //!< tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    22,                                                     //!< u8NewVariable
    22,                                                     //!< u8NewVariable_1
    22,                                                     //!< u8NewVariable_2
    22,                                                     //!< u8NewVariable_3
    GE_EEnum01_3,                                           //!< eNewVariable_4
    BI2_ON,                                                 //!< bi2NewVariable_5
    22,                                                     //!< u8NewVariable_6
    GE_EEnum02_1                                            //!< eNewVariable_7
};

TDbRamDatasetStatusApp02 gDb_tRamDatasetStatusApp02 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{2,(TVoid*)&gDb_catList[2],{NULL,0},DB_STAMP}}, //!< tListRoot
    FALSE,                                                  //!< boDatasetValid
    U32_UNDEF,                                              //!< u32DatasetVersion
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_1
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_2
    0,                                                      //!< u8DatasetStatus
    0,                                                      //!< u8DatasetSyncState
    0,                                                      //!< u8DatasetLifecycleRequest
    0                                                       //!< u8DatasetLifecycleAck
};

TDbRamGeneralApp2_1 gDb_tRamGeneralApp2_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{3,(TVoid*)&gDb_catList[3],{NULL,0},DB_STAMP}}, //!< tListRoot
    U8_MIN,                                                 //!< u8LifeByteAppTestStart
    U8_MIN,                                                 //!< u8LifeByteAppFixInit
    U8_MIN,                                                 //!< u8LifeByteAppSafetyInit
    U8_MIN,                                                 //!< u8LifeByteAppPreStart
    U8_MIN,                                                 //!< u8LifeByteAppStartUp
    U8_MIN,                                                 //!< u8LifeByteSetAppVersion
    U8_MIN,                                                 //!< u8LifeByteGetVersionInfo
    U8_MIN,                                                 //!< u8LifeByteAppInit
    U8_MIN,                                                 //!< u8LifeByteAppRun
    U8_MIN,                                                 //!< u8LifeByteAppShutDown
    U8_MIN                                                  //!< u8LifeByteAppTestEnd
};

TDbRamGeneralApp2_2 gDb_tRamGeneralApp2_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{4,(TVoid*)&gDb_catList[4],{NULL,0},DB_STAMP}}, //!< tListRoot
    1,                                                      //!< u8NewVariable
    1,                                                      //!< u8NewVariable_1
    1                                                       //!< u8NewVariable_2
};

//List Set-Struct---------------------------------------------------------------------------------

const TDbSetNvParamGeneral_2 gDb_ctSetNvParamGeneral_2=
{
    {0x5555, 12, TUINT32, DB_VAR},                          //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0x5555, 13, TUINT32, DB_VAR},                          //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0xffff, 14, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    21,                                                     //!< u8Def_NewVariable_2
    {0xffff, 15, TUINT8, DB_VAR},                           //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    21,                                                     //!< u8Def_NewVariable_3
    {0xffff, 16, TUINT8, DB_VAR},                           //!< tInf_NewVariable_4
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_4[2]
    21,                                                     //!< u8Def_NewVariable_4
    {0xffff, 17, TUINT8, DB_VAR},                           //!< tInf_NewVariable_5
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_5[2]
    21,                                                     //!< u8Def_NewVariable_5
    {0xffff, 18, TUINT8, DB_VAR},                           //!< tInf_NewVariable_6
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_6[2]
    21                                                      //!< u8Def_NewVariable_6
};

const TDbSetNvParamGeneral_2_2 gDb_ctSetNvParamGeneral_2_2=
{
    {0x5555, 45, TUINT32, DB_VAR},                          //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0x5555, 46, TUINT32, DB_VAR},                          //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0xffff, 19, TUINT8, DB_VAR},                           //!< tInf_NewVariable
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable[2]
    22,                                                     //!< u8Def_NewVariable
    {0xffff, 20, TUINT8, DB_VAR},                           //!< tInf_NewVariable_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_1[2]
    22,                                                     //!< u8Def_NewVariable_1
    {0xffff, 21, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    22,                                                     //!< u8Def_NewVariable_2
    {0xffff, 22, TUINT8, DB_VAR},                           //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    22,                                                     //!< u8Def_NewVariable_3
    {0xffff, 23, EEENUM01_TYPE, DB_VAR},                    //!< tInf_NewVariable_4
    {GE_EEnum01_0, GE_EEnum01_3},                           //!< aeRng_NewVariable_4[2]
    GE_EEnum01_3,                                           //!< eDef_NewVariable_4
    {0xffff, 24, TBIT2, DB_VAR},                            //!< tInf_NewVariable_5
    {BI2_MIN, BI2_MAX},                                     //!< abi2Rng_NewVariable_5[2]
    BI2_ON,                                                 //!< bi2Def_NewVariable_5
    {0xffff, 25, TUINT8, DB_VAR},                           //!< tInf_NewVariable_6
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_6[2]
    22,                                                     //!< u8Def_NewVariable_6
    {0xffff, 26, EEENUM02_TYPE, DB_VAR},                    //!< tInf_NewVariable_7
    {GE_EEnum02_0, GE_EEnum02_6},                           //!< aeRng_NewVariable_7[2]
    GE_EEnum02_1                                            //!< eDef_NewVariable_7
};

const TDbSetRamDatasetStatusApp02 gDb_ctSetRamDatasetStatusApp02=
{
    {0xffff, 33, TBOOLEAN, DB_VAR},                         //!< tInf_DatasetValid
    {FALSE, TRUE},                                          //!< aboRng_DatasetValid[2]
    FALSE,                                                  //!< boDef_DatasetValid
    {0xffff, 34, TUINT32, DB_VAR},                          //!< tInf_DatasetVersion
    {U32_MIN, U32_MAX},                                     //!< au32Rng_DatasetVersion[2]
    U32_UNDEF,                                              //!< u32Def_DatasetVersion
    {0xffff, 35, TUINT8, 16},                               //!< tInf_DatasetPairSHA256_1
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_1[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_DatasetPairSHA256_1[15][2]
    },
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8Def_DatasetPairSHA256_1[16]
    {0xffff, 36, TUINT8, 16},                               //!< tInf_DatasetPairSHA256_2
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DatasetPairSHA256_2[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_DatasetPairSHA256_2[15][2]
    },
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8Def_DatasetPairSHA256_2[16]
    {0xffff, 37, TUINT8, DB_VAR},                           //!< tInf_DatasetStatus
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetStatus[2]
    0,                                                      //!< u8Def_DatasetStatus
    {0xffff, 38, TUINT8, DB_VAR},                           //!< tInf_DatasetSyncState
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetSyncState[2]
    0,                                                      //!< u8Def_DatasetSyncState
    {0xffff, 39, TUINT8, DB_VAR},                           //!< tInf_DatasetLifecycleRequest
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetLifecycleRequest[2]
    0,                                                      //!< u8Def_DatasetLifecycleRequest
    {0xffff, 40, TUINT8, DB_VAR},                           //!< tInf_DatasetLifecycleAck
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetLifecycleAck[2]
    0                                                       //!< u8Def_DatasetLifecycleAck
};

const TDbSetRamGeneralApp2_1 gDb_ctSetRamGeneralApp2_1=
{
    {0xffff, 0, TUINT8, DB_VAR},                            //!< tInf_LifeByteAppTestStart
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppTestStart[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppTestStart
    {0xffff, 7, TUINT8, DB_VAR},                            //!< tInf_LifeByteAppFixInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppFixInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppFixInit
    {0xffff, 8, TUINT8, DB_VAR},                            //!< tInf_LifeByteAppSafetyInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppSafetyInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppSafetyInit
    {0xffff, 70, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppPreStart
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppPreStart[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppPreStart
    {0xffff, 71, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppStartUp
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppStartUp[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppStartUp
    {0xffff, 72, TUINT8, DB_VAR},                           //!< tInf_LifeByteSetAppVersion
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteSetAppVersion[2]
    U8_MIN,                                                 //!< u8Def_LifeByteSetAppVersion
    {0xffff, 73, TUINT8, DB_VAR},                           //!< tInf_LifeByteGetVersionInfo
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteGetVersionInfo[2]
    U8_MIN,                                                 //!< u8Def_LifeByteGetVersionInfo
    {0xffff, 74, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppInit
    {0xffff, 75, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppRun
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppRun[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppRun
    {0xffff, 76, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppShutDown
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppShutDown[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppShutDown
    {0xffff, 77, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppTestEnd
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppTestEnd[2]
    U8_MIN                                                  //!< u8Def_LifeByteAppTestEnd
};

const TDbSetRamGeneralApp2_2 gDb_ctSetRamGeneralApp2_2=
{
    {0xffff, 78, TUINT8, DB_VAR},                           //!< tInf_NewVariable
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable[2]
    1,                                                      //!< u8Def_NewVariable
    {0xffff, 79, TUINT8, DB_VAR},                           //!< tInf_NewVariable_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_1[2]
    1,                                                      //!< u8Def_NewVariable_1
    {0xffff, 80, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    1                                                       //!< u8Def_NewVariable_2
};

// LIST-TABEL ------------------------------------------------------------------------------------


const TDbVarTabNvm gDb_catVarTabNvParamGeneral_2[7] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_2.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.au32Rng_CrcLastIntFlashParamStored[0], 2012, 0},
    { &gDb_ctSetNvParamGeneral_2.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.au32Rng_RevisionLastIntFlashParamStored[0], 2016, 1},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_2[0], 2020, 2},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_3[0], 2021, 3},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_4[0], 2022, 4},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_5[0], 2023, 5},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_6, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_6[0], 2024, 6}
};

const TDbVarTabNvm gDb_catVarTabNvParamGeneral_2_2[10] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_2_2.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2_2.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au32Rng_CrcLastIntFlashParamStored[0], 3012, 0},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2_2.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au32Rng_RevisionLastIntFlashParamStored[0], 3016, 1},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable[0], 3020, 2},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_1, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_1[0], 3021, 3},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_2[0], 3022, 4},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_3[0], 3023, 5},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_2_2.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.aeRng_NewVariable_4[0], 3024, 6},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_2_2.bi2NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.bi2Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.abi2Rng_NewVariable_5[0], 3026, 7},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_6, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_6[0], 3027, 8},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_7, (TVoid*)&gDb_tNvParamGeneral_2_2.eNewVariable_7, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.eDef_NewVariable_7, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.aeRng_NewVariable_7[0], 3028, 9}
};

const TDbVarTabRam gDb_catVarTabRamDatasetStatusApp02[8] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetValid, (TVoid*)&gDb_tRamDatasetStatusApp02.boDatasetValid, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.boDef_DatasetValid, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.aboRng_DatasetValid[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetVersion, (TVoid*)&gDb_tRamDatasetStatusApp02.u32DatasetVersion, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u32Def_DatasetVersion, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au32Rng_DatasetVersion[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetPairSHA256_1, (TVoid*)&gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_1[0], (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Def_DatasetPairSHA256_1[0], (TVoid*)&gDb_ctSetRamDatasetStatusApp02.aau8Rng_DatasetPairSHA256_1[0][0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetPairSHA256_2, (TVoid*)&gDb_tRamDatasetStatusApp02.au8DatasetPairSHA256_2[0], (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Def_DatasetPairSHA256_2[0], (TVoid*)&gDb_ctSetRamDatasetStatusApp02.aau8Rng_DatasetPairSHA256_2[0][0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetStatus, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetStatus, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetStatus, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetStatus[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetSyncState, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetSyncState, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetSyncState, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetSyncState[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetLifecycleRequest, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetLifecycleRequest[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetLifecycleAck, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetLifecycleAck[0]}
};

const TDbVarTabRam gDb_catVarTabRamGeneralApp2_1[11] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppTestStart, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppTestStart, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppTestStart, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppTestStart[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppFixInit, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppFixInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppFixInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppFixInit[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppSafetyInit, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppSafetyInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppSafetyInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppSafetyInit[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppPreStart, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppPreStart, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppPreStart, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppPreStart[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppStartUp, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppStartUp, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppStartUp, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppStartUp[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteSetAppVersion, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteSetAppVersion, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteSetAppVersion, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteSetAppVersion[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteGetVersionInfo, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteGetVersionInfo, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteGetVersionInfo, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteGetVersionInfo[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppInit, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppInit, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppInit[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppRun, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppRun, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppRun, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppRun[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppShutDown, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppShutDown, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppShutDown, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppShutDown[0]},
    { &gDb_ctSetRamGeneralApp2_1.tInf_LifeByteAppTestEnd, (TVoid*)&gDb_tRamGeneralApp2_1.u8LifeByteAppTestEnd, (TVoid*)&gDb_ctSetRamGeneralApp2_1.u8Def_LifeByteAppTestEnd, (TVoid*)&gDb_ctSetRamGeneralApp2_1.au8Rng_LifeByteAppTestEnd[0]}
};

const TDbVarTabRam gDb_catVarTabRamGeneralApp2_2[3] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamGeneralApp2_2.tInf_NewVariable, (TVoid*)&gDb_tRamGeneralApp2_2.u8NewVariable, (TVoid*)&gDb_ctSetRamGeneralApp2_2.u8Def_NewVariable, (TVoid*)&gDb_ctSetRamGeneralApp2_2.au8Rng_NewVariable[0]},
    { &gDb_ctSetRamGeneralApp2_2.tInf_NewVariable_1, (TVoid*)&gDb_tRamGeneralApp2_2.u8NewVariable_1, (TVoid*)&gDb_ctSetRamGeneralApp2_2.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetRamGeneralApp2_2.au8Rng_NewVariable_1[0]},
    { &gDb_ctSetRamGeneralApp2_2.tInf_NewVariable_2, (TVoid*)&gDb_tRamGeneralApp2_2.u8NewVariable_2, (TVoid*)&gDb_ctSetRamGeneralApp2_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetRamGeneralApp2_2.au8Rng_NewVariable_2[0]}
};

// Database Entry --------------------------------------------------------------------------------

const TDbRoot gDb_ctRoot = 
{
    2,                                                      //u8VersMajor - [NUM] Database Versionnumber Major
    1,                                                      //u8VerMinor - [NUM] Database Versionnumber Minor
    4134644610U,                                            //u32DbmCheckNo - [NUM] Database Check-Number
    5,                                                      //u8ListMax - [NUM] Count of Lists
    &gDb_catList[0]                                         //pctListTab - [STC] Pointer to the first list entry
};

// Database List's -------------------------------------------------------------------------------

const TDbList gDb_catList[5] = 
{
    {
    //!< ** General List Setting
        "NvParamGeneral_2",                                 //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        0,                                                  //!< u8ListIdx - List Index
        7,                                                  //!< u16VarMax - [NUM] Max Variable
        7,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        13,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        142U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_2.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        TRUE,                                               //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_2[0],                  //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        FALSE,                                              //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        FALSE,                                              //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        FALSE,                                              //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        2000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                15928,                                      //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1060,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1061,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    },
    {
    //!< ** General List Setting
        "NvParamGeneral_2_2",                               //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        1,                                                  //!< u8ListIdx - List Index
        10,                                                 //!< u16VarMax - [NUM] Max Variable
        10,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        18,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        197U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_2_2.tListRoot,                 //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_2_2[0],                //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        FALSE,                                              //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        FALSE,                                              //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        FALSE,                                              //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        3000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                15929,                                      //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1062,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1063,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    },
    {
    //!< ** General List Setting
        "RamDatasetStatusApp02",                            //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        2,                                                  //!< u8ListIdx - List Index
        8,                                                  //!< u16VarMax - [NUM] Max Variable
        38,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        41,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        175U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamDatasetStatusApp02.tListRoot,              //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamDatasetStatusApp02[0],             //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        NULL,                                               //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        FALSE,                                              //!< boNvmCrc - [DEF] with CRC
        0,                                                  //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmHeadAddr - [NUM] - only for NVMEM
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    },
    {
    //!< ** General List Setting
        "RamGeneralApp2_1",                                 //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        3,                                                  //!< u8ListIdx - List Index
        11,                                                 //!< u16VarMax - [NUM] Max Variable
        11,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        11,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        200U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamGeneralApp2_1.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamGeneralApp2_1[0],                  //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        NULL,                                               //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        FALSE,                                              //!< boNvmCrc - [DEF] with CRC
        0,                                                  //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmHeadAddr - [NUM] - only for NVMEM
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    },
    {
    //!< ** General List Setting
        "RamGeneralApp2_2",                                 //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        4,                                                  //!< u8ListIdx - List Index
        3,                                                  //!< u16VarMax - [NUM] Max Variable
        3,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        3,                                                  //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        57U,                                                //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamGeneralApp2_2.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamGeneralApp2_2[0],                  //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        NULL,                                               //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        FALSE,                                              //!< boNvmCrc - [DEF] with CRC
        0,                                                  //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmHeadAddr - [NUM] - only for NVMEM
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    }
};

