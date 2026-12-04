/**
 * @file DatasetShared.c
 * @brief Generated publication in the owner App01.
 * @author Generated; human ownership to be assigned.
 * @version 1.0.0
 * @warning Prototype; publication coherence requires vendor validation.
 */
#include "DatasetShared.h"
#include <App_Db.h>

/** @details Invalidate first, copy from owner NvRAM, publish validity last. */
#if defined(BMS_DATASET_INTEGRATION)
static
#endif
TVoid vDatasetPublishShared(TBoolean boValid, TUint32 u32Version)
{
    const TBoolean boReady = ((boValid == TRUE) && (u32Version != 0U)) ? TRUE : FALSE;
    // The owner alone writes this list. Invalid inputs publish no usable value.
    gDb_tRamSharedParameters.boDatasetValid = FALSE;
    gDb_tRamSharedParameters.u8NewVariable = (boReady == TRUE) ? gDb_tNvParamGeneral_1.u8NewVariable_1 : 0U;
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
    // Read published fields, not the calibration source or fixture.
    fprintf(pFile, "shared_valid=%u\n", (unsigned int)gDb_tRamSharedParameters.boDatasetValid);
    fprintf(pFile, "shared_revision=%lu\n", (unsigned long)gDb_tRamSharedParameters.u32DatasetVersion);
    fprintf(pFile, "shared_0=%u\n", (unsigned int)gDb_tRamSharedParameters.u8NewVariable);
}
#endif
