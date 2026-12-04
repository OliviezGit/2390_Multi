/**
 * \file TtVersion.h
 *
 * \brief Common definitions for version information.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_VERSION_H_FILE
#define TT_VERSION_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Version type.
 *
 * Standard type definition for version information.
 *
 * \note The fields \e r0 and \e r1 are reserved padding fields to ensure that the length of this type is a multiple of
 *       the MPU alignment boundary #TT_MPU_DATA_ALIGN.
 */
typedef struct
{
    uint32 buildEpoch; /**< Unix timestamp (epoch) of build. */
    uint16 major;      /**< Version \e major number. */
    uint16 minor;      /**< Version \e minor number. */
    uint16 patch;      /**< Version \e patch number. */

    uint16 r0; /**< Reserved. */
    uint32 r1; /**< Reserved. */
} TtVersionType;

TT_STATIC_ASSERT(sizeof(TtVersionType) % TT_MPU_DATA_ALIGN == 0, "size is not MPU aligned");

#ifdef __cplusplus
}
#endif

#endif /* TT_VERSION_H_FILE */