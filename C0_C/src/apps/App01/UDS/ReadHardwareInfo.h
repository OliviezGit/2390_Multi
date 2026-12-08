/** @file ReadHardwareInfo.h
 * @brief App01 ECU identity and read-only UDS release information.
 * @details Hardware information comes from TTC2390 DDI, BRBL and the configured MSW identity.
 */
#ifndef READHARDWAREINFO_H
#define READHARDWAREINFO_H

#include <ItfPtcUds.h>

//! Diagnostic-only snapshots; do not use their validity as a safety authorization.
extern TVoid vUdsDatasetReadReset(TVoid);
//! One bounded, non-blocking native synchronization step per App01 Run.
extern TVoid vUdsDatasetReadRun(TVoid);
//! An App02 DID in the read map still needs a fresh, available diagnostic snapshot.
extern TBoolean boUdsDatasetReadPending(TUint16 u16Did);

#ifndef COMPILER_SWITCH_TAR_PC
/** @brief Publish DDI identity and version fields in App01 RAM during initialization.
 * @details Failed reads leave the corresponding RAM bytes in place. Successful
 * string reads keep the PDT padding beyond their terminating NUL.
 * @note Invoke from the DDI-owning App01 task after MATCH communication setup.
 */
extern TVoid vReadEcuIdentityFromDdi(TVoid);

/** @brief Publish BRBL release DIDs, lengths and result codes in App01 RAM.
 * @pre BRBL validation succeeded.
 */
extern TVoid vReadBrblReleaseInfo(TVoid);
#endif

/** @brief Handle a release DID read for App01.
 * @details F181 returns the configured 16-byte MSW field. F182 returns the 16-byte Dataset PN
 *          once both applications have adopted the calibration.
 * @param[in] cu8Instance UDS instance.
 * @param[in] u16Did Requested DID.
 * @param[in] u16MaxLen Response capacity in bytes.
 * @param[out] au8Data Response storage.
 * @param[out] pu16DataSize Actual response length in bytes.
 * @return UDS response code, including CNC for unavailable data or invalid arguments,
 * RTL for insufficient capacity and SFNS for unhandled DIDs.
 */
extern EUdsResponseCode eReadReleaseDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16MaxLen, TUint8 au8Data[], TUint16 *pu16DataSize);

/** @brief Reject writes to the read-only release DIDs.
 * @param[in] cu8Instance UDS instance.
 * @param[in] u16Did Requested DID.
 * @param[in] u16DataLen Unused request size in bytes.
 * @param[in] au8Data Unused request bytes.
 * @param[in] pu8State Unused stack state.
 * @retval UDS_COM_ROOR Read-only DID.
 * @retval UDS_COM_SFNS Unhandled DID.
 * @retval UDS_COM_CNC Incorrect instance.
 */
extern EUdsResponseCode eWriteReleaseDid(TUint8 cu8Instance, TUint16 u16Did,
    TUint16 u16DataLen, TUint8 au8Data[], TUint8 *pu8State);
#endif
