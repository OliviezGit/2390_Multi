/**
 * @file     DatasetCalibration.c
 * @brief    PDT calibration mapping for App02.
 */

/* INCLUDES ======================================================================================== */
#include <App_Db.h>
#include <App_DefEnu.h>
#include "Dataset.h"

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static const TUint8 m_cau8Schema[] = { 0x4BU, 0x1EU, 0x88U, 0x5AU, 0x05U, 0x68U, 0xD7U, 0x49U, 0x41U, 0xF9U, 0x16U, 0xE0U, 0xA4U, 0xA0U, 0xECU, 0x36U, 0x60U, 0x9EU, 0x16U, 0xCAU, 0x18U, 0xE1U, 0x58U, 0x54U, 0x46U, 0xDDU, 0x9DU, 0x14U, 0x2AU, 0x6DU, 0x98U, 0x35U };

// Typed assignments for C enums; actual field widths are validated by the reader.
static const TUint32 m_cau32Enum9[] = { 0xFFFFFFFEUL, 0xFFFFFFFFUL, 0x00000000UL, 0x00000003UL };
static TVoid vDatasetWriteEnum9(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum01 *)pvDestination = (EEEnum01)s32Value;
}
static const TUint32 m_cau32Enum12[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL, 0x00000004UL, 0x00000005UL, 0x00000006UL };
static TVoid vDatasetWriteEnum12(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum02 *)pvDestination = (EEEnum02)s32Value;
}

// Each slot stores type, bounds, enum domain, actual C width and typed writer.
static const TDatasetValueCfg m_catValues[] =
{
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2.u8NewVariable_2), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2.u8NewVariable_3), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2.u8NewVariable_4), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2.u8NewVariable_5), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2.u8NewVariable_6), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_1), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_2), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_3), NULL},
    {TINT16, 0xFFFFFFFEUL, 0x00000003UL, m_cau32Enum9, 4U, sizeof(gDb_tNvParamGeneral_2_2.eNewVariable_4), vDatasetWriteEnum9},
    {TBIT2, 0x00000000UL, 0x00000003UL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.bi2NewVariable_5), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_6), NULL},
    {TINT16, 0x00000000UL, 0x00000006UL, m_cau32Enum12, 7U, sizeof(gDb_tNvParamGeneral_2_2.eNewVariable_7), vDatasetWriteEnum12}
};

static TVoid * const m_capvParameters[] =
{
    &gDb_tNvParamGeneral_2.u8NewVariable_2,
    &gDb_tNvParamGeneral_2.u8NewVariable_3,
    &gDb_tNvParamGeneral_2.u8NewVariable_4,
    &gDb_tNvParamGeneral_2.u8NewVariable_5,
    &gDb_tNvParamGeneral_2.u8NewVariable_6,
    &gDb_tNvParamGeneral_2_2.u8NewVariable,
    &gDb_tNvParamGeneral_2_2.u8NewVariable_1,
    &gDb_tNvParamGeneral_2_2.u8NewVariable_2,
    &gDb_tNvParamGeneral_2_2.u8NewVariable_3,
    &gDb_tNvParamGeneral_2_2.eNewVariable_4,
    &gDb_tNvParamGeneral_2_2.bi2NewVariable_5,
    &gDb_tNvParamGeneral_2_2.u8NewVariable_6,
    &gDb_tNvParamGeneral_2_2.eNewVariable_7
};

// Each entry owns a consecutive range of the block's values.
static const TDatasetListCfg m_catLists[] =
{
    {
        &gDb_tNvParamGeneral_2.tListRoot,
        &gDb_tNvParamGeneral_2.u32CrcLastIntFlashParamStored,
        &gDb_tNvParamGeneral_2.u32RevisionLastIntFlashParamStored,
        5U
    },
    {
        &gDb_tNvParamGeneral_2_2.tListRoot,
        &gDb_tNvParamGeneral_2_2.u32CrcLastIntFlashParamStored,
        &gDb_tNvParamGeneral_2_2.u32RevisionLastIntFlashParamStored,
        8U
    }
};

/* GLOBAL VARIABLE DECLARATIONS ==================================================================== */
const TDatasetCfg g_ctDatasetCfg =
{
    { GU32_PARAM_DATASET_ID, 1U, 13U, m_cau8Schema, m_catValues },
    0x808FC000UL,
    m_catLists,
    (TUint16)(sizeof(m_catLists) / sizeof(m_catLists[0])),
    m_capvParameters
};
