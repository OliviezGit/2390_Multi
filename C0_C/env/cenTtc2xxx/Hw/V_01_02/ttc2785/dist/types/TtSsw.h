/**
 * \file TtSsw.h
 *
 * \brief Common definitions for SSW/RPP.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SSW_H_FILE
#define TT_SSW_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"
#include "TtSswCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Invalid SSW device.
 */
#define TT_SSW_DEV_NA (TT_SSW_DEV_MAX)

/**
 * \brief Safety switch/reverse polarity protection device type.
 */
typedef uint8 TtSswDevType;

/**
 * \brief Safety switch configuration parameters.
 */
typedef struct
{
    uint16 statusStickyTime; /**< Amount of time in milliseconds a status persists until it is healed again
                              *   [0,#TT_STATUS_STICKY_TIME_MAX]. */
} TtSswCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SSW_H_FILE */
