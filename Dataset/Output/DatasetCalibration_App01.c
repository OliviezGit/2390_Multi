/**
 * @file     DatasetCalibration.c
 * @brief    PDT calibration mapping for App01.
 */

/* INCLUDES ======================================================================================== */
#include <App_Db.h>
#include <App_DefEnu.h>
#include "Dataset.h"

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static const TUint8 m_cau8Schema[] = { 0x66U, 0xD0U, 0xEEU, 0x49U, 0x00U, 0x09U, 0xC8U, 0xF4U, 0x60U, 0xBBU, 0x39U, 0xADU, 0x01U, 0x20U, 0xFBU, 0x52U, 0xE5U, 0x95U, 0xD9U, 0xF9U, 0x67U, 0xD1U, 0x13U, 0xEDU, 0x63U, 0x5BU, 0x66U, 0xE5U, 0x2FU, 0x94U, 0xD1U, 0x3AU };

// Typed assignments for C enums; actual field widths are validated by the reader.
static const TUint32 m_cau32Enum19[] = { 0xFFFFFFFEUL, 0xFFFFFFFFUL, 0x00000000UL, 0x00000003UL };
static TVoid vDatasetWriteEnum19(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum01 *)pvDestination = (EEEnum01)s32Value;
}
static const TUint32 m_cau32Enum35[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL, 0x00000004UL, 0x00000005UL, 0x00000006UL };
static TVoid vDatasetWriteEnum35(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum02 *)pvDestination = (EEEnum02)s32Value;
}

// Each slot stores type, bounds, enum domain, actual C width and typed writer.
static const TDatasetValueCfg m_catValues[] =
{
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.u8NewVariable_1), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.u8NewVariable_2), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.u8NewVariable_3), NULL},
    {TINT16, 0xFFFFFFFEUL, 0x00000003UL, m_cau32Enum19, 4U, sizeof(gDb_tNvParamGeneral_1.eNewVariable_4), vDatasetWriteEnum19},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]), NULL},
    {TINT16, 0x00000000UL, 0x00000006UL, m_cau32Enum35, 7U, sizeof(gDb_tNvParamGeneral_1_1.eNewVariable_4), vDatasetWriteEnum35},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, sizeof(gDb_tNvParamGeneral_1_1.u8NewVariable_5), NULL}
};

static TVoid * const m_capvParameters[] =
{
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[1],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[2],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[3],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[4],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[5],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[6],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[7],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[8],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[9],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[10],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[11],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[12],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[13],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[14],
    &gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[15],
    &gDb_tNvParamGeneral_1.u8NewVariable_1,
    &gDb_tNvParamGeneral_1.u8NewVariable_2,
    &gDb_tNvParamGeneral_1.u8NewVariable_3,
    &gDb_tNvParamGeneral_1.eNewVariable_4,
    &gDb_tNvParamGeneral_1.af32NewVariable_5[0],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[1],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[2],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[3],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[4],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[5],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[6],
    &gDb_tNvParamGeneral_1.af32NewVariable_5[7],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[0],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[1],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[2],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[3],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[4],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[5],
    &gDb_tNvParamGeneral_1_1.au8NewVariable[6],
    &gDb_tNvParamGeneral_1_1.eNewVariable_4,
    &gDb_tNvParamGeneral_1_1.u8NewVariable_5
};

// Each entry owns a consecutive range of the block's values.
static const TDatasetListCfg m_catLists[] =
{
    {
        &gDb_tNvParamGeneral_1.tListRoot,
        &gDb_tNvParamGeneral_1.u32CrcLastIntFlashParamStored,
        &gDb_tNvParamGeneral_1.u32RevisionLastIntFlashParamStored,
        28U
    },
    {
        &gDb_tNvParamGeneral_1_1.tListRoot,
        &gDb_tNvParamGeneral_1_1.u32CrcLastIntFlashParamStored,
        &gDb_tNvParamGeneral_1_1.u32RevisionLastIntFlashParamStored,
        9U
    }
};

/* GLOBAL VARIABLE DECLARATIONS ==================================================================== */
const TDatasetCfg g_ctDatasetCfg =
{
    { GU32_PARAM_DATASET_ID, 0U, 37U, m_cau8Schema, m_catValues },
    0x802FC000UL,
    m_catLists,
    (TUint16)(sizeof(m_catLists) / sizeof(m_catLists[0])),
    m_capvParameters,
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn,
    (TUint16)sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn),
    2U
};
