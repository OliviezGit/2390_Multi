/**
 * \file TtDinCfg.h
 *
 * \brief ECU specific definitions for DIN.
 *
 *
 * \section tt_din_thresholds_stb STB default threshold values.
 *
 * \trace{11114653, Specification}
 * The following values define the defaults for parameters of the type #TtDinThresholdsType for standby pins. Pins of
 * the pin group \ref tt_t15 use the following defaults:
 *
 * - \e .lowMin  = 0
 * - \e .lowMax  = #TT_DIN_THRESHOLD_T15_LOW_MAX
 * - \e .highMin = #TT_DIN_THRESHOLD_T15_HIGH_MIN
 * - \e .highMax = #TT_DIN_STB_HIGH_MAX
 *
 * Pins of the pin group \ref tt_wake_up use the following default values:
 *
 * - \e .lowMin  = 0
 * - \e .lowMax  = #TT_DIN_THRESHOLD_WAKEUP_LOW_MAX
 * - \e .highMin = #TT_DIN_THRESHOLD_WAKEUP_HIGH_MIN
 * - \e .highMax = #TT_DIN_STB_HIGH_MAX
 *
 * \note The value #TT_DIN_STB_HIGH_MAX is used as maximum high value since there is no upper limit on the digital
 *       high level of these pins; the maximum value of the datatype is used.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_DIN_CFG_H_FILE
#define TT_DIN_CFG_H_FILE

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
 * \tracehead{10958863, Specification}
 * \brief Maximum measurable voltage in mV.
 */
#define TT_DIN_ADC_MV_MAX 32000U

/**
 * \tracehead{10958865, Specification}
 * \brief Maximum high level for standby pins.
 *
 * See \ref tt_din_thresholds_stb "STB threshold values". The maximum threshold for a high level interpretation for
 * STB pins exceeds the maximum ADC measurement range. It is therefore set to the datatype's maximum value.
 */
#define TT_DIN_STB_HIGH_MAX (TT_UINT16_MAX)

/**
 * \tracehead{10958867, Specification}
 * \name DIN default thresholds values.
 *
 * The following values are used as \ref tt_din_thresholds_default "default threshold values for DINs".
 *
 * \{ */
#define TT_DIN_THRESHOLD_LOW_MAX  3500U /**< Default maximum voltage in mV for a digital _low_ level. */
#define TT_DIN_THRESHOLD_HIGH_MIN 1500U /**< Default minimum voltage in mV for a digital _high_ level. */
/** \} */

TT_STATIC_ASSERT((TT_DIN_THRESHOLD_LOW_MAX) > (TT_DIN_THRESHOLD_HIGH_MIN), "Hysteresis required");

/**
 * \tracehead{10958869, Specification}
 * \name STB default threshold in mV.
 *
 * These value definition are used as \ref tt_din_thresholds_stb "STB default threshold values" of the type
 * #TtDinThresholdsType.
 *
 * \note The value #TT_DIN_STB_HIGH_MAX is used as maximum high value since there is no upper limit on the digital
 *       high level of these pins; the maximum value of the datatype is used.
 *
 * \{ */
#define TT_DIN_THRESHOLD_T15_LOW_MAX     2500U /**< T15 maximum voltage in mV for a digital _low_ level. */
#define TT_DIN_THRESHOLD_T15_HIGH_MIN    2500U /**< T15 minimum voltage in mV for a digital _high_ level. */
#define TT_DIN_THRESHOLD_WAKEUP_LOW_MAX  2500U /**< WakeUp maximum voltage in mV for a digital _low_ level. */
#define TT_DIN_THRESHOLD_WAKEUP_HIGH_MIN 2500U /**< WakeUp minimum voltage in mV for a digital _high_ level. */
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_DIN_CFG_H_FILE */
