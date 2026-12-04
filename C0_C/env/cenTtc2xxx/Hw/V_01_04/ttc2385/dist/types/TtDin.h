/**
 * \file TtDin.h
 *
 * \brief Common definitions for Digital Inputs (DINs).
 *
 *
 * \section tt_din_thresholds_default DIN default thresholds values.
 *
 * Except for \ref tt_din_thresholds_stb "standby pins", the following values define the default thresholds for the
 * fields \e .lowMax and \e .highMin for parameters of the type #TtDinThresholdsType.
 *
 * - \e .lowMin  = 0
 * - \e .lowMax  = #TT_DIN_THRESHOLD_LOW_MAX
 * - \e .highMin = #TT_DIN_THRESHOLD_HIGH_MIN
 * - \e .highMax = #TT_DIN_ADC_MV_MAX
 *
 * \note The default limits define a hysteresis.
 *
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_DIN_H_FILE
#define TT_DIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtDinCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief DIN thresholds for the evaluation of the digital level at a voltage input.
 *
 * \anchor tt_din_thresholds
 * The DIN thresholds are valid if the following conditions are met independent of the evaluation mode:
 * - \e highMax >= \e highMin
 * - \e highMax >= \e lowMax
 * - \e highMin >= \e lowMin
 * - \e lowMax >= \e lowMin
 *
 * \section tt_din_hysteresis_mode Hysteresis mode
 *
 * If the bands defined by \e lowMin/lowMax and \e highMin/higMax overlap, i.e., \e lowMax > \e highMin, the digital
 * input level evaluation uses hysteresis to determine the digital level taking into account the history of the input
 * pin's voltage level.
 *
 * \section tt_din_nonhysteresis_mode Non-hysteresis mode
 *
 * If the bands defined by \e lowMin/lowMax and \e highMin/higMax do \b not overlap, i.e., \e lowMax <= \e highMin, the
 * digital level evaluation is based on the input pin's actual voltage level, only.
 *
 * \section tt_din_default_thresholds Default thresholds
 *
 * The I/O Driver provides predefined threshold values for the evaluation of the digital level at voltage inputs.
 * However, the default thresholds are not the same for all pin groups. Refer to
 * \ref tt_din_thresholds_stb "default thresholds for standby pins" for the pin groups \ref tt_t15 and \ref tt_wake_up.
 * For all other pin groups, the \ref tt_din_thresholds_default "default thresholds for I/O pins" apply.
 */
typedef struct
{
    uint16 lowMin;  /**< Minimum threshold for low level interpretation. */
    uint16 lowMax;  /**< Maximum threshold for low level interpretation. */
    uint16 highMin; /**< Minimum threshold for high level interpretation. */
    uint16 highMax; /**< Maximum threshold for high level interpretation. */
} TtDinThresholdsType;

/**
 * \brief DIN level evaluated from voltage input.
 *
 * In \ref tt_din_nonhysteresis_mode "non-hysteresis mode", the value #E_TT_DIN_LEVEL_INVALID is used to indicate that
 * the analog value is between the defined upper and lower band, i.e., between \e lowMax and \e highMin.
 */
typedef enum
{
    E_TT_DIN_LEVEL_MIN = 0U, /**< Input voltage is below the defined minimum \e lowMin (see #TtDinThresholdsType). */
    E_TT_DIN_LEVEL_LOW,      /**< Digital level is \e low. */
    E_TT_DIN_LEVEL_HIGH,     /**< Digital level is \e high. */
    E_TT_DIN_LEVEL_INVALID,  /**< Digital level cannot be evaluated. */
    E_TT_DIN_LEVEL_MAX       /**< Input voltage is above the defined maximum \e highMax (see #TtDinThresholdsType). */
} TtDinLevelType;

#ifdef __cplusplus
}
#endif

#endif /* TT_DIN_H_FILE */
