//==================================================================================================
//! @file ReadHardwareInfo.c
//! @brief ECU identity and read-only release information for App01 on TTC2390.
//! @details Uses independent DDI and BRBL sources. DDI buffers meet the MPU alignment contract.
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

#include "RemoteDatasetRead.inc"

#ifndef COMPILER_SWITCH_TAR_PC
#include <IoDdi.h>

static TBoolean boBootloaderVersionAvailable = FALSE;
static TBoolean boApplicationVersionAvailable = FALSE;

/**
 * @brief Encode a version word in bootloader response byte order.
 * @param[out] pu8Data Four writable bytes.
 * @param[in] u32Value Version word.
 */
static TVoid vStoreU32BigEndian(TUint8 *pu8Data, TUint32 u32Value)
{
    pu8Data[0] = (TUint8)(u32Value >> 24U);
    pu8Data[1] = (TUint8)(u32Value >> 16U);
    pu8Data[2] = (TUint8)(u32Value >> 8U);
    pu8Data[3] = (TUint8)u32Value;
}

/** @brief Read and validate a DDI identity string without including its terminator.
 * @param[in] u16Did FD00 for production code or F18C for serial number.
 * @param[in] u16Capacity Writable destination length in bytes.
 * @param[out] pu8Data Destination, unchanged on failure.
 * @param[out] pu16Length Number of bytes copied on success.
 * @retval UDS_COM_PR Identity copied from DDI.
 * @retval UDS_COM_CNC DDI read failed or no valid bounded string.
 * @retval UDS_COM_RTL Destination too small for the complete identity.
 */
static EUdsResponseCode eReadDdiIdentity(TUint16 u16Did, TUint16 u16Capacity,
                                       TUint8 *pu8Data, TUint16 *pu16Length)
{
    // The BSP requires both the pointer and the supplied size to be MPU-aligned.
    IO_DDI_DECLARE_BUFFER(au8Value, TT_DDI_PRODUCTION_CODE_MAX);
    const TUint16 u16Limit = (u16Did == 0xF18CU) ? 64U : 160U;
    const TUint8 *pu8End;
    TUint16 u16Length;
    TtErrorType eError;

    // Prevent unwritten stack bytes from appearing to terminate a partial read.
    (TVoid)memset(au8Value, 0xFF, sizeof(au8Value));
    eError = (u16Did == 0xF18CU)
        ? IoDdiDeviceSerialGet((char *)au8Value, sizeof(au8Value))
        : IoDdiProductionCodeGet((char *)au8Value, sizeof(au8Value));
    if (eError != TT_E_OK)
    {
        vPrint("ERR DDI DID 0x%04X read failed: %d", (unsigned int)u16Did, (int)eError);
        return UDS_COM_CNC;
    }

    // Retain the BMS_M DID limits, which are independent of RAM display capacity.
    pu8End = memchr(au8Value, 0, (size_t)u16Limit + 1U);
    if ((pu8End == NULL) || (pu8End == au8Value))
    {
        return UDS_COM_CNC;
    }
    u16Length = (TUint16)(pu8End - au8Value);
    if (u16Length > u16Capacity)
    {
        return UDS_COM_RTL;
    }
    // Only copy a complete, terminated string that fits the caller's destination.
    (TVoid)memcpy(pu8Data, au8Value, u16Length);
    *pu16Length = u16Length;
    return UDS_COM_PR;
}

#endif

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
    if ((u16Did == 0xF18CU) || (u16Did == 0xFD00U))
    {
        // Read the complete identity from DDI, independently of the smaller PDT field.
        return eReadDdiIdentity(u16Did, u16MaxLen, au8Data, pu16DataSize);
    }

    if (u16Did == 0xF180U)
    {
        // Publish bootloader version bytes only after a successful DDI query.
        u16Length = (TUint16)sizeof(gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion);
        if (!boBootloaderVersionAvailable) return UDS_COM_CNC;
        if (u16Length > u16MaxLen) return UDS_COM_RTL;
        (TVoid)memcpy(au8Data, gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion, u16Length);
        *pu16DataSize = u16Length;
        return UDS_COM_PR;
    }
    if (u16Did == 0xF195U)
    {
        // Publish application version bytes only after a successful DDI query.
        u16Length = (TUint16)sizeof(gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion);
        if (!boApplicationVersionAvailable) return UDS_COM_CNC;
        if (u16Length > u16MaxLen) return UDS_COM_RTL;
        (TVoid)memcpy(au8Data, gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion, u16Length);
        *pu16DataSize = u16Length;
        return UDS_COM_PR;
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
    // Report the PN from the list selected by the PDT mapping after both owners are ready.
    if (u16Did == 0xF182U)
    {
        const TUint16 u16PartNumberSize = g_ctDatasetCfg.u16PartNumberSize;

        // A missing PN mapping cannot report an applied calibration.
        if ((boDatasetAppReady() != TRUE) || (g_ctDatasetCfg.pcu8PartNumber == NULL) || (u16PartNumberSize == 0U))
        {
            return UDS_COM_CNC;
        }

        // Conserver le contrat des autres DIDs fixes en cas de tampon insuffisant.
        if (u16PartNumberSize > u16MaxLen)
        {
            return UDS_COM_RTL;
        }
        (TVoid)memcpy(au8Data, g_ctDatasetCfg.pcu8PartNumber, u16PartNumberSize);
        *pu16DataSize = u16PartNumberSize;
        return UDS_COM_PR;
    }
    return eReadRemoteDatasetDid(cu8Instance, u16Did, u16MaxLen, au8Data, pu16DataSize);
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

//--------------------------------------------------------------------------------------------------
//! @brief Populate the ECU identity and software versions in RAM.
//! @details On hardware, read the production code, serial number and software versions through DDI.
//!          On DDI errors, leave the corresponding PDT defaults intact.
//--------------------------------------------------------------------------------------------------
TVoid vReadEcuIdentityFromDdi(TVoid)
{
    TtErrorType err;
    TtVersionType blVersion __attribute__((aligned(TT_MPU_DATA_ALIGN)));
    TtVersionType appVersion __attribute__((aligned(TT_MPU_DATA_ALIGN)));
    TUint16 u16Length;

    // A failed DDI query on restart must not qualify a version from a previous run.
    boBootloaderVersionAvailable = FALSE;
    boApplicationVersionAvailable = FALSE;

    // Reserve room for a terminating NUL in the PDT display fields. The helper
    // leaves these fields intact after a failed or oversized identity read.
    if (eReadDdiIdentity(0xFD00U, (TUint16)(sizeof(gDb_tRam_ReleaseInfo.au8TTC_ECU_ProdCode) - 1U),
                         gDb_tRam_ReleaseInfo.au8TTC_ECU_ProdCode, &u16Length) == UDS_COM_PR)
    {
        gDb_tRam_ReleaseInfo.au8TTC_ECU_ProdCode[u16Length] = 0U;
    }
    // Preserve the existing PDT padding after the NUL for both strings.
    if (eReadDdiIdentity(0xF18CU, (TUint16)(sizeof(gDb_tRam_ReleaseInfo.au8TTC_ECU_Serial_Number) - 1U),
                         gDb_tRam_ReleaseInfo.au8TTC_ECU_Serial_Number, &u16Length) == UDS_COM_PR)
    {
        gDb_tRam_ReleaseInfo.au8TTC_ECU_Serial_Number[u16Length] = 0U;
    }

    // Encode the DDI words in the same byte order as the existing bootloader DID.
    err = IoDdiBlVersionGet(&blVersion);

    if (err == TT_E_OK)
    {
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion[0], (TUint32)blVersion.buildEpoch);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion[4], (TUint32)blVersion.major);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion[8], (TUint32)blVersion.minor);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8TTC_ECU_BootLoaderDateVersion[12], (TUint32)blVersion.patch);
        boBootloaderVersionAvailable = TRUE;
    }
    else
    {
        vPrint("ERR DDI bootloader version unavailable: %d", (TInt16)err);
    }

    // App and bootloader versions are qualified independently of each other and of BRBL.
    err = IoDdiAppVersionGet(&appVersion);
    if (err == TT_E_OK)
    {
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion[0], (TUint32)appVersion.buildEpoch);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion[4], (TUint32)appVersion.major);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion[8], (TUint32)appVersion.minor);
        vStoreU32BigEndian(&gDb_tRam_ReleaseInfo.au8APDB_ApplicationDateVersion[12], (TUint32)appVersion.patch);
        boApplicationVersionAvailable = TRUE;
    }
    else
    {
        vPrint("ERR DDI application version unavailable: %d", (TInt16)err);
    }
}
#endif
