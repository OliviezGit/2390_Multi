/**
 * @file DatasetMapping.c
 * @brief Generated local BMSD v1 mapping for App01 and PC peer validation.
 * @details Generated from C0.dbmx by GenerateDataset.py. Do not edit.
 * @author Generator (human ownership to be assigned)
 * @version 1.0.0
 */
#include "ReadParametersIntFlash.h"
#include <App_Db.h>
#include <App_DefEnu.h>


#if defined(BMS_DATASET_PC_INTEGRATION)
#define DATASET_LOCAL_COUNT 28U

/** @brief Capture the actual owner PDT variables in schema order.
 *  @param[out] pu8Values Writable DATASET_LOCAL_COUNT byte array.
 *  @note PC evidence only, not decoded from the input sector.
 */
static TVoid vDatasetCaptureLocal(TUint8 *pu8Values)
{
    // Generated readback uses the same ordered schema, not the import buffer.
    pu8Values[0U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0];
    pu8Values[1U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[1];
    pu8Values[2U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[2];
    pu8Values[3U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[3];
    pu8Values[4U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[4];
    pu8Values[5U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[5];
    pu8Values[6U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[6];
    pu8Values[7U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[7];
    pu8Values[8U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[8];
    pu8Values[9U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[9];
    pu8Values[10U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[10];
    pu8Values[11U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[11];
    pu8Values[12U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[12];
    pu8Values[13U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[13];
    pu8Values[14U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[14];
    pu8Values[15U] = gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[15];
    pu8Values[16U] = gDb_tNvParamGeneral_1.u8NewVariable_1;
    pu8Values[17U] = gDb_tNvParamGeneral_1.u8NewVariable_2;
    pu8Values[18U] = gDb_tNvParamGeneral_1.u8NewVariable_3;
    pu8Values[19U] = gDb_tNvParamGeneral_1.u8NewVariable_4;
    pu8Values[20U] = gDb_tNvParamGeneral_1.u8NewVariable_5;
    pu8Values[21U] = gDb_tNvParamGeneral_1.u8NewVariable_6;
    pu8Values[22U] = gDb_tNvParamGeneral_1.u8NewVariable_7;
    pu8Values[23U] = gDb_tNvParamGeneral_1.u8NewVariable_8;
    pu8Values[24U] = gDb_tNvParamGeneral_1.u8NewVariable_9;
    pu8Values[25U] = gDb_tNvParamGeneral_1.u8NewVariable_10;
    pu8Values[26U] = gDb_tNvParamGeneral_1.u8NewVariable_11;
    pu8Values[27U] = gDb_tNvParamGeneral_1.u8NewVariable_12;
}

/** @brief Validate the other application's PC file without writing its parameters.
 * @param[in] pcu8Image Complete readable PC sector snapshot.
 * @param[in] u32Length Number of accessible bytes.
 * @return BMSD validation status for App02.
 */
static ERetVal eDatasetValidatePeer(const TUint8 *pcu8Image, TUint32 u32Length)
{
    static const TUint8 cau8PeerSchema[32] = { 0x4FU, 0xACU, 0xF7U, 0x31U, 0x80U, 0x3FU, 0x92U, 0x34U, 0x67U, 0x21U, 0x99U, 0xEDU, 0xE3U, 0xDBU, 0x1FU, 0x29U, 0x55U, 0x2FU, 0x34U, 0x3BU, 0x83U, 0x8CU, 0x57U, 0x50U, 0xCEU, 0xA7U, 0x46U, 0x84U, 0x54U, 0x2EU, 0x49U, 0x98U };
    static const TUint8 cau8PeerMin[13] = { 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U };
    static const TUint8 cau8PeerMax[13] = { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU };
    TUint8 au8Discard[13];

    // Apply the peer's own schema and bounds to this snapshot without touching PDT.
    return eReadParametersIntFlash(pcu8Image, u32Length, 1U, GU32_PARAM_DATASET_ID, cau8PeerSchema,
                                   13U, cau8PeerMin, cau8PeerMax, au8Discard);
}
#endif

static const TUint8 cau8Schema[32] = { 0x35U, 0xE2U, 0x3CU, 0x81U, 0x96U, 0x59U, 0xEFU, 0x58U, 0xA2U, 0x1FU, 0x7EU, 0x3FU, 0x22U, 0x3AU, 0x81U, 0xE7U, 0x9CU, 0x3CU, 0x04U, 0xF9U, 0x30U, 0x6BU, 0xC2U, 0xD5U, 0x35U, 0xC4U, 0xF6U, 0xFCU, 0x0BU, 0xFEU, 0x69U, 0x11U };
static const TUint8 cau8Min[28] = { 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U };
static const TUint8 cau8Max[28] = { 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU, 0xFFU };

/**
 * @brief Validate candidate image and copy only this application's parameters.
 * @param[in] pcu8Image Readable immutable 16384-byte sector snapshot.
 * @param[in] u32Length Number of accessible bytes.
 * @retval R_OKAY Local mapping applied; no FEE request.
 * @return Other reader error; no PDT variable changed.
 * @pre Owning task only, before dependent functions use parameters.
 */
#if defined(BMS_DATASET_INTEGRATION)
static
#endif
ERetVal eDatasetImportLocal(const TUint8 *pcu8Image, TUint32 u32Length)
{
    TUint8 au8Values[28];
    ERetVal eResult;
    // Compile-time check of the generated PDT array size.
    (TVoid)sizeof(char
        [1 + 2 * (int)sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn) - 2 * (int)(16U * sizeof(TUint8))]
        [1 + 2 * (int)(16U * sizeof(TUint8)) - 2 * (int)sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn)]);
    // Validate the entire sector and every parameter before touching PDT.
    eResult = eReadParametersIntFlash(pcu8Image, u32Length, 0U, GU32_PARAM_DATASET_ID, cau8Schema,
                                     28U, cau8Min, cau8Max, au8Values);
    if (eResult != R_OKAY)
    {
        // Preserve all previous values on any error.
        return eResult;
    }
    // Only this task owns these generated lvalues. No cross-core writes.
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[0] = au8Values[0U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[1] = au8Values[1U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[2] = au8Values[2U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[3] = au8Values[3U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[4] = au8Values[4U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[5] = au8Values[5U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[6] = au8Values[6U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[7] = au8Values[7U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[8] = au8Values[8U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[9] = au8Values[9U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[10] = au8Values[10U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[11] = au8Values[11U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[12] = au8Values[12U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[13] = au8Values[13U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[14] = au8Values[14U];
    gDb_tNvParamGeneral_1.au8DST_Arquus_Pn[15] = au8Values[15U];
    gDb_tNvParamGeneral_1.u8NewVariable_1 = au8Values[16U];
    gDb_tNvParamGeneral_1.u8NewVariable_2 = au8Values[17U];
    gDb_tNvParamGeneral_1.u8NewVariable_3 = au8Values[18U];
    gDb_tNvParamGeneral_1.u8NewVariable_4 = au8Values[19U];
    gDb_tNvParamGeneral_1.u8NewVariable_5 = au8Values[20U];
    gDb_tNvParamGeneral_1.u8NewVariable_6 = au8Values[21U];
    gDb_tNvParamGeneral_1.u8NewVariable_7 = au8Values[22U];
    gDb_tNvParamGeneral_1.u8NewVariable_8 = au8Values[23U];
    gDb_tNvParamGeneral_1.u8NewVariable_9 = au8Values[24U];
    gDb_tNvParamGeneral_1.u8NewVariable_10 = au8Values[25U];
    gDb_tNvParamGeneral_1.u8NewVariable_11 = au8Values[26U];
    gDb_tNvParamGeneral_1.u8NewVariable_12 = au8Values[27U];
    return R_OKAY;
}
