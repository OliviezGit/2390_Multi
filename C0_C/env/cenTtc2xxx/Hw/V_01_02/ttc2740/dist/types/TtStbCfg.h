/**
 * \file TtStbCfg.h
 *
 * \brief ECU specific definitions for STB.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_STB_CFG_H_FILE
#define TT_STB_CFG_H_FILE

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
 * \section tt_stb_wakeup_sources ECU wakeup sources.
 * \name
 *
 * This ECU supports the following wakeup sources:
 * - Level-based, digital wakeup source #TT_STB_WAKEUP_SRC_T15
 * - Edge-based, digital wakeup source #TT_STB_WAKEUP_SRC_WAKEUP_PIN
 * - Wake on CAN #TT_STB_WAKEUP_SRC_CAN2
 * - Wake with RTC date and time
 *
 * The CAN interface supports both, the wakeup pattern and partial networking. For partial networking, the baud rate
 * must be configured using the \e baudrate field of the configuration structure.
 *
 * Only the wakeup source #TT_STB_WAKEUP_SRC_T15 is affected by the \e force override of the \e Shutdown function.
 *
 * \{ */
#define TT_STB_WAKEUP_SRC_T15        0U
#define TT_STB_WAKEUP_SRC_WAKEUP_PIN 1U
#define TT_STB_WAKEUP_SRC_CAN2       2U
#define TT_STB_WAKEUP_SRC_RTC        3U
/* RTC is handled as getter functions, but the testkernel uses this define therefore needs to be 4 */
#define TT_STB_WAKEUP_SRC_MAX 4U
/** \} */

/**
 * \brief Bitfield definition for wakeup sources
 */
typedef union
{
    /**
     * Bitwise access.
     */
    struct
    {
        uint32 t15       : 1; /**< Terminal 15 */
        uint32 wakeupPin : 1; /**< Wakeup pin */
        uint32 can       : 1; /**< CAN2 wakeup */
        uint32 rtc       : 1; /**< RTC wakeup */
    } b;                      /**< Bitwise access */
    uint32 u;                 /**< Unsigned access */
} TtStbWakeupMapType;

#ifdef __cplusplus
}
#endif

#endif /* TT_STB_CFG_H_FILE */
