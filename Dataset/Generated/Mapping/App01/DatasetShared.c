/**
 * @file DatasetShared.c
 * @brief Generated publication in the owner App01.
 * @author Generated; human ownership to be assigned.
 * @version 1.0.0
 * @warning Publication coherence requires vendor validation.
 */
#include "DatasetShared.h"
#include <App_Db.h>
#include <string.h>

/** @details Invalidate first, copy validated pair identity, publish validity last. */
#if defined(BMS_DATASET_INTEGRATION)
static
#endif
TVoid vDatasetPublishShared(TBoolean boValid, TUint32 u32Version, const TUint8 *pcu8Pair)
{
    const TBoolean boReady = ((boValid == TRUE) && (u32Version != 0U) && (pcu8Pair != NULL)) ? TRUE : FALSE;
    // The owner alone writes this list. Invalid inputs publish no usable value.
    gDb_tRamSharedParameters.boDatasetValid = FALSE;
    // Clear invalid identity instead of exposing PDT defaults.
    // Keep the pointer guard explicit at the copy site for static analysis.
    if ((boReady == TRUE) && (pcu8Pair != NULL))
    {
        memcpy(gDb_tRamSharedParameters.au8DatasetPairSHA256_1, pcu8Pair, 16U);
        memcpy(gDb_tRamSharedParameters.au8DatasetPairSHA256_2, &pcu8Pair[16], 16U);
    }
    else
    {
        memset(gDb_tRamSharedParameters.au8DatasetPairSHA256_1, 0, 16U);
        memset(gDb_tRamSharedParameters.au8DatasetPairSHA256_2, 0, 16U);
    }
    gDb_tRamSharedParameters.u32DatasetVersion = (boReady == TRUE) ? u32Version : 0U;
    // Validity is the final field written; this alone is not a memory barrier.
    gDb_tRamSharedParameters.boDatasetValid = boReady;
}

#if defined(BMS_DATASET_PC_INTEGRATION)
#include <stdio.h>
/** @brief Record actual owner publication fields for PC integration evidence.
 *  @param[in,out] pFile Open evidence stream.
 */
static TVoid vDatasetSharedReport(FILE *pFile)
{
    TUint16 i;
    // Read published fields, not the calibration source or fixture.
    fprintf(pFile, "shared_valid=%u\n", (unsigned int)gDb_tRamSharedParameters.boDatasetValid);
    fprintf(pFile, "shared_revision=%lu\n", (unsigned long)gDb_tRamSharedParameters.u32DatasetVersion);
    fprintf(pFile, "shared_pair=");
    for (i = 0U; i < 16U; ++i)
    {
        fprintf(pFile, "%u,", (unsigned int)gDb_tRamSharedParameters.au8DatasetPairSHA256_1[i]);
    }
    for (i = 0U; i < 16U; ++i)
    {
        fprintf(pFile, "%u,", (unsigned int)gDb_tRamSharedParameters.au8DatasetPairSHA256_2[i]);
    }
    fprintf(pFile, "\n");
}
#endif
