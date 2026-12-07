//==================================================================================================
//! @file ReadHardwareInfo.c
//! @brief ECU identity and read-only release information for App01 on TTC2390.
//! @details Uses native MATCH BRBL services; direct BSP identity access is deliberately excluded.
//! @date 2025-05-03
//! @par History
//! - 2026-11-30: Serve the configured MSW part number.
//! - 2026-11-03: Explicitly discard standard-library return values.
//! - 2026-10-01: manage PC compilation and modify reading of bootloader version
//! - 2026-10-31: Standardize file and function documentation.
//==================================================================================================

#include "ReadHardwareInfo.h"
#include <ItfBasOut.h>
#include <App_Db.h>
#include <Dataset.h>
#include <Cfg_PtcUds.h>
#include <string.h>

/** @details Reject known DIDs before the stack can attempt a database write. */
EUdsResponseCode eWriteReleaseDid(TUint8 cu8Instance, TUint16 u16Did,
                                 TUint16 u16DataLen, TUint8 au8Data[], TUint8 *pu8State)
{
    // The callback owns only the single App01 UDS instance.
    if (cu8Instance != UDS_IDX_PtcUds) return UDS_COM_CNC;
    (TVoid)u16DataLen;
    (TVoid)au8Data;
    (TVoid)pu8State;
    switch (u16Did)
    {
        // Every identity and release DID implemented here remains read-only.
        case 0xFD00U: case 0xF18CU: case 0xF180U: case 0xF181U:
        case 0xF182U: case 0xF191U: case 0xF195U: case 0xFE01U: case 0xFE02U: case 0xF1A0U:
            return UDS_COM_ROOR;
        default:
            return UDS_COM_SFNS;
    }
}

/** @details See ReadHardwareInfo.h for the callback and publication contract. */
EUdsResponseCode eReadReleaseDid(TUint8 cu8Instance, TUint16 u16Did,
                                TUint16 u16MaxLen, TUint8 au8Data[], TUint16 *pu16DataSize)
{
    // Reject invalid callback arguments before resetting the caller's length.
    if (cu8Instance != UDS_IDX_PtcUds) return UDS_COM_CNC;
    if ((au8Data == NULL) || (pu16DataSize == NULL)) return UDS_COM_CNC;
    // Every failure path leaves a deterministic zero response length.
    *pu16DataSize = 0U;

    // Serve the configured MSW part number from the existing PDT list.
    // The full 16-byte PDT field is the wire value, including configured padding.
    if (u16Did == 0xF181U)
    {
        const TUint16 u16Length = (TUint16)sizeof(gDb_tRam_ReleaseInfo.au8Ecu_MSW_PN);
        if (u16Length > u16MaxLen) return UDS_COM_RTL;
        (TVoid)memcpy(au8Data, gDb_tRam_ReleaseInfo.au8Ecu_MSW_PN, u16Length);
        *pu16DataSize = u16Length;
        return UDS_COM_PR;
    }

#ifndef COMPILER_SWITCH_TAR_PC
    TUint16 u16Length = 0U;
    if ((u16Did == 0xF18CU) || (u16Did == 0xFD00U) ||
        (u16Did == 0xF180U) || (u16Did == 0xF195U))
    {
        /* No verified MATCH equivalent for these DDI values. */
        return UDS_COM_CNC;
    }
    if ((u16Did == 0xF191U) || (u16Did == 0xFE01U)
        || (u16Did == 0xFE02U) || (u16Did == 0xF1A0U))
    {
        // BRBL-backed DIDs require prior branding-block validation.
        TUint8 au8Value[16];
        if (!gDb_tRamReturnValues.boIoDdiBrblExists) return UDS_COM_CNC;
        EUdsResponseCode eResponse;
        eResponse = ePtcUdsGetDataFromBrbl(u16Did, sizeof(au8Value), au8Value, &u16Length);
        // Translate an unsupported branding DID to the public out-of-range response.
        if (eResponse == UDS_COM_SFNS) return UDS_COM_ROOR;
        if (eResponse != UDS_COM_PR) return eResponse;
        if (u16Length > sizeof(au8Value)) return UDS_COM_GPF;
        if (u16Length > u16MaxLen) return UDS_COM_RTL;
        (TVoid)memcpy(au8Data, au8Value, u16Length);
        *pu16DataSize = u16Length;
        return UDS_COM_PR;
    }
#else
    // PC simulation has no DDI or BRBL payload.
    switch (u16Did)
    {
        case 0xFD00U: case 0xF18CU: case 0xF180U:
        case 0xF191U: case 0xF195U: case 0xFE01U: case 0xFE02U: case 0xF1A0U:
            return UDS_COM_CNC;
        default:
            break;
    }
#endif
    // Report the PN from the list selected by the PDT mapping after both owners are ready.
    if (u16Did == 0xF182U)
    {
        const TUint16 u16PartNumberSize = (TUint16)sizeof(gDb_tNvParamGeneral_1.au8DST_Arquus_Pn);

        // A missing PN mapping cannot report an applied calibration.
        if ((boDatasetAppReady() != TRUE) || (u16PartNumberSize == 0U))
        {
            return UDS_COM_CNC;
        }

        // Conserver le contrat des autres DIDs fixes en cas de tampon insuffisant.
        if (u16PartNumberSize > u16MaxLen)
        {
            return UDS_COM_RTL;
        }
        (TVoid)memcpy(au8Data, gDb_tNvParamGeneral_1.au8DST_Arquus_Pn, u16PartNumberSize);
        *pu16DataSize = u16PartNumberSize;
        return UDS_COM_PR;
    }
    // Let the MATCH database lookup handle every DID outside this module's contract.
    return UDS_COM_SFNS;
}

#ifndef COMPILER_SWITCH_TAR_PC
/** @brief Read a BRBL DID into a bounded release-info field (up to 16 bytes).
 * @param[in] u16Did BRBL identifier.
 * @param[out] pu8Data Destination with room for u16Size bytes.
 * @param[in] u16Size Destination capacity in bytes, maximum 16.
 * @param[out] pu16Length Published byte count, zero on failure.
 * @param[out] pu16Response UDS result, including UDS_COM_GPF for oversized replies.
 */
static TVoid vReadBrblReleaseDid(TUint16 u16Did, TUint8 *pu8Data, TUint16 u16Size,
                                TUint16 *pu16Length, TUint16 *pu16Response)
{
    TUint8 au8Value[16];
    TUint16 u16Length = 0U;
    EUdsResponseCode eResponse = ePtcUdsGetDataFromBrbl(u16Did, u16Size, au8Value, &u16Length);

    // Preserve the PDT byte defaults on errors and for unused trailing bytes.
    *pu16Length = 0U;
    if ((eResponse == UDS_COM_PR) && (u16Length <= u16Size))
    {
        (TVoid)memcpy(pu8Data, au8Value, u16Length);
        *pu16Length = u16Length;
    }
    else if (eResponse == UDS_COM_PR)
    {
        eResponse = UDS_COM_GPF;
    }
    *pu16Response = (TUint16)eResponse;
}

/** @details See ReadHardwareInfo.h for the callback and publication contract. */
TVoid vReadBrblReleaseInfo(TVoid)
{
    TUint8 au8Mnemonic[16];
    TUint16 u16MnemonicLength;
    TUint16 u16MnemonicResponse;

    // Mnemonic needs a temporary buffer because its PDT destination has a separate contract.
    vReadBrblReleaseDid(0xF1A0U, au8Mnemonic, sizeof(au8Mnemonic),
                        &u16MnemonicLength, &u16MnemonicResponse);
    if (u16MnemonicResponse == (TUint16)UDS_COM_PR)
    {
        // Keep the PDT default intact if the BRBL returns an oversized mnemonic.
        if (u16MnemonicLength <= sizeof(gDb_tRam_ReleaseInfo.au8Ecu_Mnemonic))
        {
            (TVoid)memcpy(gDb_tRam_ReleaseInfo.au8Ecu_Mnemonic, au8Mnemonic, u16MnemonicLength);
        }
        else
        {
            vPrint("ERR BRBL DID 0xF1A0 too long for PDT: %u", u16MnemonicLength);
        }
    }
    // Store each BRBL result code and length beside its corresponding release field.
    // The helper preserves the PDT byte defaults whenever an individual read fails.
    // F191 publishes the hardware part number returned by BRBL.
    vReadBrblReleaseDid(0xF191U, gDb_tRam_ReleaseInfo.au8Ecu_Hardware_PN,
        sizeof(gDb_tRam_ReleaseInfo.au8Ecu_Hardware_PN),
        &gDb_tRam_ReleaseInfo.u16DataLenHardware, &gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDHard);
    // FE01 publishes the bootloader part number and its independent status.
    vReadBrblReleaseDid(0xFE01U, gDb_tRam_ReleaseInfo.au8Ecu_BL_PN,
        sizeof(gDb_tRam_ReleaseInfo.au8Ecu_BL_PN),
        &gDb_tRam_ReleaseInfo.u16DataLenBL, &gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDBL);
    // FE02 publishes the branding-block part number and its independent status.
    vReadBrblReleaseDid(0xFE02U, gDb_tRam_ReleaseInfo.au8Ecu_Brbl_PN,
        sizeof(gDb_tRam_ReleaseInfo.au8Ecu_Brbl_PN),
        &gDb_tRam_ReleaseInfo.u16DataLenBRBL, &gDb_tRam_ReleaseInfo.u16UdsResponseCodeReadDIDBRBL);
}

#endif
