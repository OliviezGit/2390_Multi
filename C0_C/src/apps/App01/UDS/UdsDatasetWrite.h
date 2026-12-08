//**************************************************************************************************
//! @file UdsDatasetWrite.h
//! @brief App01 UDS interface for local and App02 Dataset writes.
//**************************************************************************************************

#ifndef UDS_DATASET_WRITE_H
#define UDS_DATASET_WRITE_H

#include <ItfPtcUds.h>

/* FUNCTIONS PROTOTYPES ============================================================================ */

//! @brief Persist a local Dataset DID or forward a remote typed Dataset DID to App02.
//! @param[in] cu8Instance App01 UDS instance.
//! @param[in] u16Did DID carried by the request.
//! @param[in] u16DataLen Length of the UDS request value in bytes.
//! @param[in] au8Data Complete Motorola-ordered value. App02 supports native elements up to four bytes.
//! @param[in,out] pu8State Per-request state provided by the UDS stack, initially zero.
//! @retval UDS_COM_SFNS The local DID belongs to a non-Dataset list; use MATCH handling.
//! @retval UDS_COM_RCRRP Store, rollback, IPC response or remote diagnostic synchronization pending.
//! @return Positive response after the save and, for readable App02 DIDs, a fresh diagnostic copy.
extern EUdsResponseCode eUdsDatasetWriteDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16DataLen, const TUint8 au8Data[], TUint8 *pu8State);

//! @brief Confirm local NvMem completion and poll and release returned IPC messages.
//! @pre Called by App01 in AppRun after the Dataset authorization has been evaluated.
extern TVoid vUdsDatasetWriteRun(TVoid);

//! @brief Authorize local business use after the Dataset and write processing for this cycle.
//! @retval FALSE The Dataset is unavailable or a local rollback must restore the calibration first.
extern TBoolean boUdsDatasetWriteAllowsCalibrationUse(TVoid);

//! @brief Abandon the UDS reply and wait for a local store or deferred rollback during Shutdown.
//! @pre Called by App01 in Shutdown.
//! @retval R_BUSY A local store or deferred rollback is still pending.
//! @retval R_OKAY No local store or rollback remains pending.
extern ERetVal eUdsDatasetWriteShutdown(TVoid);

//! @brief Report whether a local transaction or remote request still owns its resources.
//! @retval TRUE A local store or rollback is pending, or an App02 message has not been released.
//! @retval FALSE Neither operation is pending.
//! @note Used to refuse a warm reset (UDS 11 03) while a Dataset save is pending.
extern TBoolean boUdsDatasetWriteBusy(TVoid);

#endif /* UDS_DATASET_WRITE_H */
