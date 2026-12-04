/**
 * \file TtSsw.h
 *
 * \brief Common definitions for Safety Switches (SSWs).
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
 *
 * ## Status sticky time
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 */
typedef struct
{
    uint16 statusStickyTime; /**< Time in milliseconds a status persists until it is healed. */
} TtSswCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SSW_H_FILE */
