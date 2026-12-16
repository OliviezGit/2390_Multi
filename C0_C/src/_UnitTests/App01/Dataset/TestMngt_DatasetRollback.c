/**
 * @file TestMngt_DatasetRollback.c
 * @brief Inject NvMem and RAM restoration errors into the real TTC2390 diagnostic paths on PC.
 */

#include "TestMngt_DatasetRollback.h"

#if defined(COMPILER_SWITCH_TAR_PC) && defined(TTC2390_DATASET_ROLLBACK_TESTS)
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#if defined(OWNER_APP01)
#include "src/apps/App01/Dataset/DatasetApp.c"
#include "src/apps/App01/UDS/UdsDatasetWrite.c"
#include "src/apps/App01/UDS/RemoteDatasetRead.inc"
#define PUBLISHED gDb_tRamSharedParameters
#define TEST_SIGNED_ENUM_DID 0x0004U
#define TEST_UNSIGNED_ENUM_DID 0x000AU
#define CALIBRATION_USE_ALLOWED() boUdsDatasetWriteAllowsCalibrationUse()
TBoolean boUdsMngtWarmResetRequested(TVoid) { return FALSE; }
TBoolean boUdsMngtBrblReady(TVoid) { return TRUE; }
EAccLevel ePtcUdsGetAccessLevel(TUint8 u8Instance) { (void)u8Instance; return ACC_DEVELOPMENT; }
TVoid vPrint(const TChar *pcchText, ...) { (void)pcchText; }
TAppCfg gApp_tCfg; //!< The App01 fixture executes on the native App01 partition, CPU0.
TDbRamDatasetStatusApp02 gDbSync_tRamDatasetStatusApp02;

/**
 * @brief Verify that only the configured TTC2390 application CPUs lock a Dataset block.
 * @pre Runs in the standalone App01 PC fixture with no retained trap.
 */
static TVoid vTestTrapPeerPartition(TVoid)
{
    TDatasetTrapRecord tRecord = {0};

    // The same C4/T6 DIE on the unused CPU1 must not block App02 on TTC2390.
    tRecord.u8Type = 4U;
    tRecord.u8TtcTrap = DATASET_TRAP_TTC_C4_T6_DIE;
    tRecord.u8Core = 1U;
    vDatasetAppTrapApply(R_OKAY, &tRecord);
    CU_ASSERT_EQUAL(m_u8TrapLock, 0U);

    // CPU2 owns App02 and must inhibit the peer block only.
    tRecord.u8Core = 2U;
    vDatasetAppTrapApply(R_OKAY, &tRecord);
    CU_ASSERT_EQUAL(m_u8TrapLock, DATASET_TRAP_LOCK_FDS1);
    vDatasetTrapPublish();
    CU_ASSERT_EQUAL(gDb_tRamEcuDiagnostic.au8EcuTrapInfo[4], 2U);
}

TDbNvParamGeneral_2 gDbSync_tNvParamGeneral_2;
TDbNvParamGeneral_2_2 gDbSync_tNvParamGeneral_2_2;
static TBoolean aboRemoteCopyReady[REMOTE_READ_LISTS];
TBloErr gErr_tDST_InvalidApp01Err;
TBloErr gErr_tDST_Bank1_InvalidApp02Err;
TBloErr gErr_tDST_Bank2_InvalidApp02Err;
TBloErr gErr_tSYS_TrapApp01Err;
ERetVal eBloErr(TBloErr *ptBlock) { (void)ptBlock; return R_OKAY; }
TVoid vBloErrSetInpBit(TBloErr *ptBlock, TUint8 u8Bit, TBoolean boSet)
{
    (void)ptBlock;
    (void)u8Bit;
    (void)boSet;
}
#elif defined(OWNER_APP02)
#include "src/apps/App02/Dataset/DatasetApp.c"
#include "src/apps/App02/Dataset/DatasetWrite.c"
#define PUBLISHED gDb_tRamDatasetStatusApp02
#define TEST_SIGNED_ENUM_DID 0x0017U
#define TEST_UNSIGNED_ENUM_DID 0x001AU
#define CALIBRATION_USE_ALLOWED() boDatasetWriteAllowsCalibrationUse()
TDbRamSharedParameters gDbSync_tRamSharedParameters;
TVoid vCoreShutDownByCommand(TVoid) {}
#else
#error Select App01 or App02 for the PC Dataset rollback suite.
#endif

static TUint16 u16TestDid = 0x1234U;
static const TDbListRoot *pctTestStoreList;
static ERetVal eStoreRequest = R_OKAY;
static ERetVal eStoreResult = R_OKAY;
static TUint16 u16ResultRequest = 17U;
static unsigned uStores;
static TBoolean boFailWrite;
static EUdsResponseCode eRemoteReply;
static TUint8 u8RamValue = 30U;
static unsigned uWrites;
static TUint8 au8TestPayload[DATASET_WRITE_PAYLOAD_BYTES];
static TUint32 u32TestPayloadSize = DATASET_WRITE_PAYLOAD_BYTES;
static EMsgDataAreaAccess eTestPayloadAccess = MSG_ACC_READ;
static TBoolean boIpcTest;
static TBoolean boRemoteLookup;
static TBoolean boIpcReplyReady;
static TBoolean boTestPayloadMapped;
static TBoolean boCompetingStore;
static TTaskHandle tTestSender = 1U;
static TUint64 u64TestMetadata;
static TUint8 *pu8CreatedPayload;
static unsigned uIpcCreates;
static unsigned uIpcSends;
static unsigned uIpcReleases;
static unsigned uIpcAccessSets;

enum
{
    STORE_SUCCEEDED,
    STORE_BUSY_ROLLBACK_SUCCEEDED,
    STORE_FAILED_ROLLBACK_FAILED,
    STORE_BUSY_ROLLBACK_FAILED,
    STORE_RESULT_AMBIGUOUS,
    RAM_WRITE_FAILED_ROLLBACK_FAILED,
    STORE_FAILED_ROLLBACK_SUCCEEDED
};
static unsigned uLoads;
static TBoolean boFailRestore;
static TUint8 u8TestWidth = 1U;
static TUint8 u8TestDimension = 1U;
static EVarTyp eTestType = TUINT8;
static TBoolean boTypedTest;
static TBoolean boRejectTypedElement;
static TBoolean boPermission = TRUE;
static TUint8 aau8TypedRam[3][4];

ERetVal eDbListVarWriteCanFormat(ECanFormat eFormat, const TDbLink *pctDb,
    TUint8 au8Data[4], EVarTyp *peType, TUint8 *pu8Size)
{
    (void)eFormat;
    ++uWrites;
    if (boTypedTest == TRUE)
    {
        TUint8 u8Byte;
        assert(pctDb->u8VarArrIdx < u8TestDimension);
        for (u8Byte = 0U; u8Byte < u8TestWidth; ++u8Byte)
        {
            aau8TypedRam[pctDb->u8VarArrIdx][u8Byte] = au8Data[u8Byte];
        }
        *peType = eTestType;
        *pu8Size = u8TestWidth;
        // Model a range error with a RAM side effect on the second array element.
        if ((boRejectTypedElement == TRUE) && (pctDb->u8VarArrIdx == 1U) && (au8Data[0] == 0xEEU))
        {
            return R_RANGE;
        }
        return R_OKAY;
    }
    if (((au8Data[0] == 20U) && (boFailRestore == TRUE)) ||
        ((au8Data[0] == 30U) && (boFailWrite == TRUE)))
    {
        return R_RANGE;
    }
    u8RamValue = au8Data[0];
    *peType = TUINT8;
    *pu8Size = 1U;
    return R_OKAY;
}


ERetVal eCoreDbFindComIdx(TUint16 u16Did, TUint8 *pu8ListIdx, TUint8 *pu8VarIdx,
    TUint8 *pu8VarDim, EVarTyp *peType, TUint16 *pu16Access, TUint8 *pu8Size)
{
    if (boRemoteLookup == TRUE)
    {
        return R_EMPTY;
    }
    *pu8ListIdx = 0U;
    *pu8VarDim = u8TestDimension;
    *peType = eTestType;
    *pu16Access = 0U;
    *pu8Size = u8TestWidth;
    // Keep the synthetic array cases and resolve enum tests against the generated PDT tables.
    if (u16Did != 0x1234U)
    {
        TUint8 u8List;
        for (u8List = 0U; u8List < gDb_ctRoot.u8ListMax; ++u8List)
        {
            const TDbList *pctList = &gDb_ctRoot.pctListTab[u8List];
            TUint16 u16Var;
            if (pctList->cptNvmVarTab == NULL)
            {
                continue;
            }
            for (u16Var = 0U; u16Var < pctList->u16VarMax; ++u16Var)
            {
                const TDbVarInf *pctInfo = pctList->cptNvmVarTab[u16Var].cptInf;
                if (pctInfo->u16ComId == u16Did)
                {
                    *pu8ListIdx = u8List;
                    *pu8VarIdx = (TUint8)u16Var;
                    *pu8VarDim = pctInfo->u8FctVarDim;
                    *peType = pctInfo->eType;
                    *pu16Access = pctInfo->u16AccCode;
                    pctTestStoreList = pctList->ptListRoot;
                    return R_OKAY;
                }
            }
        }
        return R_EMPTY;
    }
    *pu8VarIdx = 2U; // First ordinary parameter after the two markers in both lists.
    pctTestStoreList = gDb_ctRoot.pctListTab[0].ptListRoot;
    return R_OKAY;
}

TBoolean boCoreCheckVarPermission(EVarRwPerm ePerm, EAccLevel eAccess, TUint16 u16Access)
{
    (void)eAccess;
    (void)u16Access;
    assert((ePerm == VAR_ACCPERM_WRITE) || (ePerm == VAR_ACCPERM_READ));
    return boPermission;
}

ERetVal eDbListVarReadCanFormat(ECanFormat eFormat, const TDbLink *pctDb,
    TUint8 au8Data[4], EVarTyp *peType, TUint8 *pu8Size)
{
    (void)eFormat;
    if (boTypedTest == TRUE)
    {
        TUint8 u8Byte;
        assert(pctDb->u8VarArrIdx < u8TestDimension);
        for (u8Byte = 0U; u8Byte < u8TestWidth; ++u8Byte)
        {
            au8Data[u8Byte] = aau8TypedRam[pctDb->u8VarArrIdx][u8Byte];
        }
        *peType = eTestType;
        *pu8Size = u8TestWidth;
        return R_OKAY;
    }
    au8Data[0] = u8RamValue;
    *peType = TUINT8;
    *pu8Size = 1U;
    return R_OKAY;
}

ERetVal eCoreDbStoreList(TDbListRoot *ptRoot)
{
    assert((ptRoot != NULL) && (ptRoot == pctTestStoreList));
    ++uStores;
    if (boCompetingStore == TRUE)
    {
        eStoreResult = R_BUSY;
        u16ResultRequest = 18U;
    }
    return eStoreRequest;
}

TUint16 u16CoreNvmServerReqNo(TVoid) { return 17U; }

ENvmServerSta eCoreNvmServerStatus(ERetVal *peResult, TUint16 *pu16Request)
{
    *peResult = eStoreResult;
    *pu16Request = u16ResultRequest;
    return (eStoreResult == R_BUSY) ? NVM_SERVER_STA_DB_LIST_STORE : NVM_SERVER_STA_FREE;
}

ERetVal eCoreMsgSetMetaData(TMessageHandle tMessage, TUint64 u64Meta)
{
    (void)tMessage;
    assert((u64Meta >> DATASET_WRITE_TAG_SHIFT) == DATASET_WRITE_REPLY);
    eRemoteReply = (EUdsResponseCode)(u64Meta & DATASET_WRITE_BYTE_MASK);
    u64TestMetadata = u64Meta;
    return R_OKAY;
}

ERetVal eCoreMsgRelease(TMessageHandle tMessage)
{
    (void)tMessage;
    assert(boTestPayloadMapped == FALSE);
    ++uIpcReleases;
    return R_OKAY;
}

ERetVal eCoreDbSyncModeSet(TVoid *pvList, EDbSyncMode eMode)
{
    (void)pvList;
    assert(eMode == DB_SYNC_MANUAL);
    return R_OKAY;
}

ERetVal eDatasetSync(TDatasetSync *ptSync)
{
#if defined(OWNER_APP01)
    if ((ptSync->pvList == &gDbSync_tNvParamGeneral_2) || (ptSync->pvList == &gDbSync_tNvParamGeneral_2_2))
    {
        const TUint8 u8List = (ptSync->pvList == &gDbSync_tNvParamGeneral_2) ? 0U : 1U;
        if (ptSync->boRequested != TRUE)
        {
            ptSync->boRequested = TRUE;
            return R_BUSY;
        }
        if (aboRemoteCopyReady[u8List] != TRUE)
        {
            return R_BUSY;
        }
        ptSync->boRequested = FALSE;
    }
#else
    (void)ptSync;
#endif
    return R_OKAY;
}

TVoid vDatasetInit(TDataset *ptDataset, const TDatasetCfg *pctCfg)
{
    ptDataset->pctCfg = pctCfg;
    ptDataset->eStatus = DATASET_VALID;
    ptDataset->tBlock.u32Revision = 42U;
}

ERetVal eDatasetLoadParameters(TDataset *ptDataset)
{
    ++uLoads;
    ptDataset->boReady = TRUE;
    return R_OKAY;
}

TBoolean boDatasetMatches(const TDatasetBlockInfo *pctLocal, TUint32 u32Revision,
    const TUint8 *pu8First, const TUint8 *pu8Second)
{
    (void)pu8First;
    (void)pu8Second;
    return (pctLocal->u32Revision == u32Revision) ? TRUE : FALSE;
}

TBoolean boDatasetLossLatched(TBoolean boWasReady, TBoolean boReady, TBoolean boAnnounced)
{
    return ((boWasReady == TRUE) && (boReady != TRUE) && (boAnnounced != TRUE)) ? TRUE : FALSE;
}

TVoid vDatasetLifecycleInit(TDatasetLifecycle *ptLife) { (void)ptLife; }
EDatasetLifecycle eDatasetLifecyclePublished(const TDatasetLifecycle *pctLife)
{
    (void)pctLife;
    return DATASET_LIFECYCLE_NONE;
}

TBoolean boDatasetLifecycleTrack(TDatasetLifecycle *ptLife, TUint8 u8PeerRequest,
    TUint8 u8PeerAck, TBoolean boShutdown)
{
    (void)u8PeerRequest;
    (void)u8PeerAck;
    (void)boShutdown;
    ptLife->eStep = DATASET_EXCHANGE_IDLE;
    ptLife->ePeerHandled = DATASET_LIFECYCLE_NONE;
    return FALSE;
}

TUint16 u16DatasetCallsForMs(TUint32 u32Ms) { (void)u32Ms; return 100U; }

/* Any unexpected access to the IPC transport or reset resources fails the test. */
TTaskHandle tCoreTaskHandleFromName(const TChar * const pcchName)
{
    assert(boIpcTest == TRUE);
    if (strcmp(pcchName, "App01") == 0)
    {
        return 1U;
    }
    if (strcmp(pcchName, "App02") == 0)
    {
        return 2U;
    }
    return IPC_TASK_INVALID_HANDLE;
}

ERetVal eCoreMsgCreate(TMessageHandle *ptMessage, TVoid *pvData, TUint32 u32Size, TUint64 u64Meta)
{
    assert(boIpcTest == TRUE);
    assert(pvData != NULL);
    assert(u32Size == DATASET_WRITE_PAYLOAD_BYTES);
    *ptMessage = 1U;
    pu8CreatedPayload = (TUint8 *)pvData;
    u64TestMetadata = u64Meta;
    ++uIpcCreates;
    return R_OKAY;
}

ERetVal eCoreMsgSetAccess(TMessageHandle tMessage, EMsgDataAreaAccess eAccess)
{
    assert(boIpcTest == TRUE);
    assert(tMessage == 1U);
    assert(eAccess == MSG_ACC_READ);
    eTestPayloadAccess = eAccess;
    ++uIpcAccessSets;
    return R_OKAY;
}

EMsgDataAreaAccess eCoreMsgGetDataAccess(TMessageHandle tMessage)
{
    (void)tMessage;
    return eTestPayloadAccess;
}

TVoid *pvCoreMsgGetData(TMessageHandle tMessage, TUint32 *pu32Size, ERetVal *peResult)
{
    (void)tMessage;
    assert(boTestPayloadMapped == FALSE);
    boTestPayloadMapped = TRUE;
    *pu32Size = u32TestPayloadSize;
    *peResult = R_OKAY;
    return au8TestPayload;
}

ERetVal eCoreMsgRelDataAccess(TMessageHandle tMessage)
{
    (void)tMessage;
    assert(boTestPayloadMapped == TRUE);
    boTestPayloadMapped = FALSE;
    return R_OKAY;
}

ERetVal eCoreMsgSend(TMessageHandle tMessage, TTaskHandle tTask, TBoolean boAwait)
{
    assert(boIpcTest == TRUE);
    assert(tMessage == 1U);
    assert(tTask == 2U);
    assert(boAwait == TRUE);
    assert(uIpcAccessSets == 1U);
    ++uIpcSends;
    return R_OKAY;
}

ERetVal eCoreMsgGetSender(TMessageHandle tMessage, TTaskHandle *ptSender)
{
    assert(boIpcTest == TRUE);
    assert(tMessage == 1U);
    *ptSender = tTestSender;
    return R_OKAY;
}

ERetVal eCoreMsgGetMetadata(TMessageHandle tMessage, TUint64 *pu64Meta)
{
    assert(boIpcTest == TRUE);
    assert(tMessage == 1U);
    *pu64Meta = u64TestMetadata;
    return R_OKAY;
}

ERetVal eCoreMsgGetResponse(TMessageHandle tMessage, TBoolean boBlock)
{
    assert(boIpcTest == TRUE);
    assert(tMessage == 1U);
    assert(boBlock == FALSE);
    return (boIpcReplyReady == TRUE) ? R_OKAY : R_BUSY;
}

ERetVal eCoreMsgRegisterRcvCallback(TFpvMessageHandler pfvHandler, TBoolean boAutoRelease)
{
    (void)pfvHandler;
    (void)boAutoRelease;
    abort();
}

ERetVal eDatasetLifecycleCreate(TDatasetLifecycle *ptLife, const TChar *pcchName)
{
    (void)ptLife;
    (void)pcchName;
    abort();
}

TBoolean boDatasetLifecycleOpen(TDatasetLifecycle *ptLife, EDatasetLifecycle eRequest,
    TBoolean boPublishedValid)
{
    (void)ptLife;
    (void)eRequest;
    (void)boPublishedValid;
    abort();
}

ERetVal eDatasetLifecycleWait(TDatasetLifecycle *ptLife)
{
    (void)ptLife;
    abort();
}

static EUdsResponseCode eStartWrite(TUint8 *pu8State)
{
#if defined(OWNER_APP01)
    const TUint8 u8Value = 30U;
    return eUdsDatasetWriteDid(UDS_IDX_PtcUds, u16TestDid, 1U, &u8Value, pu8State);
#else
    (void)pu8State;
    au8TestPayload[0] = 30U;
    m_u64Request = 0x1234U | ((TUint64)1U << DATASET_WRITE_LENGTH_SHIFT)
        | ((TUint64)ACC_DEVELOPMENT << DATASET_WRITE_ACCESS_SHIFT)
        | ((TUint64)DATASET_WRITE_REQUEST << DATASET_WRITE_TAG_SHIFT);
    m_boQueued = TRUE;
    vDatasetWriteRun();
    return (m_boStoring == TRUE) ? UDS_COM_RCRRP : eRemoteReply;
#endif
}

static EUdsResponseCode eFinishWrite(TUint8 *pu8State)
{
#if defined(OWNER_APP01)
    vUdsDatasetWriteRun();
    return eStartWrite(pu8State);
#else
    (void)pu8State;
    vDatasetWriteRun();
    return eRemoteReply;
#endif
}

static TVoid vTestRollback(int scenario)
{
#if defined(OWNER_APP01)
    gDbSync_tRamDatasetStatusApp02.u32DatasetVersion = 42U;
    gDbSync_tRamDatasetStatusApp02.u8DatasetStatus = DATASET_VALID;
    gDbSync_tRamDatasetStatusApp02.u8DatasetSyncState = DATASET_SYNC_OK;
    gDbSync_tRamDatasetStatusApp02.boDatasetValid = TRUE;
#else
    gDbSync_tRamSharedParameters.u32DatasetVersion = 42U;
    gDbSync_tRamSharedParameters.boDatasetValid = TRUE;
#endif
    vDatasetAppInit();
    vDatasetAppRun();
    CU_ASSERT_FATAL(boDatasetAppReady() == TRUE);
    CU_ASSERT_FATAL(PUBLISHED.boDatasetValid == TRUE);
    CU_ASSERT_FATAL(PUBLISHED.u32DatasetVersion == 42U);
    CU_ASSERT_FATAL(uLoads == 1U);

    TUint8 u8State = 0U;
    u8RamValue = 20U;
    boFailRestore = ((scenario >= STORE_FAILED_ROLLBACK_FAILED)
        && (scenario <= RAM_WRITE_FAILED_ROLLBACK_FAILED)) ? TRUE : FALSE;
    boFailWrite = (scenario == RAM_WRITE_FAILED_ROLLBACK_FAILED) ? TRUE : FALSE;
    eStoreRequest = ((scenario == STORE_BUSY_ROLLBACK_SUCCEEDED)
        || (scenario == STORE_BUSY_ROLLBACK_FAILED)) ? R_BUSY : R_OKAY;

    EUdsResponseCode eResponse = eStartWrite(&u8State);
    if (eStoreRequest == R_OKAY && boFailWrite == FALSE)
    {
        CU_ASSERT_FATAL(eResponse == UDS_COM_RCRRP);
        CU_ASSERT_FATAL(u8RamValue == 30U);
        if ((scenario == STORE_FAILED_ROLLBACK_FAILED)
            || (scenario == STORE_FAILED_ROLLBACK_SUCCEEDED))
        {
            eStoreResult = R_NV_STORE;
        }
        else if (scenario == STORE_RESULT_AMBIGUOUS)
        {
            u16ResultRequest = 18U;
        }
        eResponse = eFinishWrite(&u8State);
    }
    const unsigned storesExpected = (boFailWrite == TRUE) ? 0U : 1U;
    CU_ASSERT_FATAL(uStores == storesExpected);
    CU_ASSERT_FATAL(uWrites == ((scenario == STORE_SUCCEEDED) ? 1U : 2U));
    if (boFailRestore == FALSE)
    {
        const EUdsResponseCode eExpected = (scenario == STORE_SUCCEEDED) ? UDS_COM_PR
            : ((scenario == STORE_BUSY_ROLLBACK_SUCCEEDED) ? UDS_COM_BRR : UDS_COM_GPF);
        CU_ASSERT_FATAL(eResponse == eExpected);
        CU_ASSERT_FATAL(u8RamValue == ((scenario == STORE_SUCCEEDED) ? 30U : 20U));
        CU_ASSERT_FATAL(boDatasetAppReady() == TRUE);
        CU_ASSERT_FATAL(PUBLISHED.boDatasetValid == TRUE);
        printf("result=0x%02X RAM=%u ready=%u stores=%u\n",
               (unsigned)eResponse, (unsigned)u8RamValue,
               (unsigned)boDatasetAppReady(), uStores);
        return;
    }
    CU_ASSERT_FATAL(eResponse == UDS_COM_GPF);
    CU_ASSERT_FATAL(u8RamValue == ((boFailWrite == TRUE) ? 20U : 30U));
    CU_ASSERT_FATAL(boDatasetAppReady() == FALSE);
    CU_ASSERT_FALSE(CALIBRATION_USE_ALLOWED());
    CU_ASSERT_FATAL(PUBLISHED.boDatasetValid == FALSE);
    CU_ASSERT_FATAL(PUBLISHED.u32DatasetVersion == 0U);
#if defined(OWNER_APP01)
    CU_ASSERT_FATAL(gDb_tRamReturnValues.boIntFlashParamCopied == FALSE);
#else
    CU_ASSERT_FATAL(PUBLISHED.u8DatasetSyncState == DATASET_SYNC_INVALID);
#endif

    vDatasetAppRun();
    CU_ASSERT_FATAL(boDatasetAppReady() == FALSE);
    CU_ASSERT_FATAL(PUBLISHED.u32DatasetVersion == 0U);
    CU_ASSERT_FATAL(uLoads == 1U);
    CU_ASSERT_FATAL(eStartWrite(&u8State) == UDS_COM_CNC);
    CU_ASSERT_FATAL(uStores == storesExpected);

    vDatasetAppInit();
    m_boRevoked = TRUE;
#if defined(OWNER_APP01)
    m_tLife.eRequest = DATASET_LIFECYCLE_WARM_RESET;
    m_tLife.eStep = DATASET_EXCHANGE_CLOSING;
#else
    m_tLife.ePeerHandled = DATASET_LIFECYCLE_WARM_RESET;
#endif
    vDatasetAppRun();
    CU_ASSERT_FATAL(m_boRevoked == FALSE);
    CU_ASSERT_FATAL(boDatasetAppReady() == FALSE);
    CU_ASSERT_FATAL(PUBLISHED.boDatasetValid == FALSE);
    CU_ASSERT_FATAL(PUBLISHED.u32DatasetVersion == 0U);
    CU_ASSERT_FATAL(uLoads == 1U);
    printf("result=0x%02X RAM=%u ready=%u stores=%u\n",
           (unsigned)eResponse, (unsigned)u8RamValue,
           (unsigned)boDatasetAppReady(), uStores);
}

static TVoid vTestStoreSucceeded(TVoid)
{
    vTestRollback(STORE_SUCCEEDED);
}

static TVoid vTestStoreBusyRestored(TVoid)
{
    vTestRollback(STORE_BUSY_ROLLBACK_SUCCEEDED);
}

static TVoid vTestStoreFailedRestoreFailed(TVoid)
{
    vTestRollback(STORE_FAILED_ROLLBACK_FAILED);
}

static TVoid vTestStoreBusyRestoreFailed(TVoid)
{
    vTestRollback(STORE_BUSY_ROLLBACK_FAILED);
}

static TVoid vTestStoreResultAmbiguous(TVoid)
{
    vTestRollback(STORE_RESULT_AMBIGUOUS);
}

static TVoid vTestRamWriteAndRestoreFailed(TVoid)
{
    vTestRollback(RAM_WRITE_FAILED_ROLLBACK_FAILED);
}

static TVoid vTestStoreFailedRestored(TVoid)
{
    vTestRollback(STORE_FAILED_ROLLBACK_SUCCEEDED);
}

// Exercise the real typed accessors and the owner state machine, not a second implementation.
static EUdsResponseCode eStartTyped(TUint8 *pu8State, TUint16 u16Length)
{
#if defined(OWNER_APP01)
    return eUdsDatasetWriteDid(UDS_IDX_PtcUds, u16TestDid, u16Length, au8TestPayload, pu8State);
#else
    (void)pu8State;
    boIpcTest = TRUE;
    u64TestMetadata = (TUint64)u16TestDid | ((TUint64)u16Length << DATASET_WRITE_LENGTH_SHIFT)
        | ((TUint64)ACC_DEVELOPMENT << DATASET_WRITE_ACCESS_SHIFT)
        | ((TUint64)DATASET_WRITE_REQUEST << DATASET_WRITE_TAG_SHIFT);
    vDatasetWriteReceive(1U);
    vDatasetWriteRun();
    return (m_boStoring == TRUE) ? UDS_COM_RCRRP : eRemoteReply;
#endif
}

static TVoid vPrepareTyped(TUint8 u8Width, TUint8 u8Dim, EVarTyp eType)
{
#if defined(OWNER_APP01)
    gDbSync_tRamDatasetStatusApp02.u32DatasetVersion = 42U;
    gDbSync_tRamDatasetStatusApp02.u8DatasetStatus = DATASET_VALID;
    gDbSync_tRamDatasetStatusApp02.u8DatasetSyncState = DATASET_SYNC_OK;
    gDbSync_tRamDatasetStatusApp02.boDatasetValid = TRUE;
#else
    gDbSync_tRamSharedParameters.u32DatasetVersion = 42U;
    gDbSync_tRamSharedParameters.boDatasetValid = TRUE;
#endif
    vDatasetAppInit();
    vDatasetAppRun();
    CU_ASSERT_FATAL(boDatasetAppReady() == TRUE);
    boTypedTest = TRUE;
    u8TestWidth = u8Width;
    u8TestDimension = u8Dim;
    eTestType = eType;
    aau8TypedRam[0][0] = 0x11U;
    aau8TypedRam[0][1] = 0x22U;
    aau8TypedRam[1][0] = 0x33U;
    aau8TypedRam[1][1] = 0x44U;
}

static TVoid vTestTypedSignedEnum(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, EEENUM01_TYPE);
    u16TestDid = TEST_SIGNED_ENUM_DID;
    au8TestPayload[0] = 0xFFU;
    au8TestPayload[1] = 0xFEU;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0xFEU);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0xFFU);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
}

static TVoid vTestTypedUnsignedEnum(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, EEENUM02_TYPE);
    u16TestDid = TEST_UNSIGNED_ENUM_DID;
    au8TestPayload[0] = 0U;
    au8TestPayload[1] = 6U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 6U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0U);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
}

static TVoid vTestTypedBit2(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(1U, 1U, TBIT2);
    au8TestPayload[0] = 1U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 1U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 1U);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
}

static TVoid vTestTypedArrayRollback(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 2U, TUINT16);
    au8TestPayload[0] = 0x12U;
    au8TestPayload[1] = 0x34U;
    au8TestPayload[2] = 0x56U;
    au8TestPayload[3] = 0xEEU;
    boRejectTypedElement = TRUE;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 4U) == UDS_COM_ROOR);
    CU_ASSERT_EQUAL(uStores, 0U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x11U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0x22U);
    CU_ASSERT_EQUAL(aau8TypedRam[1][0], 0x33U);
    CU_ASSERT_EQUAL(aau8TypedRam[1][1], 0x44U);
}

static TVoid vTestTypedFailedStore(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(4U, 1U, TUINT32);
    au8TestPayload[0] = 0x12U;
    au8TestPayload[1] = 0x34U;
    au8TestPayload[2] = 0x56U;
    au8TestPayload[3] = 0x78U;
    aau8TypedRam[0][2] = 0x33U;
    aau8TypedRam[0][3] = 0x44U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 4U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x78U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][3], 0x12U);
    eStoreResult = R_NV_STORE;
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_GPF);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x11U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0x22U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][2], 0x33U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][3], 0x44U);
}

static TVoid vTestTypedLengthAccessBusy(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, TUINT16);
    CU_ASSERT_FATAL(eStartTyped(&u8State, 1U) == UDS_COM_IMLOIF);
    boPermission = FALSE;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_SAD);
    boPermission = TRUE;
    eStoreResult = R_BUSY;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_BRR);
    CU_ASSERT_EQUAL(uWrites, 0U);
    CU_ASSERT_EQUAL(uStores, 0U);
}

static TVoid vTestTypedArraySuccess(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 2U, TUINT16);
    au8TestPayload[0] = 0x12U;
    au8TestPayload[1] = 0x34U;
    au8TestPayload[2] = 0x56U;
    au8TestPayload[3] = 0x78U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 4U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x34U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0x12U);
    CU_ASSERT_EQUAL(aau8TypedRam[1][0], 0x78U);
    CU_ASSERT_EQUAL(aau8TypedRam[1][1], 0x56U);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
}

static TVoid vTestTypedDeferredRollback(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, TUINT16);
    au8TestPayload[0] = 0x12U;
    au8TestPayload[1] = 0x34U;
    eStoreRequest = R_BUSY;
    boCompetingStore = TRUE;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x34U);
#if defined(OWNER_APP01)
    vUdsDatasetWriteRun();
#else
    vDatasetWriteRun();
#endif
    CU_ASSERT_TRUE(boDatasetAppReady());
    CU_ASSERT_TRUE(PUBLISHED.boDatasetValid);
    CU_ASSERT_FALSE(CALIBRATION_USE_ALLOWED());
    // Do not touch RAM while the competing NvMem job can still read it.
    CU_ASSERT_EQUAL(uWrites, 1U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x34U);
    eStoreResult = R_OKAY;
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_BRR);
    CU_ASSERT_EQUAL(uWrites, 2U);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x11U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0x22U);
    CU_ASSERT_TRUE(CALIBRATION_USE_ALLOWED());
}

static TVoid vTestTypedIpc(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, TINT16);
    boIpcTest = TRUE;
#if defined(OWNER_APP01)
    TUint8 au8Data[2] = {0xFFU, 0xFEU};
    TUint8 u8OtherState = 0U;
    TUint16 u16Index;
    boRemoteLookup = TRUE;
    eTestPayloadAccess = MSG_ACC_READ_WRITE;
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x1234U, 2U, au8Data, &u8State) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(uIpcCreates, 1U);
    CU_ASSERT_EQUAL(uIpcAccessSets, 1U);
    CU_ASSERT_EQUAL(uIpcSends, 1U);
    CU_ASSERT_EQUAL(uIpcReleases, 0U);
    CU_ASSERT_EQUAL(eTestPayloadAccess, MSG_ACC_READ);
    CU_ASSERT_FATAL(pu8CreatedPayload != NULL);
    CU_ASSERT(pu8CreatedPayload != au8Data);
    CU_ASSERT(u64TestMetadata == (((TUint64)DATASET_WRITE_REQUEST << DATASET_WRITE_TAG_SHIFT)
        | ((TUint64)ACC_DEVELOPMENT << DATASET_WRITE_ACCESS_SHIFT)
        | ((TUint64)2U << DATASET_WRITE_LENGTH_SHIFT) | 0x1234U));
    CU_ASSERT_EQUAL(pu8CreatedPayload[0], 0xFFU);
    CU_ASSERT_EQUAL(pu8CreatedPayload[1], 0xFEU);
    for (u16Index = 2U; u16Index < DATASET_WRITE_PAYLOAD_BYTES; ++u16Index)
    {
        CU_ASSERT_EQUAL(pu8CreatedPayload[u16Index], 0U);
    }
    au8Data[0] = 0U;
    CU_ASSERT_EQUAL(pu8CreatedPayload[0], 0xFFU);
    vUdsDatasetWriteRun();
    CU_ASSERT_EQUAL(uIpcReleases, 0U);
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x1234U, 2U, au8Data, &u8OtherState) == UDS_COM_BRR);
    CU_ASSERT_EQUAL(uIpcCreates, 1U);
    CU_ASSERT_EQUAL(pu8CreatedPayload[0], 0xFFU);
    boIpcReplyReady = TRUE;
    u64TestMetadata = ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)UDS_COM_PR;
    vUdsDatasetWriteRun();
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x1234U, 2U, au8Data, &u8State) == UDS_COM_PR);
    CU_ASSERT_EQUAL(uIpcReleases, 1U);
    CU_ASSERT_EQUAL(uStores, 0U);
#else
    au8TestPayload[0] = 0xFFU;
    au8TestPayload[1] = 0xFEU;
    tTestSender = 2U;
    u64TestMetadata = ((TUint64)DATASET_WRITE_REQUEST << DATASET_WRITE_TAG_SHIFT)
        | ((TUint64)ACC_DEVELOPMENT << DATASET_WRITE_ACCESS_SHIFT)
        | ((TUint64)2U << DATASET_WRITE_LENGTH_SHIFT) | 0x1234U;
    vDatasetWriteReceive(1U);
    vDatasetWriteRun();
    CU_ASSERT_EQUAL(uWrites, 0U);
    CU_ASSERT_EQUAL(uIpcReleases, 1U);
    tTestSender = 1U;
    u64TestMetadata = ((TUint64)0x445354U << DATASET_WRITE_TAG_SHIFT) | 0x1234U;
    vDatasetWriteReceive(1U);
    vDatasetWriteRun();
    CU_ASSERT_EQUAL(uWrites, 0U);
    CU_ASSERT_EQUAL(uIpcReleases, 2U);
    eTestPayloadAccess = MSG_ACC_READ_WRITE;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_NRFSC);
    CU_ASSERT_EQUAL(uWrites, 0U);
    eTestPayloadAccess = MSG_ACC_READ;
    u32TestPayloadSize = DATASET_WRITE_PAYLOAD_BYTES - 1U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_NRFSC);
    CU_ASSERT_EQUAL(boTestPayloadMapped, FALSE);
    CU_ASSERT_EQUAL(uWrites, 0U);
    CU_ASSERT_EQUAL(uStores, 0U);
    u32TestPayloadSize = DATASET_WRITE_PAYLOAD_BYTES;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_EQUAL(boTestPayloadMapped, FALSE);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0xFEU);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0xFFU);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
#endif
}

#if defined(OWNER_APP01)
static TVoid vTestRemoteWriteReadback(TVoid)
{
    TUint8 u8State = 0U;
    const TUint8 au8Request[] = {0xFFU, 0xFFU}; // EEEnum01 value -1.
    TUint8 au8Readback[4];
    TUint16 u16Length;
    TUint8 u8Cycle;

    vPrepareTyped(2U, 1U, EEENUM01_TYPE);
    boRemoteLookup = TRUE;
    boIpcTest = TRUE;
    gDbSync_tNvParamGeneral_2_2.eNewVariable_4 = GE_EEnum01_3;
    aboRemoteCopyReady[0] = TRUE;
    aboRemoteCopyReady[1] = TRUE;
    vUdsDatasetReadReset();
    for (u8Cycle = 0U; u8Cycle < 4U; ++u8Cycle)
    {
        vUdsDatasetReadRun();
    }
    CU_ASSERT_FATAL(eReadRemoteDatasetDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Readback),
        au8Readback, &u16Length) == UDS_COM_PR);
    CU_ASSERT_EQUAL(au8Readback[1], 3U);

    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Request),
        au8Request, &u8State) == UDS_COM_RCRRP);
    // Collect the confirmed store while the old copy is still present.
    boIpcReplyReady = TRUE;
    u64TestMetadata = ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)UDS_COM_PR;
    aboRemoteCopyReady[1] = FALSE;
    vUdsDatasetWriteRun();
    CU_ASSERT_EQUAL(uIpcReleases, 1U);
    CU_ASSERT_FALSE(boUdsDatasetWriteBusy());
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Request),
        au8Request, &u8State) == UDS_COM_RCRRP);

    for (u8Cycle = 0U; u8Cycle < 3U; ++u8Cycle)
    {
        vUdsDatasetReadRun();
        vUdsDatasetWriteRun();
    }
    CU_ASSERT_FALSE(boUdsDatasetReadPending(0x000EU));
    CU_ASSERT_TRUE(boUdsDatasetReadPending(0x0017U));
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Request),
        au8Request, &u8State) == UDS_COM_RCRRP);

    gDbSync_tNvParamGeneral_2_2.eNewVariable_4 = GE_EEnum01_1;
    aboRemoteCopyReady[1] = TRUE;
    vUdsDatasetReadRun();
    vUdsDatasetWriteRun();
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Request),
        au8Request, &u8State) == UDS_COM_PR);
    CU_ASSERT_FATAL(eReadRemoteDatasetDid(UDS_IDX_PtcUds, 0x0017U, sizeof(au8Readback),
        au8Readback, &u16Length) == UDS_COM_PR);
    CU_ASSERT_EQUAL(u16Length, sizeof(au8Request));
    CU_ASSERT_EQUAL(memcmp(au8Readback, au8Request, sizeof(au8Request)), 0);
    CU_ASSERT_EQUAL(uIpcSends, 1U);
}

static TVoid vTestRemoteWriteReadbackTimeout(TVoid)
{
    TUint8 u8State = 0U;
    const TUint8 u8Value = 30U;
    TUint16 u16Cycle;

    vPrepareTyped(1U, 1U, TUINT8);
    boRemoteLookup = TRUE;
    boIpcTest = TRUE;
    vUdsDatasetReadReset();
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x000EU, sizeof(u8Value),
        &u8Value, &u8State) == UDS_COM_RCRRP);
    boIpcReplyReady = TRUE;
    u64TestMetadata = ((TUint64)DATASET_WRITE_REPLY << DATASET_WRITE_TAG_SHIFT) | (TUint64)UDS_COM_PR;
    for (u16Cycle = 1U; u16Cycle < UDS_DATASET_MAX_WAIT_CALLS; ++u16Cycle)
    {
        vUdsDatasetReadRun();
        vUdsDatasetWriteRun();
    }
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x000EU, sizeof(u8Value),
        &u8Value, &u8State) == UDS_COM_RCRRP);
    vUdsDatasetReadRun();
    vUdsDatasetWriteRun();
    CU_ASSERT_FATAL(eUdsDatasetWriteDid(UDS_IDX_PtcUds, 0x000EU, sizeof(u8Value),
        &u8Value, &u8State) == UDS_COM_NRFSC);
    CU_ASSERT_EQUAL(u8State, 0U);
    CU_ASSERT_EQUAL(uIpcReleases, 1U);
    CU_ASSERT_EQUAL(uIpcSends, 1U);
}
#endif

static TVoid vTestTypedEnumDomain(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, EEENUM01_TYPE);
    u16TestDid = TEST_SIGNED_ENUM_DID;
    aau8TypedRam[0][0] = 3U;
    aau8TypedRam[0][1] = 0U;
    au8TestPayload[0] = 0U;
    au8TestPayload[1] = 1U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_ROOR);
    au8TestPayload[1] = 2U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_ROOR);
    CU_ASSERT_EQUAL(uWrites, 0U);
    CU_ASSERT_EQUAL(uStores, 0U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 3U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0U);
    CU_ASSERT_TRUE(CALIBRATION_USE_ALLOWED());

    au8TestPayload[0] = 0xFFU;
    au8TestPayload[1] = 0xFFU;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_PR);
    CU_ASSERT_EQUAL(uWrites, 1U);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0xFFU);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0xFFU);
}

static TVoid vTestTypedDeferredAmbiguousStore(TVoid)
{
    TUint8 u8State = 0U;
    vPrepareTyped(2U, 1U, TUINT16);
    au8TestPayload[0] = 0x12U;
    au8TestPayload[1] = 0x34U;
    CU_ASSERT_FATAL(eStartTyped(&u8State, 2U) == UDS_COM_RCRRP);
    CU_ASSERT_TRUE(CALIBRATION_USE_ALLOWED());
    eStoreResult = R_BUSY;
    u16ResultRequest = 18U;
#if defined(OWNER_APP01)
    vUdsDatasetWriteRun();
#else
    vDatasetWriteRun();
#endif
    CU_ASSERT_TRUE(boDatasetAppReady());
    CU_ASSERT_FALSE(CALIBRATION_USE_ALLOWED());
    CU_ASSERT_EQUAL(uWrites, 1U);

    eStoreResult = R_OKAY;
    CU_ASSERT_FATAL(eFinishWrite(&u8State) == UDS_COM_GPF);
    CU_ASSERT_TRUE(CALIBRATION_USE_ALLOWED());
    CU_ASSERT_EQUAL(uWrites, 2U);
    CU_ASSERT_EQUAL(uStores, 1U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][0], 0x11U);
    CU_ASSERT_EQUAL(aau8TypedRam[0][1], 0x22U);
}

/** @details Register shared AppRun cases and the cases specific to each owner. */
CU_ErrorCode eTestMngtAddDatasetRollback(CU_pSuite pSuite)
{
    if ((CU_add_test(pSuite, "store_succeeded", vTestStoreSucceeded) == NULL)
        || (CU_add_test(pSuite, "store_busy_rollback_succeeded", vTestStoreBusyRestored) == NULL)
        || (CU_add_test(pSuite, "store_failed_rollback_failed", vTestStoreFailedRestoreFailed) == NULL)
        || (CU_add_test(pSuite, "store_busy_rollback_failed", vTestStoreBusyRestoreFailed) == NULL)
        || (CU_add_test(pSuite, "store_result_ambiguous", vTestStoreResultAmbiguous) == NULL)
        || (CU_add_test(pSuite, "ram_write_failed_rollback_failed", vTestRamWriteAndRestoreFailed) == NULL)
        || (CU_add_test(pSuite, "store_failed_rollback_succeeded", vTestStoreFailedRestored) == NULL)
        || (CU_add_test(pSuite, "typed_signed_enum", vTestTypedSignedEnum) == NULL)
        || (CU_add_test(pSuite, "typed_unsigned_enum", vTestTypedUnsignedEnum) == NULL)
        || (CU_add_test(pSuite, "typed_bit2", vTestTypedBit2) == NULL)
        || (CU_add_test(pSuite, "typed_array_rollback", vTestTypedArrayRollback) == NULL)
        || (CU_add_test(pSuite, "typed_failed_store", vTestTypedFailedStore) == NULL)
        || (CU_add_test(pSuite, "typed_length_access_busy", vTestTypedLengthAccessBusy) == NULL)
        || (CU_add_test(pSuite, "typed_array_success", vTestTypedArraySuccess) == NULL)
        || (CU_add_test(pSuite, "typed_deferred_rollback", vTestTypedDeferredRollback) == NULL)
        || (CU_add_test(pSuite, "typed_ipc_transport", vTestTypedIpc) == NULL)
        || (CU_add_test(pSuite, "typed_enum_domain", vTestTypedEnumDomain) == NULL)
        || (CU_add_test(pSuite, "typed_deferred_ambiguous_store", vTestTypedDeferredAmbiguousStore) == NULL)
#if defined(OWNER_APP01)
        || (CU_add_test(pSuite, "trap_peer_partition", vTestTrapPeerPartition) == NULL)
        || (CU_add_test(pSuite, "remote_write_readback", vTestRemoteWriteReadback) == NULL)
        || (CU_add_test(pSuite, "remote_write_readback_timeout", vTestRemoteWriteReadbackTimeout) == NULL)
#endif
        )
    {
        return CU_get_error();
    }
    return CUE_SUCCESS;
}

#endif /* COMPILER_SWITCH_TAR_PC && TTC2390_DATASET_ROLLBACK_TESTS */
