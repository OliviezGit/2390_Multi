/**
 * \file TtFee.h
 *
 * \brief Common definitions for the Flash EEPROM Emulation (FEE).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_FEE_H_FILE
#define TT_FEE_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtFeeCfg.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \name FEE block data types for #TtFeeBlockType.
 *
 * \note Immediate data is written immediately on write calls. The I/O Driver is not allowed to erase the memory area
 *       before writing new data to it.
 * \{ */
#define TT_FEE_BLOCK_DATA_NORMAL    0U /**< Definition for normal block data */
#define TT_FEE_BLOCK_DATA_IMMEDIATE 1U /**< Definition for immediate block data (currently **not supported**) */
/** \} */

/**
 * \brief FEE block configuration type.
 *
 * An NVM logical block contains
 *     * a header (8 bytes)
 *     * the pages (each with 1 byte for internal information and 7 data bytes)
 *     * a marker information at the end of the block (8 bytes).
 *
 * Therefore, the total size (in bytes) occupied by the logical block is:
 *     * If _((FeeBlockSize % 7) == 0)_, total size= _((FeeBlockSize / 7) * 8) + 16_
 *     * If _((FeeBlockSize % 7) != 0)_, total size= _(((FeeBlockSize / 7) + 1) * 8) + 16_
 */
typedef struct
{
    uint32 cycleCountLimit : 24;
    /**< Maximum number of write cycles for the logical block. The value _0_ indicates that the number of write cycles
     * is *not limited*. Refer to \ref doc_ref "[FAM-SWM]" for more information about configurable write cycles. */

    uint32 feeImmediateData : 8;
    /**< Data type. Currently, only #TT_FEE_BLOCK_DATA_NORMAL is supported. */

    uint32 blockNumber : 16;
    /**< Logical block number [1, #TT_FEE_BLOCK_COUNT]. Block numbers must be sequential and start with one. */

    uint32 size : 16;
    /**< Size of the logical block [0, #TT_UINT16_MAX]. */
} TtFeeBlockType;

#ifdef __cplusplus
}
#endif

#endif /* TT_FEE_H_FILE */
