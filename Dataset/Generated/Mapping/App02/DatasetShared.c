/**
 * @file DatasetShared.c
 * @brief Generated manual synchronization client in App02.
 * @author Generated; human ownership to be assigned.
 * @version 1.0.0
 * @warning Synchronization completion and coherency require vendor validation.
 */
#include "DatasetShared.h"
#include <App_Db_Acc.h>
#include <ItfCoreDb.h>
#include <string.h>

/** @details Capture the update counter before submitting a single request. */
#if defined(BMS_DATASET_INTEGRATION)
static
#endif
ERetVal eDatasetSharedRequest(TUint8 *pu8Baseline)
{
    TDbSyncListStatus tStatus;
    ERetVal eResult;
    // Validate the output before using MATCH services.
    if (pu8Baseline == NULL)
    {
        return R_NULL_POINTER;
    }
    eResult = eCoreDbSyncModeSet(&gDbSync_tRamSharedParameters, DB_SYNC_MANUAL);
    if (eResult != R_OKAY)
    {
        return eResult;
    }
    // Do not start a second request while one is pending.
    eResult = eCoreDbSyncListStatusGet(&gDbSync_tRamSharedParameters, &tStatus);
    if (eResult != R_OKAY)
    {
        return eResult;
    }
    if (tStatus.boTriggerActive != FALSE)
    {
        return R_BUSY;
    }
    *pu8Baseline = tStatus.u8UpdateCount;
    // R_OKAY here is acceptance, not completion.
    return eCoreDbSyncList(&gDbSync_tRamSharedParameters);
}

/** @details Require evidence of a new successful copy before consuming fields. */
#if defined(BMS_DATASET_INTEGRATION)
static
#endif
ERetVal eDatasetSharedPoll(TUint8 u8Baseline, TDatasetSharedSnapshot *ptSnapshot)
{
    TDbSyncListStatus tStatus;
    ERetVal eResult;
    // Never return a previously valid snapshot on failure.
    if (ptSnapshot == NULL)
    {
        return R_NULL_POINTER;
    }
    ptSnapshot->boReady = FALSE;
    ptSnapshot->u32Version = 0U;
    memset(ptSnapshot->au8Pair, 0, sizeof(ptSnapshot->au8Pair));
    eResult = eCoreDbSyncListStatusGet(&gDbSync_tRamSharedParameters, &tStatus);
    if (eResult != R_OKAY)
    {
        return eResult;
    }
    // With a single outstanding request, inequality handles the U8 wrap.
    if ((tStatus.boTriggerActive != FALSE) || (tStatus.u8UpdateCount == u8Baseline))
    {
        return R_BUSY;
    }
    // No use of initial/default data or an invalid owner publication.
    if ((gDbSync_tRamSharedParameters.boDatasetValid != TRUE) || (gDbSync_tRamSharedParameters.u32DatasetVersion == 0U))
    {
        return R_NOACT;
    }
    // Store a local copy and end synchronization for immutable calibration.
    memcpy(ptSnapshot->au8Pair, gDbSync_tRamSharedParameters.au8DatasetPairSHA256_1, 16U);
    memcpy(&ptSnapshot->au8Pair[16], gDbSync_tRamSharedParameters.au8DatasetPairSHA256_2, 16U);
    ptSnapshot->u32Version = gDbSync_tRamSharedParameters.u32DatasetVersion;
    ptSnapshot->boReady = TRUE;
    return R_OKAY;
}

#if defined(BMS_DATASET_PC_INTEGRATION)
#include <stdio.h>
/** @brief Record the actual captured consumer snapshot.
 *  @param[in,out] pFile Open evidence stream.
 *  @param[in] ptSnapshot Stable task-local snapshot.
 */
static TVoid vDatasetSharedReport(FILE *pFile, const TDatasetSharedSnapshot *ptSnapshot)
{
    TUint16 i;
    // Use the consumer's actual copy, not the remote owner or input file.
    fprintf(pFile, "shared_valid=%u\n", (unsigned int)ptSnapshot->boReady);
    fprintf(pFile, "shared_revision=%lu\n", (unsigned long)ptSnapshot->u32Version);
    fprintf(pFile, "shared_pair=");
    for (i = 0U; i < 32U; ++i)
    {
        fprintf(pFile, "%u,", (unsigned int)ptSnapshot->au8Pair[i]);
    }
    fprintf(pFile, "\n");
}
#endif
