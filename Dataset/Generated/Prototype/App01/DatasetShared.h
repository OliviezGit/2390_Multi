//**************************************************************************************************
//! @file DatasetShared.h
//! @brief Generated prototype SAFE-to-NON-SAFE publication interface.
//! @details No calibration is defined for the RAM copy.
//! @author Generated; human ownership to be assigned.
//! @version 1.0.0
//! @warning Not qualified for production activation.
//**************************************************************************************************
#ifndef DATASET_SHARED_H
#define DATASET_SHARED_H
#include <ItfTypes.h>

//! @brief Publish local validated calibration once, or invalidate the publication.
//! @param[in] boValid TRUE only after local compatibility and required storage checks.
//! @param[in] u32Version Nonzero validated dataset revision.
//! @pre App01 owns the list; publication is immutable during consumption.
//! @note No MATCH synchronization call and no dependency on App02.
#if !defined(BMS_DATASET_INTEGRATION)
extern TVoid vDatasetPublishShared(TBoolean boValid, TUint32 u32Version);
#endif

#endif
