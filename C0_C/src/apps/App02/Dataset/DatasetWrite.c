/**
 * @file DatasetWrite.c
 * @brief Apply an authorized remote calibration write in the App02 owner task.
 * @details MATCH transfers the request and its response. The addressed parameter list
 *          is saved through the native NvMem server with its CRC and Dataset identity.
 */

/* INCLUDES ======================================================================================== */
#include "DatasetWrite.h"
#include "DatasetWriteMessage.h"
#include <Dataset.h>
#include <ItfCoreTask.h>
#include <ItfPtcUds.h>

/* LOCAL VARIABLE DEFINITIONS ===================================================================== */
#if defined(COMPILER_SWITCH_TAR_HW) && defined(TTC2390_TEST_NVM_REFUSAL)
//! One-shot TRACE32 request for this DID. Zero means no injected failure.
volatile TUint16 g_u16TestNvRefusalDidApp02;
#endif

static TMessageHandle m_tMessage;
static TUint64 m_u64Request;
static TBoolean m_boQueued;
static TBoolean m_boStoring;
static TBoolean m_boReplyPending;
static TBoolean m_boShuttingDown;
static EUdsResponseCode m_eReply;
static TDbLink m_tDbLink;
static TUint8 m_u8PreviousValue;
static TUint16 m_u16NvRequest;

/* SOURCE CODE ===================================================================================== */

/**
 * @brief Return a finished IPC message from the receiver to its originator.
 * @pre Called by App02 with an incoming message still owned by this task.
 * @note Retain the handle after a transport error so the cyclic function can retry release.
 */
static TVoid vDatasetWriteReply(TVoid)
{
    const TUint64 u64Reply = ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)m_eReply;
    ERetVal eResult = eCoreMsgSetMetaData(m_tMessage, u64Reply);

    // A reply is usable by App01 only once MATCH has returned ownership of the handle.
    if (eResult == R_OKAY)
    {
        eResult = eCoreMsgRelease(m_tMessage);
    }
    m_boReplyPending = ((eResult == R_OKAY) || (eResult == R_PARAMETER)) ? FALSE : TRUE;
}

/**
 * @brief Queue a request from the App01 task using native message ownership.
 * @param[in] tMessage Native zero-payload IPC message received by App02.
 * @pre MATCH dispatches this callback in the recipient task.
 */
static TVoid vDatasetWriteReceive(TMessageHandle tMessage)
{
    TTaskHandle tSender;
    TUint64 u64Request;
    // Resolve the generated task name through MATCH. A missing task cannot authenticate a sender.
    const TTaskHandle tApp01 = tCoreTaskHandleFromName("App01");

    // Validate the sender and request tag before interpreting diagnostic access metadata.
    if ((tApp01 != IPC_TASK_INVALID_HANDLE) && (eCoreMsgGetSender(tMessage, &tSender) == R_OKAY)
        && (tSender == tApp01) && (eCoreMsgGetMetadata(tMessage, &u64Request) == R_OKAY)
        && ((u64Request >> DATASET_WRITE_TAG_SHIFT) == DATASET_WRITE_REQUEST))
    {
        if ((m_boShuttingDown == TRUE) || (boDatasetAppReady() != TRUE))
        {
            // Complete immediately when Run cannot accept this request, including the last Shutdown cycle.
            (TVoid)eCoreMsgSetMetaData(tMessage,
                ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)UDS_COM_CNC);
        }
        else if ((m_boQueued == FALSE) && (m_boStoring == FALSE) && (m_boReplyPending == FALSE))
        {
            // Defer all database changes to AppRun or complete with CNC in Shutdown.
            // Keep the entire metadata and its native ownership together until Run consumes them.
            m_tMessage = tMessage;
            m_u64Request = u64Request;
            m_boQueued = TRUE;
            return;
        }
        else
        {
            // Return an extra message without occupying the pending slot.
            (TVoid)eCoreMsgSetMetaData(tMessage,
                ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)UDS_COM_BRR);
        }
    }
    // Release every message that was not accepted into the pending slot.
    (TVoid)eCoreMsgRelease(tMessage);
}

/** @details AppSafetyInit opens admission for this cycle and installs the receiver for the owner task. */
TVoid vDatasetWriteInit(TVoid)
{
    // MATCH owns the transport and invokes this receiver in App02.
    m_boShuttingDown = FALSE;
    (TVoid)eCoreMsgRegisterRcvCallback(vDatasetWriteReceive, FALSE);
}

/**
 * @brief Restore the App02 RAM value when the native full-list store failed.
 * @pre The former value was captured from the same authorized scalar U8 variable.
 * @return Immediate MATCH write status.
 */
static ERetVal eDatasetWriteRestore(TVoid)
{
    TUint8 au8Previous[4] = {m_u8PreviousValue, 0U, 0U, 0U};
    EVarTyp eType;
    TUint8 u8ByteCount;

    // Use the same DB accessor as the forward write and keep the Dataset markers intact.
    const ERetVal eRestore = eDbListVarWriteCanFormat(
        DATA_INTEL, &m_tDbLink, au8Previous, &eType, &u8ByteCount);
    if (eRestore != R_OKAY)
    {
        vDatasetAppInvalidate();
    }
    return eRestore;
}

/**
 * @brief Check whether an addressable MATCH list belongs to the local Dataset.
 * @param[in] pctList List resolved by the local MATCH database.
 * @return TRUE if it matches one of the configured owner lists.
 */
static TBoolean boDatasetWriteOwnsList(const TDbListRoot *pctList)
{
    TUint16 u16Index;

    // Keep diagnostic writes inside the lists whose DST identity is tracked by this owner.
    for (u16Index = 0U; u16Index < g_ctDatasetCfg.u16ListCount; ++u16Index)
    {
        if (g_ctDatasetCfg.pctLists[u16Index].ptList == pctList)
        {
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * @brief Resolve one scalar U8 in a local Dataset list and submit the addressed list store.
 * @pre The current request is dequeued in AppRun after updating the Dataset gate.
 * @retval UDS_COM_RCRRP MATCH accepted the list store. Wait for its completion status.
 * @return A negative diagnostic response when the requested write cannot be started.
 */
static EUdsResponseCode eDatasetWriteStart(TVoid)
{
    // The DID occupies the low 16 bits of the IPC request.
    const TUint16 u16Did = (TUint16)m_u64Request;
    const TUint8 u8Access = (TUint8)((m_u64Request >> DATASET_WRITE_ACCESS_SHIFT) & DATASET_WRITE_BYTE_MASK);
    TUint8 au8New[4] = {(TUint8)(m_u64Request >> DATASET_WRITE_VALUE_SHIFT), 0U, 0U, 0U};
    TUint8 au8Previous[4];
    TUint8 u8Dim;
    TUint8 u8ByteCount;
    TUint16 u16AccessCode;
    EVarTyp eType;
    ERetVal eResult;

    // Recheck the gate because it may have closed between native receipt and AppRun.
    if ((m_boShuttingDown == TRUE) || (boDatasetAppReady() != TRUE))
    {
        return UDS_COM_CNC;
    }

    // Only the owner resolves the DID and inspects the generated access mask.
    // The destination is derived from the DID. Accept only a local Dataset list,
    // with list CRC enabled and one addressable byte. This also excludes the U32 markers.
    m_tDbLink.u8VarArrIdx = 0U;
    if ((eCoreDbFindComIdx(u16Did, &m_tDbLink.u8ListIdx, &m_tDbLink.u8VarIdx,
             &u8Dim, &eType, &u16AccessCode, &u8ByteCount) != R_OKAY)
        || (m_tDbLink.u8ListIdx >= gDb_ctRoot.u8ListMax)
        || (boDatasetWriteOwnsList(gDb_ctRoot.pctListTab[m_tDbLink.u8ListIdx].ptListRoot) != TRUE)
        || (gDb_ctRoot.pctListTab[m_tDbLink.u8ListIdx].boNvmCrc != TRUE)
        || (u8Dim != 1U) || (eType != TUINT8) || (u8ByteCount != 1U))
    {
        // Only scalar calibration values are writable through this endpoint.
        return UDS_COM_ROOR;
    }
    // Apply the generated access mask for the original diagnostic session level.
    if ((u8Access < (TUint8)ACC_DEVELOPMENT) || (u8Access > (TUint8)ACC_CUSTOMER)
        || (boCoreCheckVarPermission(VAR_ACCPERM_WRITE, (EAccLevel)u8Access, u16AccessCode) != TRUE))
    {
        return UDS_COM_SAD;
    }

    // Capture the former value before using the MATCH accessor, which enforces the PDT range.
    if (eDbListVarReadCanFormat(DATA_INTEL, &m_tDbLink, au8Previous, &eType, &u8ByteCount) != R_OKAY)
    {
        return UDS_COM_GPF;
    }
    // Both accessors operate on the owner RAM list. Preserve the old byte for rollback.
    eResult = eDbListVarWriteCanFormat(DATA_INTEL, &m_tDbLink, au8New, &eType, &u8ByteCount);
    m_u8PreviousValue = au8Previous[0];
    if (eResult != R_OKAY)
    {
        // Keep a rejected write out of the RAM list, including any accessor side effects.
        return (eDatasetWriteRestore() == R_OKAY && eResult == R_RANGE) ? UDS_COM_ROOR : UDS_COM_GPF;
    }

    // Persist the list actually addressed by this DID so the value and markers share its native CRC.
#if defined(COMPILER_SWITCH_TAR_HW) && defined(TTC2390_TEST_NVM_REFUSAL)
    if ((u16Did != 0U) && (g_u16TestNvRefusalDidApp02 == u16Did))
    {
        g_u16TestNvRefusalDidApp02 = 0U;
        eResult = R_NV_STORE;
    }
    else
#endif
    {
        eResult = eCoreDbStoreList(gDb_ctRoot.pctListTab[m_tDbLink.u8ListIdx].ptListRoot);
    }
    if (eResult == R_OKAY)
    {
        // Capture the number immediately after acceptance, while it refers to this list store.
        m_u16NvRequest = u16CoreNvmServerReqNo();
        return UDS_COM_RCRRP;
    }

    // A refused submission must not expose the requested value to App02 business code.
    return (eDatasetWriteRestore() == R_OKAY && eResult == R_BUSY) ? UDS_COM_BRR : UDS_COM_GPF;
}

/** @details Run only in the owner task. Return a positive response for the matching completed store. */
TVoid vDatasetWriteRun(TVoid)
{
    if (m_boStoring == TRUE)
    {
        ERetVal eStore;
        TUint16 u16Request;
        const ENvmServerSta eServer = eCoreNvmServerStatus(&eStore, &u16Request);

        // A running store with this number still owns the RAM update until the server finishes.
        if ((u16Request == m_u16NvRequest) && (eStore == R_BUSY))
        {
            return;
        }
        // Only a successful completion of the original request proves that the list was saved.
        if ((u16Request == m_u16NvRequest) && (eServer == NVM_SERVER_STA_FREE) && (eStore == R_OKAY))
        {
            m_eReply = UDS_COM_PR;
        }
        else
        {
            // Restore the prior RAM byte on failure. An ambiguous store result stays negative.
            (TVoid)eDatasetWriteRestore();
            m_eReply = UDS_COM_GPF;
        }
        m_boStoring = FALSE;
        m_boReplyPending = TRUE;
    }
    if (m_boQueued == TRUE)
    {
        // A pending store keeps the IPC handle with App02 until the matching result is known.
        m_boQueued = FALSE;
        m_eReply = eDatasetWriteStart();
        m_boStoring = (m_eReply == UDS_COM_RCRRP) ? TRUE : FALSE;
        m_boReplyPending = (m_boStoring == FALSE) ? TRUE : FALSE;
    }
    // A communication retry must re-send the result without issuing another NvMem store.
    if (m_boReplyPending == TRUE)
    {
        vDatasetWriteReply();
    }
}

/** @details Close admission, then give MATCH time to finish a store that has already started. */
ERetVal eDatasetWriteShutdown(TVoid)
{
    // Requests received during shutdown get a negative response. Do not start a new store.
    m_boShuttingDown = TRUE;
    vDatasetWriteRun();
    return (m_boStoring == TRUE) ? R_BUSY : R_OKAY;
}
