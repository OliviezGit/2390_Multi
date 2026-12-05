//**************************************************************************************************
//! @crc        2857413400
//! @file       App_Db_Acc.c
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
#include <App_AppAcc.h>
#include <App_Db_Acc.h>

// RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_2 gDbSync_tNvParamGeneral_2 =
{
    {DB_LIST_DFLT,{{{0, 0, 0, 0, 0, 0}, {0, 0}}, {0, FALSE, 0, 0, FALSE, FALSE, FALSE}, {0, 0, 0, 0, 0, 0}},{0, NULL, {NULL, 0}, DB_STAMP}}, // tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    21,                                                     //!< u8NewVariable_2
    21,                                                     //!< u8NewVariable_3
    21,                                                     //!< u8NewVariable_4
    21,                                                     //!< u8NewVariable_5
    21                                                      //!< u8NewVariable_6
};

static TDbNvParamGeneral_2 m_tNvParamGeneral_2_Cache;

TDbNvParamGeneral_2_2 gDbSync_tNvParamGeneral_2_2 =
{
    {DB_LIST_DFLT,{{{0, 0, 0, 0, 0, 0}, {0, 0}}, {0, FALSE, 0, 0, FALSE, FALSE, FALSE}, {0, 0, 0, 0, 0, 0}},{1, NULL, {NULL, 0}, DB_STAMP}}, // tListRoot
    22,                                                     //!< u8NewVariable
    22,                                                     //!< u8NewVariable_1
    22,                                                     //!< u8NewVariable_2
    22,                                                     //!< u8NewVariable_3
    GE_EEnum01_3,                                           //!< eNewVariable_4
    BI2_ON,                                                 //!< bi2NewVariable_5
    22,                                                     //!< u8NewVariable_6
    GE_EEnum02_1                                            //!< eNewVariable_7
};

static TDbNvParamGeneral_2_2 m_tNvParamGeneral_2_2_Cache;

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
            APP_APP02,                                       // u32Master - [ro][ENU] Application identifier of the database owner
            ACC_APP_ALL,                                     // u32Acl - [ro][FLA] Bit mask of apps that is granted access to the source database list
        },
        (TDbNvParamGeneral_2 *const)&gDbSync_tNvParamGeneral_2,// cpvItem - [STC] Pointer to own database list
        (TDbNvParamGeneral_2 *const)&m_tNvParamGeneral_2_Cache,// cpvCache - [STC] Pointer to database list cache
        sizeof (TDbNvParamGeneral_2),                        // u32ItemSize - [NUM] Size of the database list in bytes
        DB_SYNC_MANUAL                                       // eSyncMode - [ENU] Mode of synchronization
    },
    {
        {
            1,                                               // u8ListId - [ro][ENU] Index in the source database lists list
            APP_APP02,                                       // u32Master - [ro][ENU] Application identifier of the database owner
            ACC_APP_ALL,                                     // u32Acl - [ro][FLA] Bit mask of apps that is granted access to the source database list
        },
        (TDbNvParamGeneral_2_2 *const)&gDbSync_tNvParamGeneral_2_2,// cpvItem - [STC] Pointer to own database list
        (TDbNvParamGeneral_2_2 *const)&m_tNvParamGeneral_2_2_Cache,// cpvCache - [STC] Pointer to database list cache
        sizeof (TDbNvParamGeneral_2_2),                      // u32ItemSize - [NUM] Size of the database list in bytes
        DB_SYNC_MANUAL                                       // eSyncMode - [ENU] Mode of synchronization
    },
};
