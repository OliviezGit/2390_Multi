/**
 * @file     DatasetCalibration.c
 * @brief    PDT calibration mapping for App02.
 */

/* INCLUDES ======================================================================================== */
#include <App_Db.h>
#include <App_DefEnu.h>
#include "Dataset.h"

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static const TUint8 m_cau8Schema[] = { 0x64U, 0x34U, 0x59U, 0x0EU, 0xB3U, 0x28U, 0x20U, 0x87U, 0x4DU, 0x0EU, 0xF2U, 0xBBU, 0x9DU, 0x4EU, 0x51U, 0x8BU, 0x9CU, 0x42U, 0x42U, 0xC3U, 0x81U, 0xAFU, 0x4CU, 0x40U, 0x78U, 0xFBU, 0x7AU, 0xA5U, 0x15U, 0x18U, 0xE2U, 0xFEU };

// Verify native field width and use typed assignments for C enums.
//lint -esym(751, TDatasetSlotSize0)
//lint -e{506,866}
typedef char TDatasetSlotSize0[(sizeof(gDb_tNvParamGeneral_2.u8NewVariable_2) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize1)
//lint -e{506,866}
typedef char TDatasetSlotSize1[(sizeof(gDb_tNvParamGeneral_2.u8NewVariable_3) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize2)
//lint -e{506,866}
typedef char TDatasetSlotSize2[(sizeof(gDb_tNvParamGeneral_2.u8NewVariable_4) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize3)
//lint -e{506,866}
typedef char TDatasetSlotSize3[(sizeof(gDb_tNvParamGeneral_2.u8NewVariable_5) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize4)
//lint -e{506,866}
typedef char TDatasetSlotSize4[(sizeof(gDb_tNvParamGeneral_2.u8NewVariable_6) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize5)
//lint -e{506,866}
typedef char TDatasetSlotSize5[(sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize6)
//lint -e{506,866}
typedef char TDatasetSlotSize6[(sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_1) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize7)
//lint -e{506,866}
typedef char TDatasetSlotSize7[(sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_2) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize8)
//lint -e{506,866}
typedef char TDatasetSlotSize8[(sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_3) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize9)
//lint -e{506,866}
typedef char TDatasetSlotSize9[(sizeof(gDb_tNvParamGeneral_2_2.eNewVariable_4) == 2U) ? 1 : -1];
static const TUint32 m_cau32Enum9[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL };
static TVoid vDatasetWriteEnum9(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum01 *)pvDestination = (EEEnum01)s32Value;
}
//lint -esym(751, TDatasetSlotSize10)
//lint -e{506,866}
typedef char TDatasetSlotSize10[(sizeof(gDb_tNvParamGeneral_2_2.bi2NewVariable_5) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize11)
//lint -e{506,866}
typedef char TDatasetSlotSize11[(sizeof(gDb_tNvParamGeneral_2_2.u8NewVariable_6) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize12)
//lint -e{506,866}
typedef char TDatasetSlotSize12[(sizeof(gDb_tNvParamGeneral_2_2.eNewVariable_7) == 2U) ? 1 : -1];
static const TUint32 m_cau32Enum12[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL, 0x00000004UL, 0x00000005UL, 0x00000006UL };
static TVoid vDatasetWriteEnum12(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum02 *)pvDestination = (EEEnum02)s32Value;
}

// Each slot stores type, bounds, optional enum domain and typed writer.
static const TDatasetValueCfg m_catValues[] =
{
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TINT16, 0x00000000UL, 0x00000003UL, m_cau32Enum9, 4U, vDatasetWriteEnum9},
    {TBIT2, 0x00000000UL, 0x00000003UL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TINT16, 0x00000000UL, 0x00000006UL, m_cau32Enum12, 7U, vDatasetWriteEnum12}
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
    m_capvParameters,
    NULL,
    0U
};
