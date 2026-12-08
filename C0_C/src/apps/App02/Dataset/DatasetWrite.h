//**************************************************************************************************
//! @file DatasetWrite.h
//! @brief App02 owner interface for typed Dataset writes.
//**************************************************************************************************

#ifndef DATASET_WRITE_H
#define DATASET_WRITE_H

#include <ItfTypes.h>

/* FUNCTIONS PROTOTYPES ============================================================================ */

//! @brief Register the App02 receiver during AppSafetyInit.
extern TVoid vDatasetWriteInit(TVoid);

//! @brief Process at most one received write in the owning App02 task.
//! @pre Call in AppRun after updating the Dataset authorization.
extern TVoid vDatasetWriteRun(TVoid);

//! @brief Authorize local business use after the Dataset and write processing for this cycle.
//! @retval FALSE The Dataset is unavailable or a rollback must restore the calibration first.
extern TBoolean boDatasetWriteAllowsCalibrationUse(TVoid);

//! @brief Reject queued writes and finish a store already accepted by MATCH.
//! @retval R_BUSY A store already submitted to NvMem is still running.
//! @retval R_OKAY App02 can leave the shutdown phase.
extern ERetVal eDatasetWriteShutdown(TVoid);

#endif /* DATASET_WRITE_H */
