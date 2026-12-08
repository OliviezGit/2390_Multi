/* App01 diagnostic-only view of the native MATCH DB synchronization copies.
 * Included once by ReadHardwareInfo.c; no new native build rule or cross-core
 * pointer. Neither the snapshots nor their validity feed the Dataset safety gate.
 */
#include <App_Db_Acc.h>
#include "UdsDatasetWrite.h"

#define REMOTE_READ_LISTS 2U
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
    const TVoid *pcvValue;
} TRemoteDatasetRead;

#define REMOTE_READ(did, access, list, value) \
    { (did), (access), (list), (TUint16)sizeof(value), &(value) }
static const TRemoteDatasetRead m_catRemoteRead[] =
{
#include "RemoteDatasetReadMap.inc"
};
#undef REMOTE_READ
#define REMOTE_READ_COUNT (sizeof(m_catRemoteRead) / sizeof(m_catRemoteRead[0]))

static TDatasetSync m_atRemoteReadSync[REMOTE_READ_LISTS];
static TUint8 m_au8RemoteReadAge[REMOTE_READ_LISTS];
static TBoolean m_aboRemoteReadValid[REMOTE_READ_LISTS];
static TUint8 m_au8RemoteReadSnapshot[REMOTE_READ_COUNT][4];
static TUint8 m_u8RemoteReadNext;

/** Invalidate diagnostic snapshots, including any pre-write sync completion. */
TVoid vUdsDatasetReadReset(TVoid)
{
    TUint8 u8List;
    m_atRemoteReadSync[0].pvList = &gDbSync_tNvParamGeneral_2;
    m_atRemoteReadSync[1].pvList = &gDbSync_tNvParamGeneral_2_2;
    for (u8List = 0U; u8List < REMOTE_READ_LISTS; ++u8List)
    {
        m_atRemoteReadSync[u8List].boRequested = FALSE;
        m_atRemoteReadSync[u8List].u8UpdateCount = 0U;
        m_au8RemoteReadAge[u8List] = REMOTE_READ_EXPIRE;
        m_aboRemoteReadValid[u8List] = FALSE;
    }
    m_u8RemoteReadNext = 0U;
}

/** Serialize only a statically bounded local scalar, in UDS Motorola order.
 * Read its native object representation using a same-width unsigned object.
 * This preserves signed/enum bits; no address or length comes from App02.
 */
static TBoolean boRemoteReadEncode(const TRemoteDatasetRead *pctItem, TUint8 au8Output[4])
{
    TUint32 u32Value;
    TUint16 u16Value;
    TUint8 u8Value;
    TUint16 u16Index;
    switch (pctItem->u16Size)
    {
        case 1U:
            (TVoid)memcpy(&u8Value, pctItem->pcvValue, sizeof(u8Value));
            u32Value = (TUint32)u8Value;
            break;
        case 2U:
            (TVoid)memcpy(&u16Value, pctItem->pcvValue, sizeof(u16Value));
            u32Value = (TUint32)u16Value;
            break;
        case 4U:
            (TVoid)memcpy(&u32Value, pctItem->pcvValue, sizeof(u32Value));
            break;
        default:
            return FALSE;
    }
    for (u16Index = 0U; u16Index < pctItem->u16Size; ++u16Index)
    {
        au8Output[(pctItem->u16Size - 1U) - u16Index] = (TUint8)u32Value;
        u32Value >>= 8U;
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
