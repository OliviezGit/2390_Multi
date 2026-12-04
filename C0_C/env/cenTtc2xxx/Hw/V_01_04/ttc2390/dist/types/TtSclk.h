/**
 * \file TtSclk.h
 *
 * \brief Common definitions for the System Clock (SCLK).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SCLK_H_FILE
#define TT_SCLK_H_FILE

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
 * \brief System clock resolution type.
 *
 * The system clocks resolution determines the time difference between two \e consecutive timestamps of the system
 * clock.
 *
 * \note Depending on the system clock resolution, the system clock's tick counter overflows every (2^32)* \e resolution
 *       microseconds. Refer to the \e TicksDiffGet function for more details about overflows.
 *
 * \note The system clock resolution affects the maximum measurable time difference. Refer to #TtSclkTimeDiffType
 *       for details.
 *
 * \attention The system clock resolution also affects the ECU's system load: A higher resolution, i.e., a smaller time
 *            difference between two consecutive timestamps of the system clock, causes a higher system load.
 */
typedef enum
{
    E_TT_SCLK_RESOLUTION_2_56_US,  /**< System clock resolution 2.56 us. */
    E_TT_SCLK_RESOLUTION_40_96_US, /**< System clock resolution 40.96 us. */
    E_TT_SCLK_RESOLUTION_655_36_US /**< System clock resolution 655.36 us. */
} TtSclkResolutionType;

/**
 * \brief System clock timestamp type.
 *
 * A \e timestamp corresponds to the value of the system clock's tick counter at a certain point in time. The unit of a
 * timestamp is _number of ticks_ or simply \e ticks. Since the system clock's tick counter overflows after 2^32 ticks,
 * a timestamp does \b not reflect the \e absolute system time. Timestamps can only be used for \e relative time
 * measurements, i.e., for measuring intervals (see #TtSclkIntervalType).
 */
typedef uint32 TtSclkTimestampType;

/**
 * \brief System clock interval type.
 *
 * An \e interval corresponds to the difference between two timestamps (see #TtSclkTimestampType) and thus its unit is
 * \e ticks. By taking into account the system clock resolution (see #TtSclkResolutionType), an interval can be
 * converted to a time difference in microseconds (see #TtSclkTimeDiffType).
 */
typedef uint32 TtSclkIntervalType;

/**
 * \brief System clock time difference type.
 *
 * A \e time difference corresponds to the number of microseconds that are encompassed by an interval (see
 * #TtSclkIntervalType). The maximum measurable time differences depending on the system clock resolution (see
 * #TtSclkResolutionType) are:
 * - 2.56 us:   _10995_ s,
 * - 40.96 us:  _175921_ s, and
 * - 655.36 us: _2814749_ s.
 */
typedef uint64 TtSclkTimeDiffType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SCLK_H_FILE */
