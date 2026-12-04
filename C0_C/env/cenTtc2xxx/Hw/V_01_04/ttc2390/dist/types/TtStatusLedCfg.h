/**
 * \file TtStatusLedCfg.h
 *
 * \brief ECU specific definitions for Status LEDs.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_STATUS_LED_CFG_H_FILE
#define TT_STATUS_LED_CFG_H_FILE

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
 * \tracehead{10958899, Specification}
 * \section tt_status_leds Available status LEDs.
 * \name
 * \{ */
#define TT_STATUS_LED_00  0U
#define TT_STATUS_LED_01  1U
#define TT_STATUS_LED_02  2U
#define TT_STATUS_LED_MAX 3U
/** \} */

/**
 * \tracehead{10958901, Specification}
 * \brief Status LEDs type.
 */
typedef union
{
    /**
     * \tracehead{10963299, Specification}
     * Bitwise access.
     */
    struct
    {
        uint32 led00 : 1;  /**< Target value #TT_STATUS_LED_00. */
        uint32 led01 : 1;  /**< Target value #TT_STATUS_LED_01. */
        uint32 led02 : 1;  /**< Target value #TT_STATUS_LED_02. */
        uint32       : 29; /**< Reserved. */
    } b;
    uint32 u; /**< Unsigned access. */
} TtStatusLedsType;

#ifdef __cplusplus
}
#endif

#endif /* TT_STATUS_LED_CFG_H_FILE */
