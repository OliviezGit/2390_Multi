//**************************************************************************************************
//! @crc        3786880879
//! @file       App_Db.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:31:50   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreDb.h>
#include <App_Db.h>
#include <App_AppAcc.h>

//RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_1 gDb_tNvParamGeneral_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{0,(TVoid*)&gDb_catList[0],{NULL,0},DB_STAMP}}, //!< tListRoot
    11,                                                     //!< u8NewVariable
    11,                                                     //!< u8NewVariable_1
    11,                                                     //!< u8NewVariable_2
    11,                                                     //!< u8NewVariable_3
    GE_EEnum01_0,                                           //!< eNewVariable_4
    {11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F, 11.0F} //!< af32NewVariable_5
};

TDbNvParamGeneral_1_1 gDb_tNvParamGeneral_1_1 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{1,(TVoid*)&gDb_catList[1],{NULL,0},DB_STAMP}}, //!< tListRoot
    {12, 12, 12, 12, 12, 12, 12},                           //!< au8NewVariable
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    {1, 1, 1, 1, 1, 1, 1, 1, 
    1, 1, 1, 1, 1, 1, 1, 1},                                //!< au8DST_Arquus_Pn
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

TDbRamDatasetStatusApp02 gDb_tRamDatasetStatusApp02 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{3,(TVoid*)&gDb_catList[3],{NULL,0},DB_STAMP}}, //!< tListRoot
    FALSE,                                                  //!< boDatasetValid
    0L,                                                     //!< i32DatasetVersion
    0,                                                      //!< u8DatasetPairSHA256_1
    0,                                                      //!< u8DatasetPairSHA256_2
    0,                                                      //!< u8DatasetStatus
    0,                                                      //!< u8DatasetSyncState
    0,                                                      //!< u8DatasetLifecycleRequest
    0                                                       //!< u8DatasetLifecycleAck
};

//List Set-Struct---------------------------------------------------------------------------------

const TDbSetNvParamGeneral_1 gDb_ctSetNvParamGeneral_1=
{
    {0xffff, 0, TUINT8, DB_VAR},                            //!< tInf_NewVariable
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable[2]
    11,                                                     //!< u8Def_NewVariable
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
    {0xffff, 7, TUINT32, DB_VAR},                           //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0xffff, 8, TUINT32, DB_VAR},                           //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0xffff, 9, TUINT8, 16},                                //!< tInf_DST_Arquus_Pn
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

const TDbSetRamDatasetStatusApp02 gDb_ctSetRamDatasetStatusApp02=
{
    {0xffff, 33, TBOOLEAN, DB_VAR},                         //!< tInf_DatasetValid
    {FALSE, TRUE},                                          //!< aboRng_DatasetValid[2]
    FALSE,                                                  //!< boDef_DatasetValid
    {0xffff, 34, TINT32, DB_VAR},                           //!< tInf_DatasetVersion
    {I32_MIN, I32_MAX},                                     //!< ai32Rng_DatasetVersion[2]
    0L,                                                     //!< i32Def_DatasetVersion
    {0xffff, 35, TUINT8, DB_VAR},                           //!< tInf_DatasetPairSHA256_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetPairSHA256_1[2]
    0,                                                      //!< u8Def_DatasetPairSHA256_1
    {0xffff, 36, TUINT8, DB_VAR},                           //!< tInf_DatasetPairSHA256_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_DatasetPairSHA256_2[2]
    0,                                                      //!< u8Def_DatasetPairSHA256_2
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

// LIST-TABEL ------------------------------------------------------------------------------------


const TDbVarTabNvm gDb_catVarTabNvParamGeneral_1[6] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable[0], 12, 0},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_1, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_1[0], 13, 1},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_2[0], 14, 2},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_1.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_1.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_1.au8Rng_NewVariable_3[0], 15, 3},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_1.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1.aeRng_NewVariable_4[0], 16, 4},
    { &gDb_ctSetNvParamGeneral_1.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_1.af32NewVariable_5[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.af32Def_NewVariable_5[0], (TVoid*)&gDb_ctSetNvParamGeneral_1.aaf32Rng_NewVariable_5[0][0], 18, 5}
};

const TDbVarTabNvm gDb_catVarTabNvParamGeneral_1_1[6] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable, (TVoid*)&gDb_tNvParamGeneral_1_1.au8NewVariable[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au8Def_NewVariable[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.aau8Rng_NewVariable[0][0], 1012, 0},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1_1.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au32Rng_CrcLastIntFlashParamStored[0], 1019, 7},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_1_1.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au32Rng_RevisionLastIntFlashParamStored[0], 1023, 8},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_DST_Arquus_Pn, (TVoid*)&gDb_tNvParamGeneral_1_1.au8DST_Arquus_Pn[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au8Def_DST_Arquus_Pn[0], (TVoid*)&gDb_ctSetNvParamGeneral_1_1.aau8Rng_DST_Arquus_Pn[0][0], 1027, 9},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_1_1.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.aeRng_NewVariable_4[0], 1043, 25},
    { &gDb_ctSetNvParamGeneral_1_1.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_1_1.u8NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.u8Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_1_1.au8Rng_NewVariable_5[0], 1045, 26}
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

const TDbVarTabRam gDb_catVarTabRamDatasetStatusApp02[8] =
{    //!< *cptInf *vpVal *cvpDataDef 
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetValid, (TVoid*)&gDb_tRamDatasetStatusApp02.boDatasetValid, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.boDef_DatasetValid, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.aboRng_DatasetValid[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetVersion, (TVoid*)&gDb_tRamDatasetStatusApp02.i32DatasetVersion, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.i32Def_DatasetVersion, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.ai32Rng_DatasetVersion[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetPairSHA256_1, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetPairSHA256_1, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetPairSHA256_1, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetPairSHA256_1[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetPairSHA256_2, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetPairSHA256_2, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetPairSHA256_2, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetPairSHA256_2[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetStatus, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetStatus, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetStatus, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetStatus[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetSyncState, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetSyncState, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetSyncState, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetSyncState[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetLifecycleRequest, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetLifecycleRequest, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetLifecycleRequest[0]},
    { &gDb_ctSetRamDatasetStatusApp02.tInf_DatasetLifecycleAck, (TVoid*)&gDb_tRamDatasetStatusApp02.u8DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.u8Def_DatasetLifecycleAck, (TVoid*)&gDb_ctSetRamDatasetStatusApp02.au8Rng_DatasetLifecycleAck[0]}
};

// Database Entry --------------------------------------------------------------------------------

const TDbRoot gDb_ctRoot = 
{
    2,                                                      //u8VersMajor - [NUM] Database Versionnumber Major
    1,                                                      //u8VerMinor - [NUM] Database Versionnumber Minor
    3434285110U,                                            //u32DbmCheckNo - [NUM] Database Check-Number
    4,                                                      //u8ListMax - [NUM] Count of Lists
    &gDb_catList[0]                                         //pctListTab - [STC] Pointer to the first list entry
};

// Database List's -------------------------------------------------------------------------------

const TDbList gDb_catList[4] = 
{
    {
    //!< ** General List Setting
        "NvParamGeneral_1",                                 //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        0,                                                  //!< u8ListIdx - List Index
        6,                                                  //!< u16VarMax - [NUM] Max Variable
        13,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        38,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        173U,                                               //!< u32Password - [NUM] DbList unique key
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
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        0,                                                  //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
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
                0xAAAA,                                     //!< u16ErrAccLevel
                1056,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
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
        6,                                                  //!< u16VarMax - [NUM] Max Variable
        27,                                                 //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        34,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        174U,                                               //!< u32Password - [NUM] DbList unique key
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
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        1000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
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
                0xAAAA,                                     //!< u16ErrAccLevel
                1058,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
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
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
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
        "RamDatasetStatusApp02",                            //!< achName[16]
        DB_RAM_ECU,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_RAM,                                             //!< u8ListType  - [DEF] RAM/NVMEM
        3,                                                  //!< u8ListIdx - List Index
        8,                                                  //!< u16VarMax - [NUM] Max Variable
        8,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        11,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        143U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_NA,                                         //!< u32AccessControl - [FLA] access control mask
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
    }
};

