/**
 * \file TtDop.h
 *
 * \brief Common definitions for Digital Outputs (DOPs).
 *
 * Current measurement for DOPs {#tt_dop_cm}
 * =========================================
 *
 * The current measurement of the digital \b high-side outputs is only an inaccurate indication. The values are not
 * averaged and the measurement on these outputs cannot handle alternating/periodic current profiles. The current
 * measurement of digital \b low-side outputs is accurate:
 *
 * - For high-side DOPs the current value contains a non-averaged current value only.
 * - For low-side DOPs the current value is determined by the moving average over the configured period time.
 *
 * When using digital high-side outputs in combination with low-side PWM outputs the current measurement of the digital
 * high-side output \b cannot be used, neither for current control, nor for plausibilization of current values measured
 * on the PWM low-side output. See also, \ref doc_ref "[FAM-SYSM]".
 *
 * Diagnosis of DOPs
 * =================
 * \anchor tt_dop_diag
 *
 * For digital outputs, certain load scenarios can only be detected if the output is \b off and depending on the
 * output type (high-side or low-side), certain values are not available.
 *
 * For \b high-side outputs the load scenarios #TT_S_DOP_SHORT_BAT and #TT_S_DOP_OPEN_LOAD can only be detected
 * if the output is off. The status \b #TT_S_DOP_SHORT_GND is not available for high-side DOPs since it is superseded by
 * the output protection #TT_S_DOP_PROT_ACTIVE.
 *
 * For \b low-side outputs the load scenarios #TT_S_DOP_SHORT_GND and #TT_S_DOP_OPEN_LOAD can only be detected
 * if the output is off. The status \b #TT_S_DOP_SHORT_BAT is not available for low-side DOPs since it is superseded by
 * the output protection #TT_S_DOP_PROT_ACTIVE.
 *
 * \note Thus, in order to diagnose any of #TT_S_DOP_SHORT_BAT, #TT_S_DOP_SHORT_GND and #TT_S_DOP_OPEN_LOAD (the
 *       available values depend on the output type and the pull resistor configuration), the application must turn off
 *       the DOP and wait until the reported status is no longer #TT_S_DOP_BUSY. The driver cannot diagnose any of those
 *       conditions while the output is on. If the output is switched on during diagnosis, the diagnosis is aborted.
 *
 * \note The status #TT_S_DOP_OPEN_LOAD is only available if the pull resistor for open-load diagnosis is enabled.
 *       See #TtDopCfgType.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_DOP_H_FILE
#define TT_DOP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPin.h"
#include "TtPtypes.h"
#include "TtPull.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief DOP configuration parameters.
 *
 * ## Status sticky time
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 *
 * ## Redundant shut-off pin
 *
 * For the application controlled redundant shut-off path of a safety-related high-side DOP, the field \e rsoPin
 * must be set to the connected low-side output. This field is only used for \b high-side digital outputs, for low-side
 * outputs this option is not used and must be set to #TT_PIN_NA.
 *
 * When activating loads the application software must follow the following sequence:
 * - enable the \e rsoPin,
 * - enable the high-side output.
 *
 * When deactivating loads the application software must follow the following sequence:
 * - disable the high-side output,
 * - disable the \e rsoPin.
 *
 * From a safety perspective disabling the \e rsoPin is required if controlling the high-side output fails due to an
 * internal fault or an externally applied voltage.
 *
 * The field \e rsoPin is ignored entirely if output tests are disabled, see #TtEcuCfgType.
 *
 * ## Pull resistor configuration
 *
 * The selectable pull resistor configuration depends on the pin group and is configurable to the values specified
 * below. For pin groups that are not listed below, the corresponding field in the configuration type is ignored and
 * should be set to #E_TT_PULL_NA (the value is not checked by the driver).
 *
 * - For \ref tt_dop_hs_4a_cs_lpo and \ref tt_dop_hs_4a_cs_fm :
 *   - #E_TT_PULL_WEAK_PULL_UP: Pull-up for \e open-load diagnosis is \e enabled.
 *   - #E_TT_PULL_NO_PULL:      Pull-up for \e open-load diagnosis is \e disabled.
 *
 * \note Enabling the pull-up resistor #E_TT_PULL_WEAK_PULL_UP enables open-load diagnosis on the output. Disabling the
 *       pull-up resistor using #E_TT_PULL_NO_PULL allows to drive low power LEDs (but still allows to diagnose short-
 *       to-battery conditions). An active pull-up resistor might supply a low power LED with enough current to let it
 *       glow even if the output stage is switched off.
 */
typedef struct
{
    uint16 statusStickyTime; /**< Time in milliseconds a status persists until it is healed. */
    TtPinType rsoPin;        /**< Connected low-side output for application controlled redundant shut-off path. */
    TtPullType pull;         /**< Pull resistor configuration. */
} TtDopCfgType;

/**
 * \brief DOP configuration parameters for extended functionality that allows configuration of current measurement.
 *
 * ## Period time
 *
 * The field \e period configures the period time for current measurement. Values can be selected according to the
 * following step size:
 * - In the range [ 1000 ..  5000] us in steps of 250 us
 * - In the range [ 5000 .. 10000] us in steps of 500 us
 * - In the range [10000 .. 20000] us in steps of 1000 us
 */
typedef struct
{
    uint32 period;           /**< Period time in microseconds for current measurement. */
    uint16 statusStickyTime; /**< Time in milliseconds a status persists until it is healed, see #TtDopCfgType. */
} TtDopPeriodCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_DOP_H_FILE */
