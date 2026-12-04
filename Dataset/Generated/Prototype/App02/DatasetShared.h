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

//! Local NON-SAFE snapshot; the caller owns the instance.
typedef struct
{
    TBoolean boReady;
    TUint32 u32Version;
    TUint8 u8NewVariable;
} TDatasetSharedSnapshot;

//! @brief Begin one manual synchronization of the publication list on App02.
//! @param[out] pu8Baseline Successful-update counter captured before request.
//! @return MATCH return status; R_BUSY if a trigger is already pending.
//! @pre Only this client requests synchronization of the list.
//! @note Call in a documented allowed phase; do not spin or block.
#if !defined(BMS_DATASET_INTEGRATION)
extern ERetVal eDatasetSharedRequest(TUint8 *pu8Baseline);
#endif

//! @brief Poll one requested synchronization and capture a valid local copy.
//! @param[in] u8Baseline Counter returned by eDatasetSharedRequest.
//! @param[out] ptSnapshot Local snapshot; invalidated on each unsuccessful poll.
//! @retval R_OKAY New successful update and valid nonzero revision.
//! @retval R_BUSY No completed new successful update yet.
//! @retval R_NOACT Publisher not ready in the received update.
//! @retval R_NULL_POINTER Null snapshot.
//! @return Other MATCH status from the status query.
//! @pre Sole requester, no overlapping requests; call once per scheduled retry.
//! @note Caller must implement bounded deadline and retry policy; stop after success.
#if !defined(BMS_DATASET_INTEGRATION)
extern ERetVal eDatasetSharedPoll(TUint8 u8Baseline, TDatasetSharedSnapshot *ptSnapshot);
#endif
#endif
