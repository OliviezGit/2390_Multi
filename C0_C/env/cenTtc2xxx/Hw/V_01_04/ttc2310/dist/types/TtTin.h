/**
 * \file TtTin.h
 *
 * \brief Common definitions for Timer Inputs (TINs).
 *
 * Pull resistor configuration for TIN
 * -----------------------------------
 * \anchor tt_tin_pull
 *
 * The selectable pull resistor configuration depends on the pin group and is configurable to the values specified
 * below. For pin groups that are not listed below, the corresponding field in the configuration type is ignored and
 * should be set to #E_TT_PULL_NA (the value is not checked by the driver).
 *
 * - For \ref tt_tin_sent :
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_STRONG_PULL_UP
 * - For \ref tt_tin_cl :
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_WEAK_PULL_DOWN
 *   - #E_TT_PULL_CURRENT_LOOP
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_TIN_H_FILE
#define TT_TIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"
#include "TtPull.h"
#include "TtTinCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief TIN resolution.
 */
typedef enum
{
    E_TT_TIN_RESOLUTION_0_125_US, /**< Resolution 0.125 us (lowest frequency 0.4768 Hz). */
    E_TT_TIN_RESOLUTION_1_0_US    /**< Resolution 1 us (lowest frequency 0.0596 Hz). */
} TtTinResolutionType;

/**
 * \brief TIN configuration for period and pulse-width measurement.
 *
 * ## Signal polarity
 *
 * The signal polarity defines the edges is used for the measurements:
 * - #TT_FALSE: Low-time measurement (falling to falling edge).
 * - #TT_TRUE:  High-time measurement (rising to rising edge).
 *
 * ## Capture count
 *
 * The capture count \e captureCount specifies the number consecutive measurement samples that are provided by the
 * \e PwdGet function. This value must be in the range [1, #TT_TIN_NUM_SAMPLES]. The field is only used by the
 * following pin groups; for all other pin groups the field is ignored (only the upper range #TT_TIN_NUM_SAMPLES is
 * still checked but a value of _0_ is allowed in that case):
 *
 * - \ref tt_tin_cl
 * - \ref tt_tin_sent
 */
typedef struct
{
    TtPullType pull;                /**< See \ref tt_tin_pull "Pull resistor configuration for TIN". */
    TtTinResolutionType resolution; /**< Timer resolution. */
    boolean polarity;               /**< Signal polarity. */
    uint8 captureCount;             /**< Number of consecutive measurements to capture. */
} TtTinPwdCfgType;

/**
 * \brief TIN result type for period and pulse-width measurements.
 *
 * The resolution of the values depends on the configuration of the field \e resolution in #TtTinPwdCfgType passed to
 * the corresponding initialization function.
 *
 * \note For faster \e memcpy operations the result type is aligned to the CPU byte alignment boundary for double-words.
 */
typedef struct
{
    uint32 period;     /**< Period time. */
    uint32 pulseWidth; /**< Pulse-width. */
} __attribute__((aligned(TT_CPU_DWORD_ALIGN))) TtTinResultType;

/**
 * \brief Counter input counting modes.
 *
 * The counter is incremented by \e one depending on the mode and the transition of the input signal:
 * - #E_TT_TIN_CNT_RISING for every transition from \e low to \e high.
 * - #E_TT_TIN_CNT_FALLING for every transition from \e high to \e low.
 * - #E_TT_TIN_CNT_BOTH for every transition from \e low to \e high \b and for every transition from \e high to \e low.
 */
typedef enum
{
    E_TT_TIN_CNT_RISING,  /**< Count rising edges. */
    E_TT_TIN_CNT_FALLING, /**< Count falling edges. */
    E_TT_TIN_CNT_BOTH     /**< Count \e both, rising and falling edges. */
} TtTinCntType;

/**
 * \brief TIN configuration for counter inputs.
 */
typedef struct
{
    TtPullType pull;      /**< See \ref tt_tin_pull "Pull resistor configuration for TIN". */
    TtTinCntType cntMode; /**< Counter mode. */
} TtTinCntCfgType;

/**
 * \brief Incremental interface counting modes.
 */
typedef enum
{
    E_TT_TIN_INC_CNT_A,   /**< Count rising and falling edges on input A. */
    E_TT_TIN_INC_CNT_B,   /**< Count rising and falling edges on input B. */
    E_TT_TIN_INC_CNT_BOTH /**< Count rising and falling edges on \e both inputs. */
} TtTinIncCntType;

/**
 * \brief Incremental interface input configuration.
 */
typedef struct
{
    TtPullType pull;         /**< See \ref tt_tin_pull "Pull resistor configuration for TIN". */
    TtTinIncCntType cntMode; /**< Incremental interface counter mode. */
} TtTinIncCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_TIN_H_FILE */
