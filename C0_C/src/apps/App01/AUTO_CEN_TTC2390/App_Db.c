//**************************************************************************************************
//! @crc        1228404970
//! @file       App_Db.c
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

#include <ItfCoreDb.h>
#include <App_Db.h>
#include <App_AppAcc.h>

//RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_1 gDb_tNvParamGeneral_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{0,(TVoid*)&gDb_catList[0],{NULL,0},DB_STAMP}}, //!< tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8DST_Arquus_Pn
    11,                                                     //!< u8NewVariable_1
    11,                                                     //!< u8NewVariable_2
    11,                                                     //!< u8NewVariable_3
    GE_EEnum01_0,                                           //!< eNewVariable_4
    {11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F} //!< af32NewVariable_5
};

TDbNvParamGeneral_1_1 gDb_tNvParamGeneral_1_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{1,(TVoid*)&gDb_catList[1],{NULL,0},DB_STAMP}}, //!< tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    {12, 12, 12, 12, 12, 12, 12},                           //!< au8NewVariable
    GE_EEnum02_6,                                           //!< eNewVariable_4
    1                                                       //!< u8NewVariable_5
};

TDbRamSharedParameters gDb_tRamSharedParameters =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{2,(TVoid*)&gDb_catList[2],{NULL,0},DB_STAMP}}, //!< tListRoot
    FALSE,                                                  //!< boDatasetValid
    0U,                                                     //!< u32DatasetVersion
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_1
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_2
    0,                                                      //!< u8DatasetLifecycleRequest
    0                                                       //!< u8DatasetLifecycleAck
};

TDbRamReturnValues gDb_tRamReturnValues =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{3,(TVoid*)&gDb_catList[3],{NULL,0},DB_STAMP}}, //!< tListRoot
    I16_UNDEF,                                              //!< i16RetValReadParameters
    0,                                                      //!< u16IndexParamValueInvalid
    FALSE,                                                  //!< boIntFlashParamCopied
    FALSE,                                                  //!< boIoDdiBrblExists
    I16_MAX,                                                //!< i16RetValSwitchToBootloader
    FALSE,                                                  //!< boUdsBrblReady
    I16_MAX,                                                //!< i16RetValBrblValidate
    I16_MAX,                                                //!< i16RetValBrblKeyRead
    I16_MAX,                                                //!< i16RetValUdsCallbacks
    U8_MAX,                                                 //!< u8CurrentLevelAccess
    I16_MAX,                                                //!< i16RetValPtcUdsConfigureBootloaderSwitch
    U8_MAX                                                  //!< u8CurrentDiagSession
};

TDbRam_ReleaseInfo gDb_tRam_ReleaseInfo =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{4,(TVoid*)&gDb_catList[4],{NULL,0},DB_STAMP}}, //!< tListRoot
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1},                                   //!< au8TTC_ECU_ProdCode
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1},                                   //!< au8TTC_ECU_Serial_Number
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8TTC_ECU_BootLoaderDateVersion
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Ecu_Mnemonic
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Ecu_Hardware_PN
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Ecu_BL_PN
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Ecu_Brbl_PN
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8APDB_ApplicationDateVersion
    {67, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Ecu_MSW_PN
    U16_MAX,                                                //!< u16UdsResponseCodeReadDIDHard
    U16_MAX,                                                //!< u16UdsResponseCodeReadDIDBL
    U16_MAX,                                                //!< u16UdsResponseCodeReadDIDBRBL
    0,                                                      //!< u16DataLenHardware
    0,                                                      //!< u16DataLenBL
    0                                                       //!< u16DataLenBRBL
};

TDbRamEcuDiagnostic gDb_tRamEcuDiagnostic =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{5,(TVoid*)&gDb_catList[5],{NULL,0},DB_STAMP}}, //!< tListRoot
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0}                                             //!< au8EcuTrapInfo
};

TDbRamGeneralApp1_1 gDb_tRamGeneralApp1_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{6,(TVoid*)&gDb_catList[6],{NULL,0},DB_STAMP}}, //!< tListRoot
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

TDbRamGeneralApp1_2 gDb_tRamGeneralApp1_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{7,(TVoid*)&gDb_catList[7],{NULL,0},DB_STAMP}}, //!< tListRoot
    1,                                                      //!< u8NewVariable
    1,                                                      //!< u8NewVariable_1
    1,                                                      //!< u8NewVariable_2
    1,                                                      //!< u8NewVariable_3
    1                                                       //!< u8NewVariable_4
};

//List Set-Struct---------------------------------------------------------------------------------

const TDbSetNvParamGeneral_1 gDb_ctSetNvParamGeneral_1=
{
    {0x5555, 41, TUINT32, DB_VAR},                          //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0x5555, 42, TUINT32, DB_VAR},                          //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0x5555, 43, TUINT8, 16},                               //!< tInf_DST_Arquus_Pn
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_DST_Arquus_Pn[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_DST_Arquus_Pn[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_DST_Arquus_Pn[16]
    {0xffff, 1, TUINT8, DB_VAR},                            //!< tInf_NewVariable_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_1[2]
    11,                                                     //!< u8Def_NewVariable_1
    {0xffff, 2, TUINT8, DB_VAR},                            //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    11,                                                     //!< u8Def_NewVariable_2
    {0xffff, 3, TUINT8, DB_VAR},                            //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    11,                                                     //!< u8Def_NewVariable_3
    {0xffff, 4, EEENUM01_TYPE, DB_VAR},                     //!< tInf_NewVariable_4
    {GE_EEnum01_0, GE_EEnum01_3},                           //!< aeRng_NewVariable_4[2]
    GE_EEnum01_0,                                           //!< eDef_NewVariable_4
    {0xffff, 5, TFLOAT32, 8},                               //!< tInf_NewVariable_5
    {
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[0][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[1][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[2][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[3][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[4][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[5][2]
        { F32_MIN, F32_MAX },                               //!< aaf32Rng_NewVariable_5[6][2]
        { F32_MIN, F32_MAX }                                //!< aaf32Rng_NewVariable_5[7][2]
    },
    {11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F} //!< af32Def_NewVariable_5[8]
};

const TDbSetNvParamGeneral_1_1 gDb_ctSetNvParamGeneral_1_1=
{
    {0x5555, 9, TUINT32, DB_VAR},                           //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0x5555, 44, TUINT32, DB_VAR},                          //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0xffff, 6, TUINT8, 7},                                 //!< tInf_NewVariable
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_NewVariable[5][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_NewVariable[6][2]
    },
    {12, 12, 12, 12, 12, 12, 12},                           //!< au8Def_NewVariable[7]
    {0xffff, 10, EEENUM02_TYPE, DB_VAR},                    //!< tInf_NewVariable_4
    {GE_EEnum02_0, GE_EEnum02_6},                           //!< aeRng_NewVariable_4[2]
    GE_EEnum02_6,                                           //!< eDef_NewVariable_4
    {0xffff, 11, TUINT8, DB_VAR},                           //!< tInf_NewVariable_5
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_5[2]
    1                                                       //!< u8Def_NewVariable_5
};

const TDbSetRamSharedParameters gDb_ctSetRamSharedParameters=
{
    {0xffff, 27, TBOOLEAN, DB_VAR},                         //!< tInf_DatasetValid
    {FALSE, TRUE},                                          //!< aboRng_DatasetValid[2]
    FALSE,                                                  //!< boDef_DatasetValid
    {0xffff, 28, TUINT32, DB_VAR},                          //!< tInf_DatasetVersion
    {U32_MIN, U32_MAX},                                     //!< au32Rng_DatasetVersion[2]
    0U,                                                     //!< u32Def_DatasetVersion
    {0xffff, 29, TUINT8, 16},                               //!< tInf_DatasetPairSHA256_1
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
    {0xffff, 30, TUINT8, 16},                               //!< tInf_DatasetPairSHA256_2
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
    {0xffff, 31, TUINT8, DB_VAR},                           //!< tInf_DatasetLifecycleRequest
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetLifecycleRequest[2]
    0,                                                      //!< u8Def_DatasetLifecycleRequest
    {0xffff, 32, TUINT8, DB_VAR},                           //!< tInf_DatasetLifecycleAck
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetLifecycleAck[2]
    0                                                       //!< u8Def_DatasetLifecycleAck
};

const TDbSetRamReturnValues gDb_ctSetRamReturnValues=
{
    {0x5555, 57, TINT16, DB_VAR},                           //!< tInf_RetValReadParameters
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValReadParameters[2]
    I16_UNDEF,                                              //!< i16Def_RetValReadParameters
    {0x5555, 58, TUINT16, DB_VAR},                          //!< tInf_IndexParamValueInvalid
    {U16_MIN, U16_MAX},                                     //!< au16Rng_IndexParamValueInvalid[2]
    0,                                                      //!< u16Def_IndexParamValueInvalid
    {0x5555, 66, TBOOLEAN, DB_VAR},                         //!< tInf_IntFlashParamCopied
    {FALSE, TRUE},                                          //!< aboRng_IntFlashParamCopied[2]
    FALSE,                                                  //!< boDef_IntFlashParamCopied
    {0x5555, 1065, TBOOLEAN, DB_VAR},                       //!< tInf_IoDdiBrblExists
    {FALSE, TRUE},                                          //!< aboRng_IoDdiBrblExists[2]
    FALSE,                                                  //!< boDef_IoDdiBrblExists
    {0x5555, 1066, TINT16, DB_VAR},                         //!< tInf_RetValSwitchToBootloader
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValSwitchToBootloader[2]
    I16_MAX,                                                //!< i16Def_RetValSwitchToBootloader
    {0x5555, 50, TBOOLEAN, DB_VAR},                         //!< tInf_UdsBrblReady
    {FALSE, TRUE},                                          //!< aboRng_UdsBrblReady[2]
    FALSE,                                                  //!< boDef_UdsBrblReady
    {0x5555, 52, TINT16, DB_VAR},                           //!< tInf_RetValBrblValidate
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValBrblValidate[2]
    I16_MAX,                                                //!< i16Def_RetValBrblValidate
    {0x5555, 53, TINT16, DB_VAR},                           //!< tInf_RetValBrblKeyRead
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValBrblKeyRead[2]
    I16_MAX,                                                //!< i16Def_RetValBrblKeyRead
    {0x5555, 51, TINT16, DB_VAR},                           //!< tInf_RetValUdsCallbacks
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValUdsCallbacks[2]
    I16_MAX,                                                //!< i16Def_RetValUdsCallbacks
    {0x5555, 1067, TUINT8, DB_VAR},                         //!< tInf_CurrentLevelAccess
    {U8_MIN, U8_MAX},                                       //!< au8Rng_CurrentLevelAccess[2]
    U8_MAX,                                                 //!< u8Def_CurrentLevelAccess
    {0x5555, 1068, TINT16, DB_VAR},                         //!< tInf_RetValPtcUdsConfigureBootloaderSwitch
    {I16_MIN, I16_MAX},                                     //!< ai16Rng_RetValPtcUdsConfigureBootloaderSwitch[2]
    I16_MAX,                                                //!< i16Def_RetValPtcUdsConfigureBootloaderSwitch
    {0x5555, 1069, TUINT8, DB_VAR},                         //!< tInf_CurrentDiagSession
    {U8_MIN, U8_MAX},                                       //!< au8Rng_CurrentDiagSession[2]
    U8_MAX                                                  //!< u8Def_CurrentDiagSession
};

const TDbSetRam_ReleaseInfo gDb_ctSetRam_ReleaseInfo=
{
    {0x5555, 64768, TUINT8, 31},                            //!< tInf_TTC_ECU_ProdCode
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[14][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[15][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[16][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[17][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[18][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[19][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[20][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[21][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[22][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[23][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[24][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[25][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[26][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[27][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[28][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_ProdCode[29][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_TTC_ECU_ProdCode[30][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1},                                   //!< au8Def_TTC_ECU_ProdCode[31]
    {0x5555, 61836, TUINT8, 31},                            //!< tInf_TTC_ECU_Serial_Number
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[14][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[15][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[16][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[17][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[18][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[19][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[20][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[21][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[22][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[23][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[24][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[25][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[26][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[27][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[28][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_Serial_Number[29][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_TTC_ECU_Serial_Number[30][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1},                                   //!< au8Def_TTC_ECU_Serial_Number[31]
    {0x5555, 61824, TUINT8, 16},                            //!< tInf_TTC_ECU_BootLoaderDateVersion
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_TTC_ECU_BootLoaderDateVersion[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_TTC_ECU_BootLoaderDateVersion[16]
    {0x5555, 61856, TUINT8, 16},                            //!< tInf_Ecu_Mnemonic
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Mnemonic[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_Ecu_Mnemonic[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_Ecu_Mnemonic[16]
    {0x5555, 61841, TUINT8, 16},                            //!< tInf_Ecu_Hardware_PN
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Hardware_PN[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_Ecu_Hardware_PN[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_Ecu_Hardware_PN[16]
    {0x5555, 65025, TUINT8, 16},                            //!< tInf_Ecu_BL_PN
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_BL_PN[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_Ecu_BL_PN[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_Ecu_BL_PN[16]
    {0x5555, 65026, TUINT8, 16},                            //!< tInf_Ecu_Brbl_PN
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_Brbl_PN[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_Ecu_Brbl_PN[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_Ecu_Brbl_PN[16]
    {0x5555, 61845, TUINT8, 16},                            //!< tInf_APDB_ApplicationDateVersion
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_APDB_ApplicationDateVersion[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_APDB_ApplicationDateVersion[15][2]
    },
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_APDB_ApplicationDateVersion[16]
    {0x5555, 61825, TUINT8, 16},                            //!< tInf_Ecu_MSW_PN
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_Ecu_MSW_PN[14][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_Ecu_MSW_PN[15][2]
    },
    {67, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8Def_Ecu_MSW_PN[16]
    {0x5555, 1081, TUINT16, DB_VAR},                        //!< tInf_UdsResponseCodeReadDIDHard
    {U16_MIN, U16_MAX},                                     //!< au16Rng_UdsResponseCodeReadDIDHard[2]
    U16_MAX,                                                //!< u16Def_UdsResponseCodeReadDIDHard
    {0x5555, 1082, TUINT16, DB_VAR},                        //!< tInf_UdsResponseCodeReadDIDBL
    {U16_MIN, U16_MAX},                                     //!< au16Rng_UdsResponseCodeReadDIDBL[2]
    U16_MAX,                                                //!< u16Def_UdsResponseCodeReadDIDBL
    {0x5555, 1083, TUINT16, DB_VAR},                        //!< tInf_UdsResponseCodeReadDIDBRBL
    {U16_MIN, U16_MAX},                                     //!< au16Rng_UdsResponseCodeReadDIDBRBL[2]
    U16_MAX,                                                //!< u16Def_UdsResponseCodeReadDIDBRBL
    {0x5555, 1084, TUINT16, DB_VAR},                        //!< tInf_DataLenHardware
    {U16_MIN, U16_MAX},                                     //!< au16Rng_DataLenHardware[2]
    0,                                                      //!< u16Def_DataLenHardware
    {0x5555, 1085, TUINT16, DB_VAR},                        //!< tInf_DataLenBL
    {U16_MIN, U16_MAX},                                     //!< au16Rng_DataLenBL[2]
    0,                                                      //!< u16Def_DataLenBL
    {0x5555, 1086, TUINT16, DB_VAR},                        //!< tInf_DataLenBRBL
    {U16_MIN, U16_MAX},                                     //!< au16Rng_DataLenBRBL[2]
    0                                                       //!< u16Def_DataLenBRBL
};

const TDbSetRamEcuDiagnostic gDb_ctSetRamEcuDiagnostic=
{
    {0x5555, 64784, TUINT8, 20},                            //!< tInf_EcuTrapInfo
    {
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[0][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[1][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[2][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[3][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[4][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[5][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[6][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[7][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[8][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[9][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[10][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[11][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[12][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[13][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[14][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[15][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[16][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[17][2]
        { U8_MIN, U8_MAX },                                 //!< aau8Rng_EcuTrapInfo[18][2]
        { U8_MIN, U8_MAX }                                  //!< aau8Rng_EcuTrapInfo[19][2]
    },
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0}                                             //!< au8Def_EcuTrapInfo[20]
};

const TDbSetRamGeneralApp1_1 gDb_ctSetRamGeneralApp1_1=
{
    {0xffff, 56, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppTestStart
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppTestStart[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppTestStart
    {0xffff, 59, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppFixInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppFixInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppFixInit
    {0xffff, 60, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppSafetyInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppSafetyInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppSafetyInit
    {0xffff, 61, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppPreStart
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppPreStart[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppPreStart
    {0xffff, 62, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppStartUp
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppStartUp[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppStartUp
    {0xffff, 63, TUINT8, DB_VAR},                           //!< tInf_LifeByteSetAppVersion
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteSetAppVersion[2]
    U8_MIN,                                                 //!< u8Def_LifeByteSetAppVersion
    {0xffff, 64, TUINT8, DB_VAR},                           //!< tInf_LifeByteGetVersionInfo
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteGetVersionInfo[2]
    U8_MIN,                                                 //!< u8Def_LifeByteGetVersionInfo
    {0xffff, 65, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppInit
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppInit[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppInit
    {0xffff, 67, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppRun
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppRun[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppRun
    {0xffff, 68, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppShutDown
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppShutDown[2]
    U8_MIN,                                                 //!< u8Def_LifeByteAppShutDown
    {0xffff, 69, TUINT8, DB_VAR},                           //!< tInf_LifeByteAppTestEnd
    {U8_MIN, U8_MAX},                                       //!< au8Rng_LifeByteAppTestEnd[2]
    U8_MIN                                                  //!< u8Def_LifeByteAppTestEnd
};

const TDbSetRamGeneralApp1_2 gDb_ctSetRamGeneralApp1_2=
{
    {0xffff, 47, TUINT8, DB_VAR},                           //!< tInf_NewVariable
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable[2]
    1,                                                      //!< u8Def_NewVariable
    {0xffff, 48, TUINT8, DB_VAR},                           //!< tInf_NewVariable_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_1[2]
    1,                                                      //!< u8Def_NewVariable_1
    {0xffff, 49, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    1,                                                      //!< u8Def_NewVariable_2
    {0xffff, 54, TUINT8, DB_VAR},                           //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    1,                                                      //!< u8Def_NewVariable_3
    {0xffff, 55, TUINT8, DB_VAR},                           //!< tInf_NewVariable_4
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_4[2]
    1                                                       //!< u8Def_NewVariable_4
};

// LIST-TABEL ------------------------------------------------------------------------------------


const TDbVarTabNvm gDb_catVarTabNvParamGeneral_1[8] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_1.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1.au32Rng_CrcLastIntFlashParamStored[0], 12, 0},
    { &gDb_ctSetNvParamGeneral_1.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1.au32Rng_RevisionLastIntFlashParamStored[0], 16, 1},
    { &gDb_ctSetNvParamGeneral_1.tInf_DST_Arquus_Pn, (TVoid*)&gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Def_DST_Arquus_Pn[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.aau8Rng_DST_Arquus_Pn[0][0], 20, 2},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_1, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_1[0], 36, 18},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_2[0], 37, 19},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_3[0], 38, 20},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_1.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1.aeRng_NewVariable_4[0], 39, 21},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_1.af32NewVariable_5[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.af32Def_NewVariable_5[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.aaf32Rng_NewVariable_5[0][0], 41, 22}
};

const TDbVarTabNvm gDb_catVarTabNvParamGeneral_1_1[5] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_1_1.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1_1.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au32Rng_CrcLastIntFlashParamStored[0], 1012, 0},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1_1.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au32Rng_RevisionLastIntFlashParamStored[0], 1016, 1},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable, (TVoid*)&gDb_tNvParamGeneral_1_1.au8NewVariable[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au8Def_NewVariable[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.aau8Rng_NewVariable[0][0], 1020, 2},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_1_1.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.aeRng_NewVariable_4[0], 1027, 9},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_1_1.u8NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u8Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au8Rng_NewVariable_5[0], 1029, 10}
};

const TDbVarTabRam gDb_catVarTabRamSharedParameters[6] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamSharedParameters.tInf_DatasetValid, (TVoid*)&gDb_tRamSharedParameters.boDatasetValid, (TVoid*)&gDb_ctSetRamSharedParameters.boDef_DatasetValid, (TVoid*)&gDb_ctSetRamSharedParameters.aboRng_DatasetValid[0]},
    { &gDb_ctSetRamSharedParameters.tInf_DatasetVersion, (TVoid*)&gDb_tRamSharedParameters.u32DatasetVersion, (TVoid*)&gDb_ctSetRamSharedParameters.u32Def_DatasetVersion, (TVoid*)&gDb_ctSetRamSharedParameters.au32Rng_DatasetVersion[0]},
    { &gDb_ctSetRamSharedParameters.tInf_DatasetPairSHA256_1, (TVoid*)&gDb_tRamSharedParameters.au8DatasetPairSHA256_1[0], (TVoid*)&gDb_ctSetRamSharedParameters.au8Def_DatasetPairSHA256_1[0], (TVoid*)&gDb_ctSetRamSharedParameters.aau8Rng_DatasetPairSHA256_1[0][0]},
    { &gDb_ctSetRamSharedParameters.tInf_DatasetPairSHA256_2, (TVoid*)&gDb_tRamSharedParameters.au8DatasetPairSHA256_2[0], (TVoid*)&gDb_ctSetRamSharedParameters.au8Def_DatasetPairSHA256_2[0], (TVoid*)&gDb_ctSetRamSharedParameters.aau8Rng_DatasetPairSHA256_2[0][0]},
    { &gDb_ctSetRamSharedParameters.tInf_DatasetLifecycleRequest, (TVoid*)&gDb_tRamSharedParameters.u8DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamSharedParameters.u8Def_DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamSharedParameters.au8Rng_DatasetLifecycleRequest[0]},
    { &gDb_ctSetRamSharedParameters.tInf_DatasetLifecycleAck, (TVoid*)&gDb_tRamSharedParameters.u8DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamSharedParameters.u8Def_DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamSharedParameters.au8Rng_DatasetLifecycleAck[0]}
};

const TDbVarTabRam gDb_catVarTabRamReturnValues[12] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamReturnValues.tInf_RetValReadParameters, (TVoid*)&gDb_tRamReturnValues.i16RetValReadParameters, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValReadParameters, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValReadParameters[0]},
    { &gDb_ctSetRamReturnValues.tInf_IndexParamValueInvalid, (TVoid*)&gDb_tRamReturnValues.u16IndexParamValueInvalid, (TVoid*)&gDb_ctSetRamReturnValues.u16Def_IndexParamValueInvalid, (TVoid*)&gDb_ctSetRamReturnValues.au16Rng_IndexParamValueInvalid[0]},
    { &gDb_ctSetRamReturnValues.tInf_IntFlashParamCopied, (TVoid*)&gDb_tRamReturnValues.boIntFlashParamCopied, (TVoid*)&gDb_ctSetRamReturnValues.boDef_IntFlashParamCopied, (TVoid*)&gDb_ctSetRamReturnValues.aboRng_IntFlashParamCopied[0]},
    { &gDb_ctSetRamReturnValues.tInf_IoDdiBrblExists, (TVoid*)&gDb_tRamReturnValues.boIoDdiBrblExists, (TVoid*)&gDb_ctSetRamReturnValues.boDef_IoDdiBrblExists, (TVoid*)&gDb_ctSetRamReturnValues.aboRng_IoDdiBrblExists[0]},
    { &gDb_ctSetRamReturnValues.tInf_RetValSwitchToBootloader, (TVoid*)&gDb_tRamReturnValues.i16RetValSwitchToBootloader, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValSwitchToBootloader, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValSwitchToBootloader[0]},
    { &gDb_ctSetRamReturnValues.tInf_UdsBrblReady, (TVoid*)&gDb_tRamReturnValues.boUdsBrblReady, (TVoid*)&gDb_ctSetRamReturnValues.boDef_UdsBrblReady, (TVoid*)&gDb_ctSetRamReturnValues.aboRng_UdsBrblReady[0]},
    { &gDb_ctSetRamReturnValues.tInf_RetValBrblValidate, (TVoid*)&gDb_tRamReturnValues.i16RetValBrblValidate, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValBrblValidate, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValBrblValidate[0]},
    { &gDb_ctSetRamReturnValues.tInf_RetValBrblKeyRead, (TVoid*)&gDb_tRamReturnValues.i16RetValBrblKeyRead, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValBrblKeyRead, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValBrblKeyRead[0]},
    { &gDb_ctSetRamReturnValues.tInf_RetValUdsCallbacks, (TVoid*)&gDb_tRamReturnValues.i16RetValUdsCallbacks, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValUdsCallbacks, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValUdsCallbacks[0]},
    { &gDb_ctSetRamReturnValues.tInf_CurrentLevelAccess, (TVoid*)&gDb_tRamReturnValues.u8CurrentLevelAccess, (TVoid*)&gDb_ctSetRamReturnValues.u8Def_CurrentLevelAccess, (TVoid*)&gDb_ctSetRamReturnValues.au8Rng_CurrentLevelAccess[0]},
    { &gDb_ctSetRamReturnValues.tInf_RetValPtcUdsConfigureBootloaderSwitch, (TVoid*)&gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch, (TVoid*)&gDb_ctSetRamReturnValues.i16Def_RetValPtcUdsConfigureBootloaderSwitch, (TVoid*)&gDb_ctSetRamReturnValues.ai16Rng_RetValPtcUdsConfigureBootloaderSwitch[0]},
    { &gDb_ctSetRamReturnValues.tInf_CurrentDiagSession, (TVoid*)&gDb_tRamReturnValues.u8CurrentDiagSession, (TVoid*)&gDb_ctSetRamReturnValues.u8Def_CurrentDiagSession, (TVoid*)&gDb_ctSetRamReturnValues.au8Rng_CurrentDiagSession[0]}
};

const TDbVarTabRam gDb_catVarTabRam_ReleaseInfo[15] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRam_ReleaseInfo.tInf_TTC_ECU_ProdCode, (TVoid*)&gDb_tRam_ReleaseInfo.au8TTC_ECU_ProdCode[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_TTC_ECU_ProdCode[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_TTC_ECU_ProdCode[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_TTC_ECU_Serial_Number, (TVoid*)&gDb_tRam_ReleaseInfo.au8TTC_ECU_Serial_Number[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_TTC_ECU_Serial_Number[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_TTC_ECU_Serial_Number[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_TTC_ECU_BootLoaderDateVersion, (TVoid*)&gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_TTC_ECU_BootLoaderDateVersion[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_TTC_ECU_BootLoaderDateVersion[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_Ecu_Mnemonic, (TVoid*)&gDb_tRam_ReleaseInfo.au8Ecu_Mnemonic[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_Ecu_Mnemonic[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_Ecu_Mnemonic[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_Ecu_Hardware_PN, (TVoid*)&gDb_tRam_ReleaseInfo.au8Ecu_Hardware_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_Ecu_Hardware_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_Ecu_Hardware_PN[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_Ecu_BL_PN, (TVoid*)&gDb_tRam_ReleaseInfo.au8Ecu_BL_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_Ecu_BL_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_Ecu_BL_PN[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_Ecu_Brbl_PN, (TVoid*)&gDb_tRam_ReleaseInfo.au8Ecu_Brbl_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_Ecu_Brbl_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_Ecu_Brbl_PN[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_APDB_ApplicationDateVersion, (TVoid*)&gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_APDB_ApplicationDateVersion[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_APDB_ApplicationDateVersion[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_Ecu_MSW_PN, (TVoid*)&gDb_tRam_ReleaseInfo.au8Ecu_MSW_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.au8Def_Ecu_MSW_PN[0], (TVoid*)&gDb_ctSetRam_ReleaseInfo.aau8Rng_Ecu_MSW_PN[0][0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_UdsResponseCodeReadDIDHard, (TVoid*)&gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDHard, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_UdsResponseCodeReadDIDHard, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_UdsResponseCodeReadDIDHard[0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_UdsResponseCodeReadDIDBL, (TVoid*)&gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_UdsResponseCodeReadDIDBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_UdsResponseCodeReadDIDBL[0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_UdsResponseCodeReadDIDBRBL, (TVoid*)&gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDBRBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_UdsResponseCodeReadDIDBRBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_UdsResponseCodeReadDIDBRBL[0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_DataLenHardware, (TVoid*)&gDb_tRam_ReleaseInfo.u16DataLenHardware, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_DataLenHardware, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_DataLenHardware[0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_DataLenBL, (TVoid*)&gDb_tRam_ReleaseInfo.u16DataLenBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_DataLenBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_DataLenBL[0]},
    { &gDb_ctSetRam_ReleaseInfo.tInf_DataLenBRBL, (TVoid*)&gDb_tRam_ReleaseInfo.u16DataLenBRBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.u16Def_DataLenBRBL, (TVoid*)&gDb_ctSetRam_ReleaseInfo.au16Rng_DataLenBRBL[0]}
};

const TDbVarTabRam gDb_catVarTabRamEcuDiagnostic[1] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamEcuDiagnostic.tInf_EcuTrapInfo, (TVoid*)&gDb_tRamEcuDiagnostic.au8EcuTrapInfo[0], (TVoid*)&gDb_ctSetRamEcuDiagnostic.au8Def_EcuTrapInfo[0], (TVoid*)&gDb_ctSetRamEcuDiagnostic.aau8Rng_EcuTrapInfo[0][0]}
};

const TDbVarTabRam gDb_catVarTabRamGeneralApp1_1[11] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppTestStart, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppTestStart, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppTestStart, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppTestStart[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppFixInit, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppFixInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppFixInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppFixInit[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppSafetyInit, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppSafetyInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppSafetyInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppSafetyInit[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppPreStart, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppPreStart, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppPreStart, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppPreStart[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppStartUp, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppStartUp, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppStartUp, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppStartUp[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteSetAppVersion, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteSetAppVersion, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteSetAppVersion, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteSetAppVersion[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteGetVersionInfo, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteGetVersionInfo, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteGetVersionInfo, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteGetVersionInfo[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppInit, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppInit, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppInit[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppRun, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppRun, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppRun, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppRun[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppShutDown, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppShutDown, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppShutDown, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppShutDown[0]},
    { &gDb_ctSetRamGeneralApp1_1.tInf_LifeByteAppTestEnd, (TVoid*)&gDb_tRamGeneralApp1_1.u8LifeByteAppTestEnd, (TVoid*)&gDb_ctSetRamGeneralApp1_1.u8Def_LifeByteAppTestEnd, (TVoid*)&gDb_ctSetRamGeneralApp1_1.au8Rng_LifeByteAppTestEnd[0]}
};

const TDbVarTabRam gDb_catVarTabRamGeneralApp1_2[5] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamGeneralApp1_2.tInf_NewVariable, (TVoid*)&gDb_tRamGeneralApp1_2.u8NewVariable, (TVoid*)&gDb_ctSetRamGeneralApp1_2.u8Def_NewVariable, (TVoid*)&gDb_ctSetRamGeneralApp1_2.au8Rng_NewVariable[0]},
    { &gDb_ctSetRamGeneralApp1_2.tInf_NewVariable_1, (TVoid*)&gDb_tRamGeneralApp1_2.u8NewVariable_1, (TVoid*)&gDb_ctSetRamGeneralApp1_2.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetRamGeneralApp1_2.au8Rng_NewVariable_1[0]},
    { &gDb_ctSetRamGeneralApp1_2.tInf_NewVariable_2, (TVoid*)&gDb_tRamGeneralApp1_2.u8NewVariable_2, (TVoid*)&gDb_ctSetRamGeneralApp1_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetRamGeneralApp1_2.au8Rng_NewVariable_2[0]},
    { &gDb_ctSetRamGeneralApp1_2.tInf_NewVariable_3, (TVoid*)&gDb_tRamGeneralApp1_2.u8NewVariable_3, (TVoid*)&gDb_ctSetRamGeneralApp1_2.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetRamGeneralApp1_2.au8Rng_NewVariable_3[0]},
    { &gDb_ctSetRamGeneralApp1_2.tInf_NewVariable_4, (TVoid*)&gDb_tRamGeneralApp1_2.u8NewVariable_4, (TVoid*)&gDb_ctSetRamGeneralApp1_2.u8Def_NewVariable_4, (TVoid*)&gDb_ctSetRamGeneralApp1_2.au8Rng_NewVariable_4[0]}
};

// Database Entry --------------------------------------------------------------------------------

const TDbRoot gDb_ctRoot = 
{
    2,                                                      //u8VersMajor - [NUM] Database Versionnumber Major
    1,                                                      //u8VerMinor - [NUM] Database Versionnumber Minor
    3427665339U,                                            //u32DbmCheckNo - [NUM] Database Check-Number
    8,                                                      //u8ListMax - [NUM] Count of Lists
    &gDb_catList[0]                                         //pctListTab - [STC] Pointer to the first list entry
};

// Database List's -------------------------------------------------------------------------------

const TDbList gDb_catList[8] = 
{
    {
    //!< ** General List Setting
        "NvParamGeneral_1",                                 //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        0,                                                  //!< u8ListIdx - List Index
        8,                                                  //!< u16VarMax - [NUM] Max Variable
        30,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        61,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        224U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_1.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_1[0],                  //!< cptNvmVarTab - [STC] Pointer of NVMEM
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
        0,                                                  //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                15926,                                      //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1056,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1057,                                       //!< u32ErrNum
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
        "NvParamGeneral_1_1",                               //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        1,                                                  //!< u8ListIdx - List Index
        5,                                                  //!< u16VarMax - [NUM] Max Variable
        11,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        18,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        117U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_1_1.tListRoot,                 //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_1_1[0],                //!< cptNvmVarTab - [STC] Pointer of NVMEM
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
        1000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                15927,                                      //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1058,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT3_AMB,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1059,                                       //!< u32ErrNum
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
        "RamSharedParameters",                              //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        2,                                                  //!< u8ListIdx - List Index
        6,                                                  //!< u16VarMax - [NUM] Max Variable
        36,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        39,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        146U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamSharedParameters.tListRoot,                //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamSharedParameters[0],               //!< cptRamVarTab - [STC] Pointer of RAM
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
        "RamReturnValues",                                  //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        3,                                                  //!< u8ListIdx - List Index
        12,                                                 //!< u16VarMax - [NUM] Max Variable
        12,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        19,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        187U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamReturnValues.tListRoot,                    //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamReturnValues[0],                   //!< cptRamVarTab - [STC] Pointer of RAM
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
        "Ram_ReleaseInfo",                                  //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        4,                                                  //!< u8ListIdx - List Index
        15,                                                 //!< u16VarMax - [NUM] Max Variable
        180,                                                //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        186,                                                //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        480U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRam_ReleaseInfo.tListRoot,                    //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRam_ReleaseInfo[0],                   //!< cptRamVarTab - [STC] Pointer of RAM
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
        "RamEcuDiagnostic",                                 //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        5,                                                  //!< u8ListIdx - List Index
        1,                                                  //!< u16VarMax - [NUM] Max Variable
        20,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        20,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        29U,                                                //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamEcuDiagnostic.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamEcuDiagnostic[0],                  //!< cptRamVarTab - [STC] Pointer of RAM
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
        "RamGeneralApp1_1",                                 //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        6,                                                  //!< u8ListIdx - List Index
        11,                                                 //!< u16VarMax - [NUM] Max Variable
        11,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        11,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        200U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamGeneralApp1_1.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamGeneralApp1_1[0],                  //!< cptRamVarTab - [STC] Pointer of RAM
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
        "RamGeneralApp1_2",                                 //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        7,                                                  //!< u8ListIdx - List Index
        5,                                                  //!< u16VarMax - [NUM] Max Variable
        5,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        5,                                                  //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        86U,                                                //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
        &gDb_tRamGeneralApp1_2.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        &gDb_catVarTabRamGeneralApp1_2[0],                  //!< cptRamVarTab - [STC] Pointer of RAM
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

