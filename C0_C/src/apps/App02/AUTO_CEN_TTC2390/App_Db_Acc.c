//**************************************************************************************************
//! @crc        2501401907
//! @file       App_Db_Acc.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-07 13:41:12   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreDb.h>
#include <App_AppAcc.h>
#include <App_Db_Acc.h>

// RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_1 gDbSync_tNvParamGeneral_1 =
{
    {DB_LIST_DFLT,{{{0, 0, 0, 0, 0, 0}, {0, 0}}, {0, FALSE, 0, 0, FALSE, FALSE, FALSE}, {0, 0, 0, 0, 0, 0}},{0, NULL, {NULL, 0}, DB_STAMP}}, // tListRoot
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

static TDbNvParamGeneral_1 m_tNvParamGeneral_1_Cache;

TDbRamSharedParameters gDbSync_tRamSharedParameters =
{
    {DB_LIST_DFLT,{{{0, 0, 0, 0, 0, 0}, {0, 0}}, {0, FALSE, 0, 0, FALSE, FALSE, FALSE}, {0, 0, 0, 0, 0, 0}},{1, NULL, {NULL, 0}, DB_STAMP}}, // tListRoot
    FALSE,                                                  //!< boDatasetValid
    0U,                                                     //!< u32DatasetVersion
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_1
    {0, 0, 0, 0, 0, 0, 0, 0, 
    0, 0, 0, 0, 0, 0, 0, 0},                                //!< au8DatasetPairSHA256_2
    0,                                                      //!< u8DatasetLifecycleRequest
    0                                                       //!< u8DatasetLifecycleAck
};

static TDbRamSharedParameters m_tRamSharedParameters_Cache;

// Database Synchronization ----------------------------------------------------------------------

const TDbSyncRoot gDb_ctSyncRoot =
{
    2,                                                      // u8ListMax - [NUM] Count of synchronization lists
    gDb_catSyncList                                         // pctStart - [STC] Pointer to the first list entry
};

const TDbSyncItem gDb_catSyncList[2] =
{
    {
        {
            0,                                               // u8ListId - [ro][ENU] Index in the source database lists list
            APP_APP01,                                       // u32Master - [ro][ENU] Application identifier of the database owner
            ACC_APP_ALL,                                     // u32Acl - [ro][FLA] Bit mask of apps that is granted access to the source database list
        },
        (TDbNvParamGeneral_1 *const)&gDbSync_tNvParamGeneral_1,// cpvItem - [STC] Pointer to own database list
        (TDbNvParamGeneral_1 *const)&m_tNvParamGeneral_1_Cache,// cpvCache - [STC] Pointer to database list cache
        sizeof (TDbNvParamGeneral_1),                        // u32ItemSize - [NUM] Size of the database list in bytes
        DB_SYNC_MANUAL                                       // eSyncMode - [ENU] Mode of synchronization
    },
    {
        {
            2,                                               // u8ListId - [ro][ENU] Index in the source database lists list
            APP_APP01,                                       // u32Master - [ro][ENU] Application identifier of the database owner
            ACC_APP_ALL,                                     // u32Acl - [ro][FLA] Bit mask of apps that is granted access to the source database list
        },
        (TDbRamSharedParameters *const)&gDbSync_tRamSharedParameters,// cpvItem - [STC] Pointer to own database list
        (TDbRamSharedParameters *const)&m_tRamSharedParameters_Cache,// cpvCache - [STC] Pointer to database list cache
        sizeof (TDbRamSharedParameters),                     // u32ItemSize - [NUM] Size of the database list in bytes
        DB_SYNC_MANUAL                                       // eSyncMode - [ENU] Mode of synchronization
    },
};
