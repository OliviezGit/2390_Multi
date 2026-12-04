/**
 * \file TtSam.h
 *
 * \brief Common definitions for Serial Attached Memories (SAMs).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SAM_H_FILE
#define TT_SAM_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"
#include "TtSamCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief SAM interface type.
 */
typedef uint8 TtSamIfcType;

/**
 * \brief Memory ID Type.
 *
 * \attention The fields provided by this data structure depend on the chip manufacturer and may or may not be provided
 *            at all. The type exists for identification purposes but must not be used by any application.
 */
typedef struct
{
    uint8 manufacturerId; /**< Manufacturer ID. */
    uint8 memoryType;     /**< Memory Interface Type. */
    uint8 memoryDensity;  /**< Memory density. */
} TtSamIdType;

/**
 * \brief Byte pattern to use for erase operations for FRAM devices.
 */
#define TT_SAM_FRAM_ERASE_PATTERN 0xFFU

/**
 * \brief Size of the temporary buffer used for the simulation of erase operations for FRAM devices.
 *
 * FRAM devices do not have memory erase commands; the erase command is simulated using a write operation for a buffer
 * of this predefined size and the configured #TT_SAM_FRAM_ERASE_PATTERN. This temporary buffer containing the erase
 * pattern is created on the \b stack. Please refer to the documentation of the SAM erase function.
 */
#define TT_SAM_FRAM_ERASE_BUFFER_SIZE 256U

#ifdef __cplusplus
}
#endif

#endif /* TT_SAM_H_FILE */
