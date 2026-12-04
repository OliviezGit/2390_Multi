/**
 * \file TtRtc.h
 *
 * \brief Common definitions for RTC
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_RTC_H_FILE
#define TT_RTC_H_FILE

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
 * \brief RTC date and time type.
 */
typedef struct
{
    uint8 second;  /**< Second in range [0 to 59]. */
    uint8 minute;  /**< Minute in range [0 to 59]. */
    uint8 hour;    /**< Hour in range [0 to 23]. */
    uint8 day;     /**< Day in range [1 to 31]. */
    uint8 weekday; /**< Weekday in range [0 to 6]. 0 equals Sunday. */
    uint8 month;   /**< Month in range [1 to 12]. */
    uint8 year;    /**< Year in range [0 to 99]. 0 equals 2000. */
} TtRtcDateTimeType;

#ifdef __cplusplus
}
#endif

#endif /* TT_RTC_H_FILE */
