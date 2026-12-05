/**
 * @file     DatasetCalibration.c
 * @brief    PDT calibration mapping for App01.
 */

/* INCLUDES ======================================================================================== */
#include <App_Db.h>
#include <App_DefEnu.h>
#include "Dataset.h"

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
static const TUint8 m_cau8Schema[] = { 0x4CU, 0x51U, 0x4DU, 0x41U, 0x5AU, 0x85U, 0x23U, 0xDEU, 0x28U, 0x3DU, 0xF0U, 0x0FU, 0xE8U, 0x3EU, 0x4AU, 0xA8U, 0x39U, 0xDFU, 0xE8U, 0x05U, 0x69U, 0x0EU, 0x3BU, 0x18U, 0x00U, 0xC9U, 0x63U, 0xBAU, 0x89U, 0x9DU, 0x47U, 0xEDU };

// Verify native field width and use typed assignments for C enums.
//lint -esym(751, TDatasetSlotSize0)
//lint -e{506,866}
typedef char TDatasetSlotSize0[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize1)
//lint -e{506,866}
typedef char TDatasetSlotSize1[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[1]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize2)
//lint -e{506,866}
typedef char TDatasetSlotSize2[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[2]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize3)
//lint -e{506,866}
typedef char TDatasetSlotSize3[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[3]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize4)
//lint -e{506,866}
typedef char TDatasetSlotSize4[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[4]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize5)
//lint -e{506,866}
typedef char TDatasetSlotSize5[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[5]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize6)
//lint -e{506,866}
typedef char TDatasetSlotSize6[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[6]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize7)
//lint -e{506,866}
typedef char TDatasetSlotSize7[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[7]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize8)
//lint -e{506,866}
typedef char TDatasetSlotSize8[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[8]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize9)
//lint -e{506,866}
typedef char TDatasetSlotSize9[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[9]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize10)
//lint -e{506,866}
typedef char TDatasetSlotSize10[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[10]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize11)
//lint -e{506,866}
typedef char TDatasetSlotSize11[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[11]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize12)
//lint -e{506,866}
typedef char TDatasetSlotSize12[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[12]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize13)
//lint -e{506,866}
typedef char TDatasetSlotSize13[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[13]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize14)
//lint -e{506,866}
typedef char TDatasetSlotSize14[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[14]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize15)
//lint -e{506,866}
typedef char TDatasetSlotSize15[(sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[15]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize16)
//lint -e{506,866}
typedef char TDatasetSlotSize16[(sizeof(gDb_tNvParamGeneral_1.u8NewVariable_1) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize17)
//lint -e{506,866}
typedef char TDatasetSlotSize17[(sizeof(gDb_tNvParamGeneral_1.u8NewVariable_2) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize18)
//lint -e{506,866}
typedef char TDatasetSlotSize18[(sizeof(gDb_tNvParamGeneral_1.u8NewVariable_3) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize19)
//lint -e{506,866}
typedef char TDatasetSlotSize19[(sizeof(gDb_tNvParamGeneral_1.eNewVariable_4) == 2U) ? 1 : -1];
static const TUint32 m_cau32Enum19[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL };
static TVoid vDatasetWriteEnum19(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum01 *)pvDestination = (EEEnum01)s32Value;
}
//lint -esym(751, TDatasetSlotSize20)
//lint -e{506,866}
typedef char TDatasetSlotSize20[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[0]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize21)
//lint -e{506,866}
typedef char TDatasetSlotSize21[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[1]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize22)
//lint -e{506,866}
typedef char TDatasetSlotSize22[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[2]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize23)
//lint -e{506,866}
typedef char TDatasetSlotSize23[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[3]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize24)
//lint -e{506,866}
typedef char TDatasetSlotSize24[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[4]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize25)
//lint -e{506,866}
typedef char TDatasetSlotSize25[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[5]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize26)
//lint -e{506,866}
typedef char TDatasetSlotSize26[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[6]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize27)
//lint -e{506,866}
typedef char TDatasetSlotSize27[(sizeof(gDb_tNvParamGeneral_1.af32NewVariable_5[7]) == 4U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize28)
//lint -e{506,866}
typedef char TDatasetSlotSize28[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[0]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize29)
//lint -e{506,866}
typedef char TDatasetSlotSize29[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[1]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize30)
//lint -e{506,866}
typedef char TDatasetSlotSize30[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[2]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize31)
//lint -e{506,866}
typedef char TDatasetSlotSize31[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[3]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize32)
//lint -e{506,866}
typedef char TDatasetSlotSize32[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[4]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize33)
//lint -e{506,866}
typedef char TDatasetSlotSize33[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[5]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize34)
//lint -e{506,866}
typedef char TDatasetSlotSize34[(sizeof(gDb_tNvParamGeneral_1_1.au8NewVariable[6]) == 1U) ? 1 : -1];
//lint -esym(751, TDatasetSlotSize35)
//lint -e{506,866}
typedef char TDatasetSlotSize35[(sizeof(gDb_tNvParamGeneral_1_1.eNewVariable_4) == 2U) ? 1 : -1];
static const TUint32 m_cau32Enum35[] = { 0x00000000UL, 0x00000001UL, 0x00000002UL, 0x00000003UL, 0x00000004UL, 0x00000005UL, 0x00000006UL };
static TVoid vDatasetWriteEnum35(TVoid *pvDestination, TUint32 u32Value)
{
    const TInt32 s32Value = (u32Value <= 0x7FFFFFFFUL) ? (TInt32)u32Value : (-1 - (TInt32)(0xFFFFFFFFUL - u32Value));
    *(EEEnum02 *)pvDestination = (EEEnum02)s32Value;
}
//lint -esym(751, TDatasetSlotSize36)
//lint -e{506,866}
typedef char TDatasetSlotSize36[(sizeof(gDb_tNvParamGeneral_1_1.u8NewVariable_5) == 1U) ? 1 : -1];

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
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TINT16, 0x00000000UL, 0x00000003UL, m_cau32Enum19, 4U, vDatasetWriteEnum19},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TFLOAT32, 0xFF7FFFFDUL, 0x7F7FFFFDUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL},
    {TINT16, 0x00000000UL, 0x00000006UL, m_cau32Enum35, 7U, vDatasetWriteEnum35},
    {TUINT8, 0x00000000UL, 0x000000FFUL, NULL, 0U, NULL}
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
    (TUint16)sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn)
};
