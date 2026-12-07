/**
 * @file ManageSwitchToBootloader.c
 * @brief Authorization policy for native MATCH AUTO_SA bootloader transition.
 * @details No application reset, direct bootloader switch or bypass of SecurityAccess.
 *          Also classifies ECUReset softReset requests; the reset itself stays in UdsMngt.
 */
#include "ManageSwitchToBootloader.h"


/** @details Retain the five programming levels of the BMS_M manual policy. */
TBoolean boUdsProgrammingLevelAllowed(TUint8 u8Level)
{
    return ((u8Level == 5U) || (u8Level == 7U) || (u8Level == 9U) ||
            (u8Level == 11U) || (u8Level == 13U)) ? TRUE : FALSE;
}

/** @details Reject unready or low-level programming requests before the stack
 *  can send a positive SecurityAccess response. Authentication remains native.
 */
EUdsResponseCode eUdsBootloaderRequestCondition(TBoolean boReady, TUint8 u8Session,
    TUint16 u16ServiceId, const TUint8 *pcu8Data, TUint16 u16DataLen)
{
    TUint8 u8SubFunction;
    TUint16 u16PayloadLen = u16DataLen;

    // Fail closed on session changes if the default automatic mode could still
    // be active or the complete BRBL setup has failed.
    if (u16ServiceId == UDS_SID_DIAGNOSTIC_SESSION_CONTROL)
    {
        return (boReady == TRUE) ? UDS_COM_PR : UDS_COM_CNC;
    }
    if (u16ServiceId != UDS_SID_SECURITY_ACCESS)
    {
        // Release DIDs remain readable independently of BRBL availability.
        return UDS_COM_PR;
    }
    if (boReady != TRUE)
    {
        return UDS_COM_SAD;
    }
    if (u8Session != UDS_LEV_DS_PRGS)
    {
        // Preserve configured Dealer/Production access outside programming.
        return UDS_COM_PR;
    }

    // Only the standard seed/key request lengths are used by this BRBL profile.
    // Accept either service payload or complete request; reject unknown lengths.
    if ((pcu8Data == NULL) || (u16PayloadLen == 0U))
    {
        return UDS_COM_IMLOIF;
    }
    if (((u16PayloadLen == 2U) || (u16PayloadLen == 10U)) &&
        (pcu8Data[0] == (TUint8)UDS_SID_SECURITY_ACCESS))
    {
        ++pcu8Data;
        --u16PayloadLen;
    }
    u8SubFunction = pcu8Data[0];
    if (((u16PayloadLen != 1U) || ((u8SubFunction & 1U) == 0U)) &&
        ((u16PayloadLen != 9U) || ((u8SubFunction & 1U) != 0U)))
    {
        return UDS_COM_IMLOIF;
    }

    // An even send-key value belongs to the preceding odd request-seed level.
    // The full whitelist is checked before either request reaches the stack.
    return (boUdsProgrammingLevelAllowed((TUint8)((u8SubFunction & 1U) != 0U ?
        u8SubFunction : (u8SubFunction - 1U))) == TRUE) ? UDS_COM_PR : UDS_COM_SAD;
}

/** @details Accept the one-byte service payload or the complete two-byte request,
 *  as for $27, because the callback layout is not specified by the PtcUds contract.
 */
TBoolean boUdsWarmResetRequest(TUint16 u16ServiceId, const TUint8 *pcu8Data,
    TUint16 u16DataLen)
{
    TUint16 u16PayloadLen = u16DataLen;

    // Only ECUReset with readable data can select the softReset subfunction.
    if ((u16ServiceId != UDS_SID_ECU_RESET) || (pcu8Data == NULL))
    {
        return FALSE;
    }
    // Skip a leading SID so that both stack payload conventions are classified alike.
    if ((u16PayloadLen == 2U) && (pcu8Data[0] == (TUint8)UDS_SID_ECU_RESET))
    {
        ++pcu8Data;
        --u16PayloadLen;
    }

    // $11 $83 is the same softReset with the positive response suppressed.
    return ((u16PayloadLen == 1U) &&
        ((pcu8Data[0] & 0x7FU) == (TUint8)UDS_LEV_ER_SW_RESET)) ? TRUE : FALSE;
}
