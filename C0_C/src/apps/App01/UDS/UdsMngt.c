//**************************************************************************************************
//! @file UdsMngt.c
//! @brief App01 BRBL and UDS lifecycle port from BMS_M 668e28120c4cef9c465949f2911a03eb086e8083.
//! @version 1.0.0
//! @details App01 owns the BRBL lifecycle and keeps keys in private RAM.
//!          An accepted ECUReset softReset ($11 $03) is answered and executed natively
//!          by PtcUds for App01; the accepted request is exposed so that the App01
//!          Dataset shutdown announces the coordinated restart of App02.
//**************************************************************************************************
#include "UdsMngt.h"
#include "ReadHardwareInfo.h"
#include "UdsDatasetWrite.h"
#include <App_Db.h>
#include <Cfg_PtcUds.h>
#include <ItfPtcUds.h>

/**
 * @brief Dispatch UDS writes with the release DID guard first.
 * @param[in] cu8Instance App01 diagnostic instance.
 * @param[in] u16Did DID supplied by the tester.
 * @param[in] u16DataLen Length of the requested value in bytes.
 * @param[in] au8Data Value buffer supplied by the UDS stack.
 * @param[in,out] pu8State UDS continuation state, initially zero.
 * @return UDS result, including response-pending while App02 is saving its list.
 */
static EUdsResponseCode eWriteAppDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16DataLen, TUint8 au8Data[], TUint8 *pu8State)
{
    const EUdsResponseCode eRelease = eWriteReleaseDid(cu8Instance, u16Did, u16DataLen, au8Data, pu8State);

    // A guarded release DID keeps its response. Route only the remaining calibration writes.
    return (eRelease == UDS_COM_SFNS)
        ? eUdsDatasetWriteDid(cu8Instance, u16Did, u16DataLen, au8Data, pu8State) : eRelease;
}

/** @brief Register both App01 service callbacks while retaining the first failure.
 * @pre MATCH communication is initialized.
 * @return First registration error, or R_OKAY.
 */
static ERetVal eRegisterReleaseDidCallbacks(TVoid)
{
    // The write guard also serves generated RO DIDs when the read registration fails.
    const ERetVal eRead = ePtcUdsSetReadDidFunction(UDS_IDX_PtcUds, eReadReleaseDid);
    const ERetVal eWrite = ePtcUdsSetWriteDidFunction(UDS_IDX_PtcUds, eWriteAppDid);
    return (eRead != R_OKAY) ? eRead : eWrite;
}

#if !defined(COMPILER_SWITCH_TAR_PC)
#include <string.h>
#include <ItfCore.h>
#include <ItfGlobal.h>
#include <ItfBasMath.h>
#include <ItfBasOut.h>
#include <App_ErrBitPos.h>
#include <App_LibTab.h>
#include <ItfBloErr.h>
#include "ManageSwitchToBootloader.h"
#include <Dataset.h>
#define XTEA_DELTA (TUint32)0x9E3779B9UL
#define XTEA_NUM_CYCLES (TUint32)32UL
// No secret key in a PDT list or in an inter-app publication.
static TUint32 m_aau32Keys[9][4];
static TBoolean m_boReady;
static TBoolean m_boInitialized;
static TBoolean m_boAutoSwitch;
// Accepted $11 $03 read by the App01 Dataset shutdown; frozen once AppShutDown has started.
static TBoolean m_boWarmResetRequested;
static TUint8 m_u8LifeByte = 0U;
static TUint32 xor128(TUint32 u32Multiplier);
static TVoid vXtea64Encipher(TUint32 *const v0, TUint32 *const v1, const TUint32 *const key);
//--------------------------------------------------------------------------------------------------
//! @brief Generate a 64-bit UDS security access seed.
//! @pre au8SeedBuffer and pu8SeedSize are non-null.
//! @param[in] cu8InstNo UDS instance number; must identify App01.
//! @param[in] u8RequestSeedValue Request-seed subfunction value selecting the access level.
//! @param[in] au8AccessDataRecord Optional access data record; currently unused.
//! @param[in] u8AccessDataRecordLength Access data record length; currently unused.
//! @param[in] u8SeedBufferMaxSize Available seed buffer length in bytes.
//! @param[out] au8SeedBuffer Generated seed bytes.
//! @param[out] pu8SeedSize Seed length in bytes.
//! @retval UDS_COM_PR An 8-byte seed was generated.
//! @retval UDS_COM_SAD Wrong instance or complete BRBL security setup unavailable.
//! @retval UDS_COM_CNC Null output pointer.
//! @retval UDS_COM_RTL The seed buffer is too small.
//--------------------------------------------------------------------------------------------------
static EUdsResponseCode eXtea64SeedFunction(TUint8 const cu8InstNo, TUint8 u8RequestSeedValue, TUint8 au8AccessDataRecord[],
                                     TUint8 u8AccessDataRecordLength, TUint8 u8SeedBufferMaxSize,
                                     TUint8 au8SeedBuffer[], TUint8 *pu8SeedSize)
{
    EUdsResponseCode eResult;

    /* Parameters required by the UDS callback ABI. */
    (TVoid) au8AccessDataRecord;
    (TVoid) u8AccessDataRecordLength;

    // Reject the request until all BRBL keys and callbacks are available.
    if ((m_boReady != TRUE) || (cu8InstNo != UDS_IDX_PtcUds))
    {
        return UDS_COM_SAD;
    }
    // In Programming Session, never generate a seed for an unauthorized level.
    if ((u8PtcUdsGetDiagnosticSession(cu8InstNo) == UDS_LEV_DS_PRGS) &&
        (boUdsProgrammingLevelAllowed(u8RequestSeedValue) != TRUE))
    {
        return UDS_COM_SAD;
    }
    if ((au8SeedBuffer == NULL) || (pu8SeedSize == NULL))
    {
        return UDS_COM_CNC;
    }
    *pu8SeedSize = 0U;
    // Report required capacity without writing a partial seed.
    if (u8SeedBufferMaxSize < 8U)
    {
        eResult = UDS_COM_RTL;
    }
    else
    {
        TUint32 u32SeedWordLow;
        TUint32 u32SeedWordHigh;

        // generate seed
        u32SeedWordLow = xor128(1);
        u32SeedWordHigh = xor128(m_u8LifeByte);

        // put seed into buffer
        vConvU32toCanDat(DATA_MOTOROLA, u32SeedWordLow, au8SeedBuffer);
        (TVoid) memmove(&au8SeedBuffer[4], au8SeedBuffer, 4U);
        vConvU32toCanDat(DATA_MOTOROLA, u32SeedWordHigh, au8SeedBuffer);
        *pu8SeedSize = 8U;
        eResult = UDS_COM_PR;
    }

    return eResult;
}
//--------------------------------------------------------------------------------------------------
//! @brief Generate a 64-bit UDS key by XTEA encryption of the seed.
//! @details The input seed buffer is not modified.
//! @pre Seed, key and size pointers are non-null; the seed contains at least 8 readable bytes.
//! @param[in] cu8InstNo UDS instance number; must identify App01.
//! @param[in] u8SendKeyValue Send-key subfunction value selecting the security access level.
//! @param[in] u8SeedSize Provided seed length in bytes; must be 8.
//! @param[in] au8SeedBuffer Eight readable seed bytes.
//! @param[in] u8KeyMaxSize Available key buffer length in bytes.
//! @param[out] au8KeyBuffer Generated key bytes.
//! @param[out] pu8KeySize Key length in bytes.
//! @retval UDS_COM_PR An 8-byte key was generated.
//! @retval UDS_COM_SAD Wrong instance or complete BRBL security setup unavailable.
//! @retval UDS_COM_CNC Invalid seed length or null pointer.
//! @retval UDS_COM_RTL The key buffer is too small.
//! @retval UDS_COM_SFNS The security access subfunction is not supported.
//--------------------------------------------------------------------------------------------------
static EUdsResponseCode eXtea64KeyFunction(TUint8 const cu8InstNo, TUint8 u8SendKeyValue, TUint8 u8SeedSize,
                                    TUint8 au8SeedBuffer[], TUint8 u8KeyMaxSize, TUint8 au8KeyBuffer[],
                                    TUint8 *pu8KeySize)
{
    EUdsResponseCode eResult = UDS_COM_PR;

    TUint32 u32SeedWordLow;
    TUint32 u32SeedWordHigh;
    // Reject requests before initialization or outside the owning UDS instance.
    if ((m_boReady != TRUE) || (cu8InstNo != UDS_IDX_PtcUds))
    {
        return UDS_COM_SAD;
    }
    // Independently enforce the same programming whitelist in the key callback.
    // MATCH still compares the calculated key with the received key.
    if ((u8PtcUdsGetDiagnosticSession(cu8InstNo) == UDS_LEV_DS_PRGS) &&
        ((u8SendKeyValue == 0U) || ((u8SendKeyValue & 1U) != 0U) ||
         (boUdsProgrammingLevelAllowed((TUint8)(u8SendKeyValue - 1U)) != TRUE)))
    {
        return UDS_COM_SAD;
    }
    if ((au8SeedBuffer == NULL) || (au8KeyBuffer == NULL) || (pu8KeySize == NULL) || (u8SeedSize != 8U))
    {
        return UDS_COM_CNC;
    }
    *pu8KeySize = 0U;
    if (u8KeyMaxSize < 8U)
    {
        eResult = UDS_COM_RTL;
    }
    else
    {

        // extract seed from buffer
        u32SeedWordHigh = u32ConvCanDat(DATA_MOTOROLA, au8SeedBuffer);
        u32SeedWordLow = u32ConvCanDat(DATA_MOTOROLA, &au8SeedBuffer[4]);

        // Create the key depending on the send key subfunction value (access level + 1)
        switch (u8SendKeyValue)
        {
        case 2: //ACC_DEALER seed 0x1
                // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[2U]);
            break;

        case 4: //ACC_PRODUCTION seed 0x3
                // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[3U]);
            break;

        case 6: //ACC_SERVICE seed 0x5
                // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[4U]);
            break;

        case 8: //ACC_EOM seed 0x7
                // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[5U]);
            break;

        case 10: //ACC_INTEGRATION seed 0x9
                 // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[6U]);
            break;

        case 12: //ACC_ENGINEERING seed 0x11
            // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[7U]);
            break;

        case 14: //ACC_DEVELOPPEMENT seed 0x13
            // encrypt seed;
            vXtea64Encipher(&u32SeedWordLow, &u32SeedWordHigh, m_aau32Keys[8U]);
            break;

        // If send key subfunction value is not supported then select an error result
        default:
            eResult = UDS_COM_SFNS;
            break;
        }

        if (eResult == UDS_COM_PR)
        {
            // put encrypted seed (=key) into key variable which is then compared to the received key by MATCH
            vConvU32toCanDat(DATA_MOTOROLA, u32SeedWordLow, &au8KeyBuffer[4]);
            vConvU32toCanDat(DATA_MOTOROLA, u32SeedWordHigh, au8KeyBuffer);
            *pu8KeySize = 8U;
        }
    }

    return eResult;
}


//--------------------------------------------------------------------------------------------------
//! @brief Derive a pseudo-random word from the system time and a multiplier.
//! @param[in] u32Multiplier Multiplier applied to the current system time.
//! @return Derived 32-bit pseudo-random value.
//--------------------------------------------------------------------------------------------------
static TUint32 xor128(TUint32 u32Multiplier)
{
    TUint32 t = u32CoreGetTime();
    t = t * u32Multiplier;

    TUint32 x = t >> 16;
    TUint32 w = t << 16;

    t = x ^ (x << 11);
    w = w ^ (w >> 19) ^ (t ^ (t >> 8));
    return w;
}

//--------------------------------------------------------------------------------------------------
//! @brief Encipher two 32-bit words using the configured XTEA rounds.
//! @pre v0 and v1 are non-null and key provides four readable 32-bit words.
//! @param[in,out] v0 Low 32-bit word to encipher.
//! @param[in,out] v1 High 32-bit word to encipher.
//! @param[in] key Four-word XTEA key.
//--------------------------------------------------------------------------------------------------
static TVoid vXtea64Encipher(TUint32 *const v0, TUint32 *const v1, const TUint32 *const key)
{
    TUint16 i;
    TUint32 sum = 0;
    for (i = 0; i < XTEA_NUM_CYCLES; i++)
    {
        *v0 += (((*v1 << 4) ^ (*v1 >> 5)) + *v1) ^ (sum + key[sum & 3U]);
        sum += XTEA_DELTA;
        *v1 += (((*v0 << 4) ^ (*v0 >> 5)) + *v0) ^ (sum + key[(sum >> 11U) & 3U]);
    }
}

/** @brief Explicitly erase the private key table, including partial loads. */
static TVoid vClearKeys(TVoid)
{
    TUint8 u8Index;
    TUint8 u8Word;
    for (u8Index = 0U; u8Index < 9U; ++u8Index)
    {
        for (u8Word = 0U; u8Word < 4U; ++u8Word)
        {
            *((volatile TUint32 *)&m_aau32Keys[u8Index][u8Word]) = 0U;
        }
    }
}

/** @brief Gate native AUTO_SA requests before protocol processing.
 * @param[in] cu8Instance UDS instance.
 * @param[in] u16ServiceId UDS service identifier.
 * @param[in] au8Data Read-only service request bytes.
 * @param[in] u16DataLen Request length in bytes.
 * @return UDS_COM_PR if permitted, otherwise the policy NRC.
 * @retval UDS_COM_CNC $11 $03 while App02 is still saving a Dataset write or
 *         has not yet withdrawn the acknowledgement of the previous $11 $03.
 * @note Does not authenticate a key or perform a reset. An accepted $11 $03
 *       is only recorded for boUdsMngtWarmResetRequested().
 * @pre Called by PtcUds in the App01 task, before the service is processed.
 */
static EUdsResponseCode eUdsAutoSwitchCondition(TUint8 cu8Instance, TUint16 u16ServiceId,
    TUint8 au8Data[], TUint16 u16DataLen)
{
    EUdsResponseCode eResponse;
    TBoolean boWarmReset;

    // Reject switch-related requests on any unexpected instance.
    if (cu8Instance != UDS_IDX_PtcUds)
    {
        return UDS_COM_CNC;
    }
    eResponse = eUdsBootloaderRequestCondition(
        ((m_boAutoSwitch == TRUE) && (m_boReady == TRUE)) ? TRUE : FALSE,
        u8PtcUdsGetDiagnosticSession(cu8Instance), u16ServiceId, au8Data, u16DataLen);

    /* PtcUds natively answers $51 $03 and soft-resets App01 only. The App01 Dataset
     * shutdown then asks App02 to perform its own native controlled shutdown. Refuse
     * with conditionsNotCorrect while App02 is still saving a UDS Dataset write, or
     * while App02 still acknowledges the previous reset: that stale acknowledgement
     * would otherwise be taken for the reception of the new request. */
    boWarmReset = boUdsWarmResetRequest(u16ServiceId, au8Data, u16DataLen);
    if ((boWarmReset == TRUE) && (eResponse == UDS_COM_PR)
        && ((boUdsDatasetWriteBusy() == TRUE) || (boDatasetAppWarmResetAllowed() != TRUE)))
    {
        eResponse = UDS_COM_CNC;
    }

    // Any later request in Run replaces the decision, e.g. after a stack-level NRC.
    // During shutdown, keep the accepted request despite TesterPresent traffic.
    if (m_boInitialized == TRUE)
    {
        m_boWarmResetRequested = ((boWarmReset == TRUE) && (eResponse == UDS_COM_PR)) ? TRUE : FALSE;
    }
    return eResponse;
}

/** @details Configure fail-closed manual mode during setup, then native AUTO_SA
 *  with MATCH Shutdown only after BRBL, CAN consistency, callbacks and keys pass.
 */
TVoid vUdsMngtInit(TVoid)
{
    ERetVal eResult;
    ERetVal eCallbacks;
    TUint8 u8Index;
    // AppInit may be recalled while another subsystem is still initializing.
    if (m_boInitialized == TRUE)
    {
        return;
    }

    // Disable custom security callbacks until the complete key table is available.
    // Initialize every diagnostic field before any early error return.
    m_boInitialized = TRUE;
    m_boReady = FALSE;
    // The soft reset keeps static RAM: never carry a reset request into a new cycle.
    m_boWarmResetRequested = FALSE;
    vClearKeys();
    gDb_tRamReturnValues.boIoDdiBrblExists = FALSE;
    gDb_tRamReturnValues.boUdsBrblReady = FALSE;
    gDb_tRamReturnValues.i16RetValBrblValidate = I16_MAX;
    gDb_tRamReturnValues.i16RetValBrblKeyRead = I16_MAX;
    gDb_tRamReturnValues.i16RetValUdsCallbacks = I16_MAX;
    gDb_tRamReturnValues.i16RetValSwitchToBootloader = I16_MAX;
    gDb_tRamReturnValues.u8CurrentLevelAccess = U8_MAX;
    gDb_tRamReturnValues.u8CurrentDiagSession = U8_MAX;

    // Keep the stack in manual mode until all security prerequisites succeed.
    // A failed guard registration must never result in enabling AUTO_SA.
    m_boAutoSwitch = FALSE;
    eCallbacks = ePtcUdsSetConditionFunction(UDS_IDX_PtcUds, eUdsAutoSwitchCondition);
    eResult = ePtcUdsConfigureBootloaderSwitch(UDS_BLSWITCH_MANUAL, FALSE, TRUE);
    // This PDT field records a mode configuration error or the subsequent CAN check.
    gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch = (TInt16)eResult;

    // DDI identity and BRBL validation are independent of the Dataset.
    /* Identity DIDs requiring direct BSP access are not qualified in this port. */
    eResult = ePtcUdsValidateBrbl();
    gDb_tRamReturnValues.i16RetValBrblValidate = (TInt16)eResult;
    if (eResult == R_OKAY)
    {
        // BRBL presence means validation succeeded, independently of key readiness.
        gDb_tRamReturnValues.boIoDdiBrblExists = TRUE;
        vReadBrblReleaseInfo();
    }

    // Use the effective IDs initialized from PDT, including the functional RX ID.
    if ((gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch == (TInt16)R_OKAY) &&
        (gDb_tRamReturnValues.boIoDdiBrblExists == TRUE))
    {
        // Compare branding values with all three effective PDT-derived CAN identifiers.
        eResult = ePtcUdsCheckBlConsistency(u32PtcUdsGetPhyRcvId(UDS_IDX_PtcUds),
            u32PtcUdsGetPhySndId(UDS_IDX_PtcUds), u32PtcUdsGetFuncRcvId(UDS_IDX_PtcUds));
        gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch = (TInt16)eResult;
    }
    // Install both SecurityAccess guards even after a partial registration failure.
    // They return SAD until the complete key table is available.
    eResult = ePtcUdsSetSeedFunction(UDS_IDX_PtcUds, eXtea64SeedFunction);
    if (eCallbacks == R_OKAY)
    {
        eCallbacks = eResult;
    }
    eResult = ePtcUdsSetKeyFunction(UDS_IDX_PtcUds, eXtea64KeyFunction);
    if (eCallbacks == R_OKAY)
    {
        eCallbacks = eResult;
    }
    // DDI and DST identification remain available when BRBL/security is unavailable.
    eResult = eRegisterReleaseDidCallbacks();
    if (eCallbacks == R_OKAY)
    {
        eCallbacks = eResult;
    }
    gDb_tRamReturnValues.i16RetValUdsCallbacks = (TInt16)eCallbacks;
    if ((eCallbacks != R_OKAY) || (gDb_tRamReturnValues.boIoDdiBrblExists != TRUE) ||
        (gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch != (TInt16)R_OKAY))
    {
        // Never load or enable secret-key processing after partial configuration.
        return;
    }
    // BMS_M uses nine 128-bit entries. Preserve the indexing and length.
    // Read keys only after validation, CAN consistency and callback registration.
    for (u8Index = 0U; u8Index < 9U; ++u8Index)
    {
        // Abort on the first unavailable key and erase every partial key below.
        eResult = ePtcUdsGetSecretKey(u8Index, m_aau32Keys[u8Index], (TUint8)sizeof(m_aau32Keys[0]));
        if (eResult != R_OKAY)
        {
            break;
        }
    }
    gDb_tRamReturnValues.i16RetValBrblKeyRead = (TInt16)eResult;
    if (eResult == R_OKAY)
    {
        // Delegate transition to native MATCH after accepted SecurityAccess.
        // TRUE requests the standard Shutdown phases; FALSE keeps UDS response
        // ownership in the application stack. No manual reset call is used.
        eResult = ePtcUdsConfigureBootloaderSwitch(UDS_BLSWITCH_AUTO_SA, FALSE, TRUE);
        gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch = (TInt16)eResult;
        if (eResult == R_OKAY)
        {
            m_boAutoSwitch = TRUE;
            // Publish readiness last so callbacks cannot observe partial setup.
            m_boReady = TRUE;
            gDb_tRamReturnValues.boUdsBrblReady = TRUE;
            // Native automatic transition has no application-level return code.
            gDb_tRamReturnValues.i16RetValSwitchToBootloader = (TInt16)R_NOACT;
        }
        else
        {
            vClearKeys();
        }
    }
    else
    {
        vClearKeys();
    }
}

/** @details Process diagnostic status and DTCs in the App01 cyclic phase. */
TVoid vUdsMngtRun(TVoid)
{
    const TBoolean boBrblValid = gDb_tRamReturnValues.boIoDdiBrblExists;
    // Vary successive seeds while preserving the inherited BMS_M algorithm.
    ++m_u8LifeByte;

    // Observe the actual diagnostic state without requesting a second reset.
    gDb_tRamReturnValues.u8CurrentLevelAccess = u8PtcUdsGetUnlockedSecurityLevel(UDS_IDX_PtcUds);
    gDb_tRamReturnValues.u8CurrentDiagSession = u8PtcUdsGetDiagnosticSession(UDS_IDX_PtcUds);

    // Feed all three independent causes before processing the generated block.
    // Use the generated block's cyclic processing to apply PDT DTC debounce.
    vBloErrSetInpBit(&gErr_tBrblUDSErr, DM_BRBL_INVALID, (boBrblValid != TRUE) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tBrblUDSErr, DM_BRBL_UDS_NOT_READY,
        ((boBrblValid == TRUE) && (m_boReady != TRUE)) ? TRUE : FALSE);
    vBloErrSetInpBit(&gErr_tBrblUDSErr, DM_BRBL_UDS_CONFIG,
        ((gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch != (TInt16)R_OKAY) ||
         (gDb_tRamReturnValues.i16RetValUdsCallbacks != (TInt16)R_OKAY)) ? TRUE : FALSE);
    (TVoid)eBloErr(&gErr_tBrblUDSErr);
}

/** @details Utilise l'etat prive atteint apres l'ensemble des controles BRBL et UDS. */
TBoolean boUdsMngtBrblReady(TVoid)
{
    return m_boReady;
}

/** @details Valeur conservee pendant tout le Shutdown, effacee au prochain AppInit. */
TBoolean boUdsMngtWarmResetRequested(TVoid)
{
    return m_boWarmResetRequested;
}

/** @details Revoke access before wiping private keys. */
TVoid vUdsMngtShutdown(TVoid)
{
    // Do not reconfigure the native switch during its pending Shutdown callback.
    m_boAutoSwitch = FALSE;
    m_boReady = FALSE;
    gDb_tRamReturnValues.boUdsBrblReady = FALSE;
    gDb_tRamReturnValues.boIoDdiBrblExists = FALSE;
    vClearKeys();
    m_boInitialized = FALSE;
}
#else
/** @details The PC profile can serve RO Dataset DIDs after local import. */
TVoid vUdsMngtInit(TVoid)
{
    // The simulator makes the release callbacks available without BRBL hardware.
    gDb_tRamReturnValues.i16RetValUdsCallbacks = (TInt16)eRegisterReleaseDidCallbacks();
}
/** @brief Skip hardware BRBL cyclic processing in PC simulation. */
TVoid vUdsMngtRun(TVoid) { }
/** @details En PC, les callbacks UDS prets modelisent le BRBL accepte. */
TBoolean boUdsMngtBrblReady(TVoid)
{
    return (gDb_tRamReturnValues.i16RetValUdsCallbacks == (TInt16)R_OKAY) ? TRUE : FALSE;
}

/** @details Le profil PC n'installe pas le callback de condition AUTO_SA. */
TBoolean boUdsMngtWarmResetRequested(TVoid)
{
    return FALSE;
}

/** @details Retire l'autorisation simulee a la fin du cycle applicatif. */
TVoid vUdsMngtShutdown(TVoid)
{
    gDb_tRamReturnValues.i16RetValUdsCallbacks = (TInt16)R_NOT_INITIALIZED;
}
#endif
