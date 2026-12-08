/**
 * @file UdsDatasetWrite.c
 * @brief Persist local Dataset writes and route remote writes to App02.
 * @details A local full-list store is confirmed before a positive diagnostic response.
 *          Remote requests use native MATCH IPC and never hold an App02 memory pointer.
 */

/* INCLUDES ======================================================================================== */
#include "UdsDatasetWrite.h"
#include "ReadHardwareInfo.h"
#include "UdsMngt.h"
#include "../../App02/Dataset/DatasetWriteMessage.h"
#include <Cfg_PtcUds.h>
#include <Dataset.h>
#include <App_Db_Acc.h>
#include <ItfBasOut.h>
#include <ItfCoreTask.h>
#include <string.h>

#include "../../DatasetWriteValidation.inc"

/* LOCAL DEFINES =================================================================================== */
//! Bound the diagnostic wait to 200 App01 cycles at the configured period of 10 ms.
enum { UDS_DATASET_MAX_WAIT_CALLS = 200, UDS_DATASET_WAIT_STATE = 1 };

/* LOCAL VARIABLE DEFINITIONS ====================================================================== */
//! Dedicated persistent buffer, naturally aligned as TUint64 and reserved until native release.
//! Accessed as a byte area by memcpy/memset and the native MATCH IPC API.
static TUint64 m_au64RemotePayload[DATASET_WRITE_PAYLOAD_BYTES / sizeof(TUint64)];
static TMessageHandle m_tMessage;
static TUint16 m_u16Did;
static TUint16 m_u16Elapsed;
static EUdsResponseCode m_eReply;
static TBoolean m_boOutstanding;
static TBoolean m_boReturned;
static TBoolean m_boActive;
static TBoolean m_boReplyReady;
static TBoolean m_boReplyNeedsRemoteRead;
static TBoolean m_boLocalStorePending;
static TBoolean m_boLocalRollbackOnly;
static EUdsResponseCode m_eLocalFailure;
static TDbLink m_tLocalLink;
static TUint8 m_u8LocalDimension;
static TUint8 m_au8LocalPrevious[DATASET_WRITE_MAX_ELEMENTS][DATASET_WRITE_ELEMENT_BYTES];
static TUint16 m_u16LocalRequest;

#if defined(COMPILER_SWITCH_TAR_HW) && defined(TTC2390_TEST_NVM_REFUSAL)
//! One-shot TRACE32 request for this DID. Zero means no injected failure.
volatile TUint16 g_u16TestNvRefusalDidApp01;
#endif

/* SOURCE CODE ===================================================================================== */

/**
 * @brief Identify a list whose Dataset identity is managed by this application.
 * @param[in] ptListRoot MATCH list root resolved from the local DID.
 * @return TRUE if the root is in the local Dataset mapping.
 * @pre Called in the App01 task with a valid generated database configuration.
 */
static TBoolean boUdsDatasetOwnsList(const TDbListRoot *ptListRoot)
{
    TUint16 u16Index;

    // Restrict the new persistence policy to lists managed by the Dataset.
    for (u16Index = 0U; u16Index < g_ctDatasetCfg.u16ListCount; ++u16Index)
    {
        if (g_ctDatasetCfg.pctLists[u16Index].ptList == ptListRoot)
        {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @brief Restore the saved RAM elements after a refused or failed local store.
 * @param[in] u16Count Number of previously captured elements to restore.
 * @return R_OKAY if all elements were restored; otherwise the first MATCH error.
 * @pre Called by App01 only when MATCH no longer owns the local list store.
 */
static ERetVal eUdsDatasetRestoreLocal(TUint16 u16Count)
{
    ERetVal eFirst = R_OKAY;
    TUint16 u16Index;

    // Restore every captured element even if one accessor reports a failure.
    for (u16Index = 0U; u16Index < u16Count; ++u16Index)
    {
        EVarTyp eType;
        TUint8 u8Bytes;
        ERetVal eResult;
        m_tLocalLink.u8VarArrIdx = (TUint8)u16Index;
        eResult = eDbListVarWriteCanFormat(DATA_INTEL, &m_tLocalLink,
            m_au8LocalPrevious[u16Index], &eType, &u8Bytes);
        if ((eFirst == R_OKAY) && (eResult != R_OKAY))
        {
            eFirst = eResult;
        }
    }
    if (eFirst != R_OKAY)
    {
        vDatasetAppInvalidate();
    }
    return eFirst;
}

/**
 * @brief Restore a rejected local write now or after another NvMem job completes.
 * @param[in] u16Did Identifier of the pending diagnostic request.
 * @param[in] u16Count Number of affected elements to restore.
 * @param[in] eFailure Negative response for the rejected write.
 * @return The failure response, general programming failure, or response pending.
 * @pre Called in the App01 task after the original elements were captured.
 */
static EUdsResponseCode eUdsDatasetAbortLocal(TUint16 u16Did, TUint16 u16Count,
    EUdsResponseCode eFailure)
{
    ERetVal eStore;
    TUint16 u16Request;

    // A competing accepted job may still be reading RAM; do not restore while it is active.
    if (eCoreNvmServerStatus(&eStore, &u16Request) != NVM_SERVER_STA_FREE)
    {
        m_u8LocalDimension = (TUint8)u16Count;
        m_eLocalFailure = eFailure;
        m_boLocalRollbackOnly = TRUE;
        m_boLocalStorePending = TRUE;
        m_u16Did = u16Did;
        m_u16Elapsed = 0U;
        m_boActive = TRUE;
        m_boReplyReady = FALSE;
        return UDS_COM_RCRRP;
    }
    // A rollback failure must not be reported as a normal range or busy refusal.
    eStore = eUdsDatasetRestoreLocal(u16Count);
    if (eStore != R_OKAY)
    {
        vPrint("ERR Dataset local rollback: %d", (int)eStore);
        return UDS_COM_GPF;
    }
    return eFailure;
}

/**
 * @brief Apply one local DID and request its complete Dataset list store.
 * @param[in] u16Did Identifier already resolved in the App01 database.
 * @param[in] u16DataLen Number of incoming UDS value bytes.
 * @param[in] au8Data Motorola-ordered UDS data, one complete variable or array.
 * @param[in] tLink Local list and variable indexes from MATCH lookup.
 * @param[in] u8Dimension Number of array elements, one for a scalar.
 * @param[in] u8Bytes Native width of one element, in bytes.
 * @param[in] u16AccessCode Generated PDT access permissions.
 * @retval UDS_COM_RCRRP The full-list store or a deferred rollback is pending.
 * @return An NRC if the request, write or store submission failed.
 * @pre Called in App01 with no other Dataset diagnostic transaction in progress.
 */
static EUdsResponseCode eUdsDatasetWriteLocal(TUint16 u16Did, TUint16 u16DataLen,
    const TUint8 au8Data[], TDbLink tLink, TUint8 u8Dimension, TUint8 u8Bytes, TUint16 u16AccessCode)
{
    const TDbList *pctList = &gDb_ctRoot.pctListTab[tLink.u8ListIdx];
    const EAccLevel eAccess = ePtcUdsGetAccessLevel(UDS_IDX_PtcUds);
    TUint16 u16Index;
    TUint16 u16Request;
    ERetVal eResult;
    ERetVal eServerResult;

    // The local callback must enforce the same PDT permission as the native COM-ID path.
    if (boCoreCheckVarPermission(VAR_ACCPERM_WRITE, eAccess, u16AccessCode) != TRUE)
    {
        return UDS_COM_SAD;
    }
    if ((au8Data == NULL) || (u8Dimension == 0U) || (u8Bytes == 0U)
        || (u8Bytes > DATASET_WRITE_ELEMENT_BYTES)
        || (u16DataLen != ((TUint16)u8Dimension * (TUint16)u8Bytes)))
    {
        return UDS_COM_IMLOIF;
    }
    // Refuse an already active NvMem job before changing any Dataset RAM.
    if (eCoreNvmServerStatus(&eServerResult, &u16Request) != NVM_SERVER_STA_FREE)
    {
        return UDS_COM_BRR;
    }
    if ((pctList->cptNvmVarTab == NULL) || (tLink.u8VarIdx >= pctList->u16VarMax))
    {
        return UDS_COM_ROOR;
    }
    eResult = eDatasetWriteCheckDomains(&g_ctDatasetCfg, pctList->cptNvmVarTab[tLink.u8VarIdx].vpVal,
        au8Data, u8Dimension, u8Bytes);
    if (eResult != R_OKAY)
    {
        return (eResult == R_RANGE) ? UDS_COM_ROOR : UDS_COM_GPF;
    }

    m_tLocalLink = tLink;
    m_u8LocalDimension = u8Dimension;
    // Capture all old elements before changing any, so an invalid array can be rolled back.
    for (u16Index = 0U; u16Index < u8Dimension; ++u16Index)
    {
        EVarTyp eType;
        TUint8 u8ReadBytes;
        m_tLocalLink.u8VarArrIdx = (TUint8)u16Index;
        // MATCH fills the native width; clear the unused bytes before any later rollback.
        (TVoid)memset(m_au8LocalPrevious[u16Index], 0, DATASET_WRITE_ELEMENT_BYTES);
        eResult = eDbListVarReadCanFormat(DATA_INTEL, &m_tLocalLink,
            m_au8LocalPrevious[u16Index], &eType, &u8ReadBytes);
        if ((eResult != R_OKAY) || (u8ReadBytes != u8Bytes))
        {
            return UDS_COM_GPF;
        }
    }

    // UDS sends each element in Motorola order; the MATCH accessor uses Intel order here.
    for (u16Index = 0U; u16Index < u8Dimension; ++u16Index)
    {
        TUint8 au8Value[DATASET_WRITE_ELEMENT_BYTES] = {0U};
        TUint8 u8Byte;
        TUint8 u8WrittenBytes;
        EVarTyp eType;
        for (u8Byte = 0U; u8Byte < u8Bytes; ++u8Byte)
        {
            au8Value[u8Byte] = au8Data[(u16Index * u8Bytes) + ((u8Bytes - 1U) - u8Byte)];
        }
        m_tLocalLink.u8VarArrIdx = (TUint8)u16Index;
        eResult = eDbListVarWriteCanFormat(DATA_INTEL, &m_tLocalLink, au8Value, &eType, &u8WrittenBytes);
        if ((eResult != R_OKAY) || (u8WrittenBytes != u8Bytes))
        {
            // Include the failing element because the accessor may have changed RAM.
            return eUdsDatasetAbortLocal(u16Did, u16Index + 1U,
                (eResult == R_RANGE) ? UDS_COM_ROOR : UDS_COM_GPF);
        }
    }

    // Store the whole list so the calibration and Dataset markers retain a list CRC.
#if defined(COMPILER_SWITCH_TAR_HW) && defined(TTC2390_TEST_NVM_REFUSAL)
    if ((u16Did != 0U) && (g_u16TestNvRefusalDidApp01 == u16Did))
    {
        g_u16TestNvRefusalDidApp01 = 0U;
        eResult = R_NV_STORE;
    }
    else
#endif
    {
        eResult = eCoreDbStoreList(pctList->ptListRoot);
    }
    if (eResult != R_OKAY)
    {
        return eUdsDatasetAbortLocal(u16Did, u8Dimension,
            (eResult == R_BUSY) ? UDS_COM_BRR : UDS_COM_GPF);
    }
    // The accepted request owns the RAM snapshot until the native server completes it.
    m_u16LocalRequest = u16CoreNvmServerReqNo();
    m_boLocalRollbackOnly = FALSE;
    m_boLocalStorePending = TRUE;
    m_u16Did = u16Did;
    m_u16Elapsed = 0U;
    m_boActive = TRUE;
    m_boReplyReady = FALSE;
    return UDS_COM_RCRRP;
}

/**
 * @brief Forward the complete Motorola-ordered value through native MATCH IPC.
 * @param[in] u16Did Remote DID.
 * @param[in] u16DataLen Validated byte count.
 * @param[in] au8Data Complete value, copied before handing the message to MATCH.
 * @param[in] eAccess Access authenticated by the App01 UDS stack.
 * @return Response pending or negative communication response.
 */
static EUdsResponseCode eUdsDatasetSend(TUint16 u16Did, TUint16 u16DataLen,
    const TUint8 au8Data[], EAccLevel eAccess)
{
    const TTaskHandle tApp02 = tCoreTaskHandleFromName("App02");
    const TUint64 u64Request = ((TUint64)DATASET_WRITE_REQUEST << DATASET_WRITE_TAG_SHIFT)
        | ((TUint64)eAccess << DATASET_WRITE_ACCESS_SHIFT)
        | ((TUint64)u16DataLen << DATASET_WRITE_LENGTH_SHIFT) | (TUint64)u16Did;
    ERetVal eResult;

    if (tApp02 == IPC_TASK_INVALID_HANDLE)
    {
        return UDS_COM_NRFSC;
    }

    // One outstanding request owns this dedicated buffer until native release.
    // Zero unused bytes so no previous diagnostic data can be exposed.
    (TVoid)memset(m_au64RemotePayload, 0, sizeof(m_au64RemotePayload));
    (TVoid)memcpy(m_au64RemotePayload, au8Data, u16DataLen);
    if (eCoreMsgCreate(&m_tMessage, m_au64RemotePayload,
        (TUint32)sizeof(m_au64RemotePayload), u64Request) != R_OKAY)
    {
        return UDS_COM_NRFSC;
    }

    // The QM receiver needs only read access, never writable App01 RAM.
    eResult = eCoreMsgSetAccess(m_tMessage, MSG_ACC_READ);
    if (eResult == R_OKAY)
    {
        eResult = eCoreMsgSend(m_tMessage, tApp02, TRUE);
    }
    if (eResult != R_OKAY)
    {
        // Creation succeeded but access setup or send failed: reclaim the local handle.
        // On transient release failure reserve the buffer and retry release in Run.
        eResult = eCoreMsgRelease(m_tMessage);
        if ((eResult != R_OKAY) && (eResult != R_PARAMETER))
        {
            m_boOutstanding = TRUE;
            m_boReturned = TRUE;
        }
        return UDS_COM_NRFSC;
    }

    m_u16Did = u16Did;
    m_u16Elapsed = 0U;
    m_boActive = TRUE;
    m_boOutstanding = TRUE;
    m_boReturned = FALSE;
    m_boReplyReady = FALSE;
    return UDS_COM_RCRRP;
}

/** @brief Check the owner result and, on remote success, the post-store diagnostic copy. */
static TBoolean boUdsDatasetHasFinalReply(TVoid)
{
    return ((m_boReplyReady == TRUE) && ((m_boReplyNeedsRemoteRead != TRUE)
        || ((m_boOutstanding != TRUE) && (boUdsDatasetReadPending(m_u16Did) != TRUE)))) ? TRUE : FALSE;
}

/** @details Keep local lookup precedence and bind each asynchronous reply to its original DID. */
EUdsResponseCode eUdsDatasetWriteDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16DataLen, const TUint8 au8Data[], TUint8 *pu8State)
{
    TDbLink tLocal;
    TUint8 u8Dimension;
    TUint8 u8ByteCount;
    TUint16 u16AccessCode;
    EVarTyp eType;
    EAccLevel eAccess;
    ERetVal eLocal;
    EUdsResponseCode eResponse;

    // This state belongs to the single generated App01 UDS instance.
    if ((cu8Instance != UDS_IDX_PtcUds) || (pu8State == NULL))
    {
        return UDS_COM_CNC;
    }
    if (*pu8State == UDS_DATASET_WAIT_STATE)
    {
        // A retransmitted callback can consume only the reply for its original DID.
        if ((m_boActive != TRUE) || (m_u16Did != u16Did))
        {
            return UDS_COM_RSE;
        }
        if (boUdsDatasetHasFinalReply() != TRUE)
        {
            return UDS_COM_RCRRP;
        }
        // The UDS stack can now finish the service. Transport cleanup remains independent.
        *pu8State = 0U;
        m_boActive = FALSE;
        m_boReplyNeedsRemoteRead = FALSE;
        return m_eReply;
    }

    // Unknown DIDs may be owned by App02; lookup errors must never be redirected.
    eLocal = eCoreDbFindComIdx(u16Did, &tLocal.u8ListIdx, &tLocal.u8VarIdx,
        &u8Dimension, &eType, &u16AccessCode, &u8ByteCount);
    if (eLocal == R_OKAY)
    {
        if (tLocal.u8ListIdx >= gDb_ctRoot.u8ListMax)
        {
            return UDS_COM_GPF;
        }
        // Preserve the MATCH COM-ID path for all non-Dataset local lists.
        if (boUdsDatasetOwnsList(gDb_ctRoot.pctListTab[tLocal.u8ListIdx].ptListRoot) != TRUE)
        {
            return UDS_COM_SFNS;
        }
        // A Dataset list without native CRC cannot meet the full-list persistence contract.
        if (gDb_ctRoot.pctListTab[tLocal.u8ListIdx].boNvmCrc != TRUE)
        {
            return UDS_COM_GPF;
        }
        if ((boUdsMngtBrblReady() != TRUE) || (boDatasetAppReady() != TRUE))
        {
            return UDS_COM_CNC;
        }
        // Do not change any list while a previous diagnostic store still owns its RAM.
        if ((m_boOutstanding == TRUE) || (m_boActive == TRUE) || (m_boLocalStorePending == TRUE))
        {
            return UDS_COM_BRR;
        }
        tLocal.u8VarArrIdx = 0U;
        eResponse = eUdsDatasetWriteLocal(u16Did, u16DataLen, au8Data, tLocal,
            u8Dimension, u8ByteCount, u16AccessCode);
        if (eResponse == UDS_COM_RCRRP)
        {
            *pu8State = UDS_DATASET_WAIT_STATE;
        }
        return eResponse;
    }
    if (eLocal != R_EMPTY)
    {
        return UDS_COM_GPF;
    }
    // A complete typed remote value must fit into the configured UDS request.
    if ((u16DataLen == 0U) || (u16DataLen > DATASET_WRITE_MAX_VALUE_BYTES) || (au8Data == NULL))
    {
        return UDS_COM_IMLOIF;
    }
    // Keep diagnostic writes disabled until the BRBL and both Dataset blocks have been accepted.
    if ((boUdsMngtBrblReady() != TRUE) || (boDatasetAppReady() != TRUE))
    {
        return UDS_COM_CNC;
    }

    // An abandoned request may still occupy the IPC slot until App02 returns the handle.
    if ((m_boOutstanding == TRUE) || (m_boActive == TRUE) || (m_boLocalStorePending == TRUE))
    {
        return UDS_COM_BRR;
    }
    // Forward a single PDT level. The ECU-wide levels would grant broader database access.
    eAccess = ePtcUdsGetAccessLevel(cu8Instance);
    if ((eAccess < ACC_DEVELOPMENT) || (eAccess > ACC_CUSTOMER))
    {
        return UDS_COM_SAD;
    }
    // Mark the callback as pending only for a request actually handed to MATCH.
    eResponse = eUdsDatasetSend(u16Did, u16DataLen, au8Data, eAccess);
    if (eResponse == UDS_COM_RCRRP)
    {
        *pu8State = UDS_DATASET_WAIT_STATE;
    }
    return eResponse;
}

/** @details Confirm local NvMem completion and collect remote IPC without blocking the task. */
TVoid vUdsDatasetWriteRun(TVoid)
{
    if (m_boLocalStorePending == TRUE)
    {
        ERetVal eStore;
        TUint16 u16Request;
        const ENvmServerSta eServer = eCoreNvmServerStatus(&eStore, &u16Request);
        if ((eServer != NVM_SERVER_STA_FREE) && (m_boLocalRollbackOnly != TRUE)
            && (u16Request != m_u16LocalRequest))
        {
            // A different job replaced the store result. Restore once the server is free.
            vPrint("ERR Dataset local store: %d (request %u, expected %u)",
                (int)eStore, (unsigned int)u16Request, (unsigned int)m_u16LocalRequest);
            m_eLocalFailure = UDS_COM_GPF;
            m_boLocalRollbackOnly = TRUE;
        }
        // Never restore RAM while any server request could still be reading a list.
        if ((eServer == NVM_SERVER_STA_FREE)
            && ((m_boLocalRollbackOnly == TRUE) || (u16Request != m_u16LocalRequest) || (eStore != R_BUSY)))
        {
            // Only the matching completed request can authorize a positive UDS reply.
            if ((m_boLocalRollbackOnly != TRUE) && (u16Request == m_u16LocalRequest) && (eStore == R_OKAY))
            {
                if ((m_boActive == TRUE) && (m_boReplyReady == FALSE))
                {
                    m_eReply = UDS_COM_PR;
                    m_boReplyReady = TRUE;
                }
            }
            else
            {
                // A failed or ambiguous result is negative even if RAM rollback also fails.
                const ERetVal eRestore = eUdsDatasetRestoreLocal(m_u8LocalDimension);
                if (m_boLocalRollbackOnly != TRUE)
                {
                    vPrint("ERR Dataset local store: %d (request %u, expected %u)",
                        (int)eStore, (unsigned int)u16Request, (unsigned int)m_u16LocalRequest);
                }
                if (eRestore != R_OKAY)
                {
                    vPrint("ERR Dataset local rollback: %d", (int)eRestore);
                }
                if ((m_boActive == TRUE) && (m_boReplyReady == FALSE))
                {
                    m_eReply = ((m_boLocalRollbackOnly == TRUE) && (eRestore == R_OKAY))
                        ? m_eLocalFailure : UDS_COM_GPF;
                    m_boReplyReady = TRUE;
                }
            }
            m_boLocalRollbackOnly = FALSE;
            m_boLocalStorePending = FALSE;
        }
    }
    // Collect ownership once. The native API rejects polling a response already collected.
    if ((m_boOutstanding == TRUE) && (m_boReturned == FALSE))
    {
        const ERetVal eResult = eCoreMsgGetResponse(m_tMessage, FALSE);
        if (eResult == R_OKAY)
        {
            TUint64 u64Reply;
            // Discard the result of an abandoned or timed-out request while releasing its handle.
            m_boReturned = TRUE;
            if ((m_boActive == TRUE) && (m_boReplyReady == FALSE))
            {
                // A failed or foreign reply can never acknowledge an NvMem save.
                m_eReply = UDS_COM_NRFSC;
                if ((eCoreMsgGetMetadata(m_tMessage, &u64Reply) == R_OKAY)
                    && ((u64Reply >> DATASET_WRITE_TAG_SHIFT) == DATASET_WRITE_REPLY))
                {
                    m_eReply = (EUdsResponseCode)(u64Reply & DATASET_WRITE_BYTE_MASK);
                }
                if (m_eReply == UDS_COM_PR)
                {
                    // Copy the owner list after the confirmed store and IPC release.
                    vUdsDatasetReadReset();
                    m_boReplyNeedsRemoteRead = TRUE;
                }
                m_boReplyReady = TRUE;
            }
        }
        else if (eResult == R_PARAMETER)
        {
            // The native handle is already invalid. Allow a new request after reporting the failure.
            m_boOutstanding = FALSE;
            m_eReply = UDS_COM_NRFSC;
            m_boReplyReady = TRUE;
        }
    }
    // If release fails transiently, retry release without calling GetResponse again.
    if (m_boReturned == TRUE)
    {
        const ERetVal eResult = eCoreMsgRelease(m_tMessage);
        if ((eResult == R_OKAY) || (eResult == R_PARAMETER))
        {
            m_boReturned = FALSE;
            m_boOutstanding = FALSE;
        }
    }
    if (m_boActive == TRUE)
    {
        // Retain a completed reply for one more window so the UDS stack can collect its final status.
        ++m_u16Elapsed;
        if (m_u16Elapsed >= (2U * UDS_DATASET_MAX_WAIT_CALLS))
        {
            m_boActive = FALSE;
            m_boReplyNeedsRemoteRead = FALSE;
        }
        else if ((m_u16Elapsed >= UDS_DATASET_MAX_WAIT_CALLS) && (boUdsDatasetHasFinalReply() != TRUE))
        {
            // End the diagnostic wait. The owner retains any confirmed NvMem store.
            m_eReply = UDS_COM_NRFSC;
            m_boReplyReady = TRUE;
            m_boReplyNeedsRemoteRead = FALSE;
        }
    }
}

/** @details Abandon the UDS response but wait for local store or rollback before MATCH shutdown. */
ERetVal eUdsDatasetWriteShutdown(TVoid)
{
    // Never release a handle still owned by App02. Poll it again after restarting if needed.
    m_boActive = FALSE;
    m_boReplyNeedsRemoteRead = FALSE;
    vUdsDatasetWriteRun();
    return (m_boLocalStorePending == TRUE) ? R_BUSY : R_OKAY;
}

/** @details Include local store/rollback and an App02 message still owned by MATCH. */
TBoolean boUdsDatasetWriteBusy(TVoid)
{
    return ((m_boOutstanding == TRUE) || (m_boLocalStorePending == TRUE)) ? TRUE : FALSE;
}

/** @details Defer business use during local rollback while retaining the published Dataset state. */
TBoolean boUdsDatasetWriteAllowsCalibrationUse(TVoid)
{
    return ((boDatasetAppReady() == TRUE) && (m_boLocalRollbackOnly != TRUE)) ? TRUE : FALSE;
}
