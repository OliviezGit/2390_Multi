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
 */
typedef struct
{
    uint32 buildEpoch; /**< Unix timestamp (epoch) of build. */
    uint16 major;      /**< Version \e major number. */
    uint16 minor;      /**< Version \e minor number. */
    uint16 patch;      /**< Version \e patch number. */
} TtVersionType;

#ifdef __cplusplus
}
#endif

#endif /* TT_VERSION_H_FILE */