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
#include <string.h>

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
static TUint8 m_au8RequestData[DATASET_WRITE_MAX_VALUE_BYTES];
static TUint8 m_au8Previous[DATASET_WRITE_MAX_ELEMENTS][DATASET_WRITE_ELEMENT_BYTES];
static TUint16 m_u16RestoreCount;
static TUint8 m_u8ElementBytes;
static TBoolean m_boRollbackOnly;
static EUdsResponseCode m_eDeferredFailure;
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
 * @param[in] tMessage Native typed IPC message received by App02.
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
            // Keep the metadata and handle together until Run copies the read-only payload.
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
 * @brief Copy the exact read-only payload before touching owner RAM.
 * @pre Message is still owned by App02 and length checked against the DID.
 * @return R_OKAY only after releasing the native data mapping.
 */
static ERetVal eDatasetWriteCopyData(TUint16 u16Length)
{
    TUint32 u32Size = 0U;
    ERetVal eResult = R_UNKNOWN;
    const TUint8 *pcu8Data;

    if (eCoreMsgGetDataAccess(m_tMessage) != MSG_ACC_READ)
    {
        return R_PARAMETER;
    }
    pcu8Data = (const TUint8 *)pvCoreMsgGetData(m_tMessage, &u32Size, &eResult);
    if ((eResult != R_OKAY) || (pcu8Data == NULL))
    {
        return R_PARAMETER;
    }
    // Never retain an App01 pointer or read beyond the fixed message area.
    if (u32Size == DATASET_WRITE_PAYLOAD_BYTES)
    {
        (TVoid)memcpy(m_au8RequestData, pcu8Data, u16Length);
    }
    eResult = eCoreMsgRelDataAccess(m_tMessage);
    if ((eResult != R_OKAY) || (u32Size != DATASET_WRITE_PAYLOAD_BYTES))
    {
        return R_PARAMETER;
    }
    return R_OKAY;
}

/**
 * @brief Restore all affected RAM elements using the native typed accessor.
 * @pre Previous values captured from the same DID and NvMem server free.
 * @return First restoration error, or R_OKAY.
 */
static ERetVal eDatasetWriteRestore(TVoid)
{
    ERetVal eFirst = R_OKAY;
    TUint16 u16Index;

    for (u16Index = 0U; u16Index < m_u16RestoreCount; ++u16Index)
    {
        EVarTyp eType;
        TUint8 u8ByteCount = 0U;
        ERetVal eResult;
        m_tDbLink.u8VarArrIdx = (TUint8)u16Index;
        eResult = eDbListVarWriteCanFormat(DATA_INTEL, &m_tDbLink,
            m_au8Previous[u16Index], &eType, &u8ByteCount);
        if ((eResult == R_OKAY) && (u8ByteCount != m_u8ElementBytes))
        {
            eResult = R_PARAMETER;
        }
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

/** @brief Abort a partial write or refused store without racing an active native NvMem job. */
static EUdsResponseCode eDatasetWriteAbort(TUint16 u16Count, EUdsResponseCode eFailure)
{
    ERetVal eResult;
    TUint16 u16Request;
    m_u16RestoreCount = u16Count;
    if (eCoreNvmServerStatus(&eResult, &u16Request) != NVM_SERVER_STA_FREE)
    {
        m_boRollbackOnly = TRUE;
        m_eDeferredFailure = eFailure;
        return UDS_COM_RCRRP;
    }
    return (eDatasetWriteRestore() == R_OKAY) ? eFailure : UDS_COM_GPF;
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

/** @brief Compare a Motorola-ordered value with the native-width bits of the DST enum members. */
static TBoolean boDatasetWriteEnumContains(const TDatasetValueCfg *pctValue,
    const TUint8 *pcu8Data, TUint8 u8ByteCount)
{
    const TUint32 u32Mask = (TUint32)0xFFFFFFFFUL >> (8U * (DATASET_WRITE_ELEMENT_BYTES - u8ByteCount));
    TUint32 u32Word = 0U;
    TUint16 u16Member;
    TUint8 u8Byte;

    for (u8Byte = 0U; u8Byte < u8ByteCount; ++u8Byte)
    {
        u32Word = (u32Word << 8U) | (TUint32)pcu8Data[u8Byte];
    }
    for (u16Member = 0U; u16Member < pctValue->u16AllowedCount; ++u16Member)
    {
        if ((pctValue->pcu32Allowed[u16Member] & u32Mask) == u32Word)
        {
            return TRUE;
        }
    }
    return FALSE;
}

/** @brief Check the generated enum domains before writing any element of the DID. */
static ERetVal eDatasetWriteCheckDomains(const TVoid *pcvParameter, TUint8 u8Dim, TUint8 u8ByteCount)
{
    const TDatasetBlockCfg *pctFormat = &g_ctDatasetCfg.tFormat;
    TUint16 u16Slot = 0U;
    TUint16 u16Element;

    // The generated mapping stores a slot per element, starting at the native DB address.
    while ((u16Slot < pctFormat->u16Count) && (g_ctDatasetCfg.cppvParameters[u16Slot] != pcvParameter))
    {
        ++u16Slot;
    }
    if (u16Slot == pctFormat->u16Count)
    {
        return R_OKAY;
    }
    if (((TUint32)u16Slot + (TUint32)u8Dim) > (TUint32)pctFormat->u16Count)
    {
        return R_CONFIG;
    }
    for (u16Element = 0U; u16Element < u8Dim; ++u16Element)
    {
        const TDatasetValueCfg *pctValue = &pctFormat->pctValues[u16Slot + u16Element];
        if (pctValue->u16AllowedCount != 0U)
        {
            if ((pctValue->pcu32Allowed == NULL) || (pctValue->u32NativeSize != (TUint32)u8ByteCount))
            {
                return R_CONFIG;
            }
            if (boDatasetWriteEnumContains(pctValue, &m_au8RequestData[u16Element * u8ByteCount], u8ByteCount) != TRUE)
            {
                return R_RANGE;
            }
        }
    }
    return R_OKAY;
}

/**
 * @brief Resolve a complete typed DID in an App02 Dataset list and submit its native list store.
 * @pre Request dequeued in AppRun after updating the Dataset gate.
 * @retval UDS_COM_RCRRP Native list store or deferred rollback pending.
 * @return Negative diagnostic response when the write cannot be started.
 */
static EUdsResponseCode eDatasetWriteStart(TVoid)
{
    const TUint16 u16Did = (TUint16)m_u64Request;
    const TUint16 u16Length = (TUint16)((m_u64Request >> DATASET_WRITE_LENGTH_SHIFT) & DATASET_WRITE_BYTE_MASK);
    const TUint8 u8Access = (TUint8)((m_u64Request >> DATASET_WRITE_ACCESS_SHIFT) & DATASET_WRITE_BYTE_MASK);
    const TDbList *pctList;
    TUint8 u8Dim;
    TUint8 u8ByteCount;
    TUint16 u16AccessCode;
    TUint16 u16Index;
    TUint16 u16Request;
    EVarTyp eType;
    ERetVal eResult;
    ERetVal eServerResult;

    if ((m_boShuttingDown == TRUE) || (boDatasetAppReady() != TRUE))
    {
        return UDS_COM_CNC;
    }
    // Only the owner resolves the DID, native type, width, dimension and PDT access mask.
    m_tDbLink.u8VarArrIdx = 0U;
    if ((eCoreDbFindComIdx(u16Did, &m_tDbLink.u8ListIdx, &m_tDbLink.u8VarIdx,
             &u8Dim, &eType, &u16AccessCode, &u8ByteCount) != R_OKAY)
        || (m_tDbLink.u8ListIdx >= gDb_ctRoot.u8ListMax))
    {
        return UDS_COM_ROOR;
    }
    pctList = &gDb_ctRoot.pctListTab[m_tDbLink.u8ListIdx];
    if ((boDatasetWriteOwnsList(pctList->ptListRoot) != TRUE) || (pctList->boNvmCrc != TRUE)
        || (pctList->cptNvmVarTab == NULL) || (m_tDbLink.u8VarIdx >= pctList->u16VarMax))
    {
        return UDS_COM_ROOR;
    }
    // Preserve native permissions, including read-only Dataset identity markers.
    if ((u8Access < (TUint8)ACC_DEVELOPMENT) || (u8Access > (TUint8)ACC_CUSTOMER)
        || (boCoreCheckVarPermission(VAR_ACCPERM_WRITE, (EAccLevel)u8Access, u16AccessCode) != TRUE))
    {
        return UDS_COM_SAD;
    }
    if ((u8Dim == 0U) || (u8ByteCount == 0U) || (u8ByteCount > DATASET_WRITE_ELEMENT_BYTES)
        || (u16Length == 0U) || (u16Length > DATASET_WRITE_MAX_VALUE_BYTES)
        || (u16Length != ((TUint16)u8Dim * (TUint16)u8ByteCount)))
    {
        return UDS_COM_IMLOIF;
    }
    if (eCoreNvmServerStatus(&eServerResult, &u16Request) != NVM_SERVER_STA_FREE)
    {
        return UDS_COM_BRR;
    }
    if (eDatasetWriteCopyData(u16Length) != R_OKAY)
    {
        return UDS_COM_NRFSC;
    }
    eResult = eDatasetWriteCheckDomains(pctList->cptNvmVarTab[m_tDbLink.u8VarIdx].vpVal, u8Dim, u8ByteCount);
    if (eResult != R_OKAY)
    {
        return (eResult == R_RANGE) ? UDS_COM_ROOR : UDS_COM_GPF;
    }

    m_u8ElementBytes = u8ByteCount;
    m_u16RestoreCount = u8Dim;
    m_boRollbackOnly = FALSE;
    // Capture every previous element before modifying the first one.
    for (u16Index = 0U; u16Index < u8Dim; ++u16Index)
    {
        TUint8 u8ReadBytes = 0U;
        m_tDbLink.u8VarArrIdx = (TUint8)u16Index;
        (TVoid)memset(m_au8Previous[u16Index], 0, DATASET_WRITE_ELEMENT_BYTES);
        eResult = eDbListVarReadCanFormat(DATA_INTEL, &m_tDbLink,
            m_au8Previous[u16Index], &eType, &u8ReadBytes);
        if ((eResult != R_OKAY) || (u8ReadBytes != u8ByteCount))
        {
            return UDS_COM_GPF;
        }
    }
    // Convert each element from Motorola UDS order to Intel MATCH accessor order.
    // The accessor enforces the native type and range after the enum-domain check.
    for (u16Index = 0U; u16Index < u8Dim; ++u16Index)
    {
        TUint8 au8Value[DATASET_WRITE_ELEMENT_BYTES] = {0U};
        TUint8 u8Byte;
        TUint8 u8WrittenBytes = 0U;
        for (u8Byte = 0U; u8Byte < u8ByteCount; ++u8Byte)
        {
            au8Value[u8Byte] = m_au8RequestData[(u16Index * u8ByteCount) + ((u8ByteCount - 1U) - u8Byte)];
        }
        m_tDbLink.u8VarArrIdx = (TUint8)u16Index;
        eResult = eDbListVarWriteCanFormat(DATA_INTEL, &m_tDbLink, au8Value, &eType, &u8WrittenBytes);
        if ((eResult != R_OKAY) || (u8WrittenBytes != u8ByteCount))
        {
            // Include the failing element: the accessor can have modified RAM before returning an error.
            return eDatasetWriteAbort(u16Index + 1U,
                (eResult == R_RANGE) ? UDS_COM_ROOR : UDS_COM_GPF);
        }
    }

    // Save the complete addressed list, retaining the native CRC and Dataset identity.
#if defined(COMPILER_SWITCH_TAR_HW) && defined(TTC2390_TEST_NVM_REFUSAL)
    if ((u16Did != 0U) && (g_u16TestNvRefusalDidApp02 == u16Did))
    {
        g_u16TestNvRefusalDidApp02 = 0U;
        eResult = R_NV_STORE;
    }
    else
#endif
    {
        eResult = eCoreDbStoreList(pctList->ptListRoot);
    }
    if (eResult != R_OKAY)
    {
        return eDatasetWriteAbort(u8Dim, (eResult == R_BUSY) ? UDS_COM_BRR : UDS_COM_GPF);
    }
    m_u16NvRequest = u16CoreNvmServerReqNo();
    return UDS_COM_RCRRP;
}

/** @details Run only in the owner task. Return a positive response for the matching completed store. */
TVoid vDatasetWriteRun(TVoid)
{
    if (m_boStoring == TRUE)
    {
        ERetVal eStore;
        TUint16 u16Request;
        const ENvmServerSta eServer = eCoreNvmServerStatus(&eStore, &u16Request);

        // Never restore while any native job can still read the list RAM.
        if (eServer != NVM_SERVER_STA_FREE)
        {
            if ((m_boRollbackOnly != TRUE) && (u16Request != m_u16NvRequest))
            {
                // A different job replaced the store result. Restore once the server is free.
                m_boRollbackOnly = TRUE;
                m_eDeferredFailure = UDS_COM_GPF;
            }
            return;
        }
        if ((m_boRollbackOnly != TRUE) && (u16Request == m_u16NvRequest) && (eStore == R_BUSY))
        {
            return;
        }
        // A matching completed store alone can acknowledge the diagnostic write.
        if ((m_boRollbackOnly != TRUE) && (u16Request == m_u16NvRequest) && (eStore == R_OKAY))
        {
            m_eReply = UDS_COM_PR;
        }
        else
        {
            const ERetVal eRestore = eDatasetWriteRestore();
            m_eReply = ((m_boRollbackOnly == TRUE) && (eRestore == R_OKAY))
                ? m_eDeferredFailure : UDS_COM_GPF;
        }
        m_boRollbackOnly = FALSE;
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

/** @details Defer business use during rollback without revoking the published Dataset state. */
TBoolean boDatasetWriteAllowsCalibrationUse(TVoid)
{
    return ((boDatasetAppReady() == TRUE) && (m_boRollbackOnly != TRUE)) ? TRUE : FALSE;
}

/** @details Close admission, then give MATCH time to finish a store that has already started. */
ERetVal eDatasetWriteShutdown(TVoid)
{
    // Requests received during shutdown get a negative response. Do not start a new store.
    m_boShuttingDown = TRUE;
    vDatasetWriteRun();
    return (m_boStoring == TRUE) ? R_BUSY : R_OKAY;
}
