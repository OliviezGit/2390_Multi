//**************************************************************************************************
//! @file ReadParametersIntFlash.h
//! @brief Stateless local BMSD v1 decoder.
//! @details No hardware access, shared state, FEE requests or cyclic processing.
//! @author Human ownership to be assigned; implementation.
//! @version 1.0.0
//! @par Change log
//! - Initial decoder; target qualification remains open.
//! - 30.11.2026: Explicit PDT compatibility identifier.
//**************************************************************************************************
#ifndef READ_PARAMETERS_INT_FLASH_H
#define READ_PARAMETERS_INT_FLASH_H
#include <ItfTypes.h>

//! @brief Validate a complete immutable local sector, then decode scalar U8 values.
//! @param[in] pcu8Image Readable sector snapshot, exactly 16384 bytes.
//! @param[in] u32Length Byte length of image.
//! @param[in] u32Core Expected application core (0 or 1).
//! @param[in] u32CompatibilityId Nonzero expected PDT compatibility identifier.
//! @param[in] pcu8Schema Expected 32-byte schema SHA-256 from MSW.
//! @param[in] u32Count Expected number of parameters (1..4072).
//! @param[in] pcu8Min Minimum values, count bytes.
//! @param[in] pcu8Max Maximum values, count bytes.
//! @param[out] pu8Values Decoded values, count bytes; untouched on failure.
//! @pre All buffers are valid, non-overlapping and stable for the call.
//! @retval R_OKAY Local data valid.
//! @retval R_NULL_POINTER Null input/output pointer.
//! @retval R_PARAMETER Invalid length, count, core or range configuration.
//! @retval R_DB_CRC CRC mismatch.
//! @retval R_DB_TYPE Header, compatibility ID or schema mismatch.
//! @retval R_RANGE Parameter outside range.
//! @note Startup-only decoder; caller supplies accessible bytes, not a raw target address.
#if !defined(BMS_DATASET_INTEGRATION)
extern ERetVal eReadParametersIntFlash(const TUint8 *pcu8Image, TUint32 u32Length,
    TUint32 u32Core, TUint32 u32CompatibilityId, const TUint8 *pcu8Schema, TUint32 u32Count,
    const TUint8 *pcu8Min, const TUint8 *pcu8Max, TUint8 *pu8Values);

//! @brief Same local decoder contract as eReadParametersIntFlash, with optional range detail.
//! @param[in] pcu8Image Readable immutable sector snapshot.
//! @param[in] u32Length Byte length of image.
//! @param[in] u32Core Expected core, 0 or 1.
//! @param[in] u32CompatibilityId Nonzero expected PDT compatibility identifier.
//! @param[in] pcu8Schema Expected 32-byte schema digest.
//! @param[in] u32Count Expected number of parameters, 1..4072.
//! @param[in] pcu8Min Minimum values, count bytes.
//! @param[in] pcu8Max Maximum values, count bytes.
//! @param[out] pu8Values Decoded values, unchanged on failure.
//! @param[out] pu16InvalidRow Optional Excel worksheet row (2..4073 for range error,
//!             0 otherwise); NULL disables the detail.
//! @return Same status codes as eReadParametersIntFlash.
//! @pre All supplied buffers are valid, non-overlapping and stable.
extern ERetVal eReadParametersIntFlashDetailed(const TUint8 *pcu8Image, TUint32 u32Length,
    TUint32 u32Core, TUint32 u32CompatibilityId, const TUint8 *pcu8Schema, TUint32 u32Count,
    const TUint8 *pcu8Min, const TUint8 *pcu8Max, TUint8 *pu8Values, TUint16 *pu16InvalidRow);

//! @brief Decode and apply the generated mapping for the owning application.
//! @param[in] pcu8Image Immutable readable local sector snapshot.
//! @param[in] u32Length Length in bytes.
//! @return Reader status; on failure leaves PDT parameters untouched.
//! @note Implemented separately by generated mapping, not a FEE operation.
extern ERetVal eDatasetImportLocal(const TUint8 *pcu8Image, TUint32 u32Length);
#endif
#endif
