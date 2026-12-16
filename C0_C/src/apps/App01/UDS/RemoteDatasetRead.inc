/**
 * @file RemoteDatasetRead.inc
 * @brief Read App02 calibration through native MATCH DB synchronization copies.
 * @details Included by ReadHardwareInfo.c in App01. The generated map contains only
 *          lists visible to App01 through PDT and does not publish Dataset authorization.
 */
#include <App_Db_Acc.h>
#include "UdsDatasetWrite.h"

#include "RemoteDatasetReadMap.inc"

#if REMOTE_READ_LISTS > 0U
/* 10 ms App01 period: try a refresh after 50 ms, expire after 200 ms.
 * These are diagnostic freshness bounds, not safety timing requirements.
 */
#define REMOTE_READ_REFRESH 5U
#define REMOTE_READ_EXPIRE 20U

typedef struct
{
    TUint16 u16Did;
    TUint16 u16Access;
    TUint8 u8List;
    TUint16 u16Size;
    TUint16 u16ElementSize;
    const TVoid *pcvValue;
} TRemoteDatasetRead;

#define REMOTE_READ(did, access, list, value) \
    { (did), (access), (list), (TUint16)sizeof(value), (TUint16)sizeof(value), &(value) }
// The generator emits the capacity only when the map contains native arrays.
#ifdef REMOTE_READ_MAX_BYTES
#define REMOTE_READ_ARRAY(did, access, list, value, count) \
    { (did), (access), (list), (TUint16)((sizeof(value) / sizeof((value)[0]) == (count)) ? sizeof(value) : 0U), (TUint16)sizeof((value)[0]), &(value)[0] }
#endif
static const TRemoteDatasetRead m_catRemoteRead[] =
{
    REMOTE_READ_FIELDS
};
#undef REMOTE_READ
#ifdef REMOTE_READ_MAX_BYTES
#undef REMOTE_READ_ARRAY
#else
#define REMOTE_READ_MAX_BYTES 4U
#endif
#define REMOTE_READ_COUNT (sizeof(m_catRemoteRead) / sizeof(m_catRemoteRead[0]))

#define REMOTE_LIST(list) &(list)
static TVoid * const m_capvRemoteReadLists[REMOTE_READ_LISTS] =
{
    REMOTE_READ_ROOTS
};
#undef REMOTE_LIST

static TDatasetSync m_atRemoteReadSync[REMOTE_READ_LISTS];
static TUint8 m_au8RemoteReadAge[REMOTE_READ_LISTS];
static TBoolean m_aboRemoteReadValid[REMOTE_READ_LISTS];
static TUint8 m_au8RemoteReadSnapshot[REMOTE_READ_COUNT][REMOTE_READ_MAX_BYTES];
static TUint8 m_u8RemoteReadNext;

/** Invalidate diagnostic snapshots, including any pre-write sync completion. */
TVoid vUdsDatasetReadReset(TVoid)
{
    TUint8 u8List;
    for (u8List = 0U; u8List < REMOTE_READ_LISTS; ++u8List)
    {
        // Each list root points to the native local synchronization copy.
        m_atRemoteReadSync[u8List].pvList = m_capvRemoteReadLists[u8List];
        m_atRemoteReadSync[u8List].boRequested = FALSE;
        m_atRemoteReadSync[u8List].u8UpdateCount = 0U;
        m_au8RemoteReadAge[u8List] = REMOTE_READ_EXPIRE;
        m_aboRemoteReadValid[u8List] = FALSE;
    }
    m_u8RemoteReadNext = 0U;
}

/** @brief Serialize one native scalar or array into a bounded diagnostic snapshot.
 * @param[in] pctItem Static descriptor of a local synchronized field.
 * @param[out] au8Output Snapshot buffer of REMOTE_READ_MAX_BYTES bytes.
 * @retval TRUE All elements encoded in Motorola order.
 * @retval FALSE Invalid native size or snapshot capacity; caller invalidates list.
 * @pre Called only after native list synchronization completes in App01 Run.
 * @details Preserve integer, enum and float bit patterns; reverse the byte order
 *          per element, not across the whole array. No remote address is used.
 */
static TBoolean boRemoteReadEncode(const TRemoteDatasetRead *pctItem, TUint8 au8Output[REMOTE_READ_MAX_BYTES])
{
    TUint32 u32Value;
    TUint16 u16Value;
    TUint8 u8Value;
    TUint16 u16Offset;
    TUint16 u16Index;
    const TUint8 *pcu8Value = (const TUint8 *)pctItem->pcvValue;

    // Reject invalid descriptors before touching the destination snapshot.
    if (((pctItem->u16ElementSize != 1U) && (pctItem->u16ElementSize != 2U) &&
         (pctItem->u16ElementSize != 4U)) || (pctItem->u16Size == 0U) ||
        (pctItem->u16Size > REMOTE_READ_MAX_BYTES) ||
        ((pctItem->u16Size % pctItem->u16ElementSize) != 0U))
    {
        return FALSE;
    }
    for (u16Offset = 0U; u16Offset < pctItem->u16Size; u16Offset += pctItem->u16ElementSize)
    {
        // Copy to a same-width unsigned object: no numeric float conversion,
        // unaligned typed access or dependency on the enum compiler ABI.
        switch (pctItem->u16ElementSize)
        {
            case 1U:
                (TVoid)memcpy(&u8Value, &pcu8Value[u16Offset], sizeof(u8Value));
                u32Value = (TUint32)u8Value;
                break;
            case 2U:
                (TVoid)memcpy(&u16Value, &pcu8Value[u16Offset], sizeof(u16Value));
                u32Value = (TUint32)u16Value;
                break;
            default:
                (TVoid)memcpy(&u32Value, &pcu8Value[u16Offset], sizeof(u32Value));
                break;
        }
        // Each element has its own Motorola representation in array order.
        for (u16Index = 0U; u16Index < pctItem->u16ElementSize; ++u16Index)
        {
            au8Output[u16Offset + (pctItem->u16ElementSize - 1U) - u16Index] = (TUint8)u32Value;
            u32Value >>= 8U;
        }
    }
    return TRUE;
}

/** One non-blocking native synchronization step per App01 Run cycle.
 * Call AFTER mandatory Dataset synchronization and BEFORE collecting remote
 * write replies. Never use a copy requested before an outstanding write.
 */
TVoid vUdsDatasetReadRun(TVoid)
{
    TUint8 u8List;
    TUint16 u16Index;
    ERetVal eResult;
    if ((boDatasetAppReady() != TRUE) || (boUdsDatasetWriteBusy() == TRUE))
    {
        vUdsDatasetReadReset();
        return;
    }
    for (u8List = 0U; u8List < REMOTE_READ_LISTS; ++u8List)
    {
        if (m_au8RemoteReadAge[u8List] < REMOTE_READ_EXPIRE)
        {
            ++m_au8RemoteReadAge[u8List];
        }
        if (m_au8RemoteReadAge[u8List] >= REMOTE_READ_EXPIRE)
        {
            m_aboRemoteReadValid[u8List] = FALSE;
        }
    }
    u8List = m_u8RemoteReadNext;
    m_u8RemoteReadNext = (TUint8)((u8List + 1U) % REMOTE_READ_LISTS);
    if ((m_au8RemoteReadAge[u8List] < REMOTE_READ_REFRESH) &&
        (m_atRemoteReadSync[u8List].boRequested != TRUE))
    {
        return;
    }
    eResult = eDatasetSync(&m_atRemoteReadSync[u8List]);
    if (eResult == R_OKAY)
    {
        /* The native request is finished. Capture only declared fields in
         * private App01 storage before requesting another synchronization. */
        m_aboRemoteReadValid[u8List] = FALSE;
        for (u16Index = 0U; u16Index < REMOTE_READ_COUNT; ++u16Index)
        {
            if ((m_catRemoteRead[u16Index].u8List == u8List) &&
                (boRemoteReadEncode(&m_catRemoteRead[u16Index], m_au8RemoteReadSnapshot[u16Index]) != TRUE))
            {
                return;
            }
        }
        m_au8RemoteReadAge[u8List] = 0U;
        m_aboRemoteReadValid[u8List] = TRUE;
    }
    else if (eResult != R_BUSY)
    {
        m_aboRemoteReadValid[u8List] = FALSE;
    }
}

/** @brief Resolve a DID in the diagnostic read map. */
static TUint16 u16RemoteReadIndex(TUint16 u16Did)
{
    TUint16 u16Index;
    for (u16Index = 0U; u16Index < REMOTE_READ_COUNT; ++u16Index)
    {
        if (m_catRemoteRead[u16Index].u16Did == u16Did)
        {
            break;
        }
    }
    return u16Index;
}

/** @brief Check the read gate for a list declared in the diagnostic map. */
static TBoolean boRemoteReadAvailable(TUint8 u8List)
{
    return ((boDatasetAppReady() == TRUE) && (boUdsDatasetWriteBusy() != TRUE)
        && (m_aboRemoteReadValid[u8List] == TRUE)) ? TRUE : FALSE;
}

/** @details Only DIDs served from a diagnostic snapshot require this synchronization. */
TBoolean boUdsDatasetReadPending(TUint16 u16Did)
{
    const TUint16 u16Index = u16RemoteReadIndex(u16Did);
    return ((u16Index < REMOTE_READ_COUNT) && (boRemoteReadAvailable(m_catRemoteRead[u16Index].u8List) != TRUE))
        ? TRUE : FALSE;
}

/** Return a diagnostic snapshot only. Local MATCH lookup keeps precedence. */
static EUdsResponseCode eReadRemoteDatasetDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16MaxLen, TUint8 au8Data[], TUint16 *pu16DataSize)
{
    TUint16 u16Index;
    const TRemoteDatasetRead *pctItem;
    TDbLink tLocal;
    TUint8 u8Dimension;
    TUint8 u8Bytes;
    TUint16 u16Access;
    EVarTyp eType;
    EAccLevel eAccess;
    ERetVal eLocal;
    if ((cu8Instance != UDS_IDX_PtcUds) || (au8Data == NULL) || (pu16DataSize == NULL))
    {
        return UDS_COM_CNC;
    }
    *pu16DataSize = 0U;
    u16Index = u16RemoteReadIndex(u16Did);
    if (u16Index >= REMOTE_READ_COUNT)
    {
        return UDS_COM_SFNS;
    }
    pctItem = &m_catRemoteRead[u16Index];
    eLocal = eCoreDbFindComIdx(u16Did, &tLocal.u8ListIdx, &tLocal.u8VarIdx,
        &u8Dimension, &eType, &u16Access, &u8Bytes);
    if (eLocal == R_OKAY)
    {
        return UDS_COM_SFNS;
    }
    if (eLocal != R_EMPTY)
    {
        return UDS_COM_GPF;
    }
    eAccess = ePtcUdsGetAccessLevel(cu8Instance);
    if ((eAccess < ACC_DEVELOPMENT) || (eAccess > ACC_CUSTOMER) ||
        (boCoreCheckVarPermission(VAR_ACCPERM_READ, eAccess, pctItem->u16Access) != TRUE))
    {
        return UDS_COM_SAD;
    }
    if (boRemoteReadAvailable(pctItem->u8List) != TRUE)
    {
        return UDS_COM_CNC;
    }
    if (pctItem->u16Size > u16MaxLen)
    {
        return UDS_COM_RTL;
    }
    (TVoid)memcpy(au8Data, m_au8RemoteReadSnapshot[u16Index], pctItem->u16Size);
    *pu16DataSize = pctItem->u16Size;
    return UDS_COM_PR;
}

#else
/** @details There are no PDT App02 calibration copies to invalidate. */
TVoid vUdsDatasetReadReset(TVoid)
{
}

/** @details There are no PDT App02 calibration copies to refresh. */
TVoid vUdsDatasetReadRun(TVoid)
{
}

/** @details No DID is served by an App02 diagnostic snapshot in this configuration. */
TBoolean boUdsDatasetReadPending(TUint16 u16Did)
{
    (TVoid)u16Did;
    return FALSE;
}

/**
 * @brief Delegate unhandled DIDs to the native UDS callback chain.
 * @param[in] cu8Instance UDS instance, unused with an empty map.
 * @param[in] u16Did Requested DID.
 * @param[in] u16MaxLen Response capacity in bytes.
 * @param[out] au8Data Response buffer, untouched.
 * @param[out] pu16DataSize Response size, untouched.
 * @retval UDS_COM_SFNS The project has no remote reads.
 */
static EUdsResponseCode eReadRemoteDatasetDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16MaxLen, TUint8 au8Data[], TUint16 *pu16DataSize)
{
    (TVoid)cu8Instance;
    (TVoid)u16Did;
    (TVoid)u16MaxLen;
    (TVoid)au8Data;
    (TVoid)pu16DataSize;
    return UDS_COM_SFNS;
}
#endif /* REMOTE_READ_LISTS > 0U */
