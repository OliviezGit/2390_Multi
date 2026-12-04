/**
 * \file TtAdc.h
 *
 * \brief Common definitions for Analog Digital Converter (ADC) inputs.
 *
 *
 * Using ADC_VIN_x as secondary I/O function
 * -----------------------------------------
 * \anchor tt_adc_vin_secondary
 *
 * For pins that are already initialized for an I/O function that is not \e ADC it is still possible to also read
 * the absolute voltage of the pin using the ADC subsystem by also initializing the pin as \e ADC_VIN_x. E.g., a pin
 * that has been initialized as \e DOP with a call to \e DopInit can also initialize the \e ADC_VIN_x function by
 * calling the \e AdcVinInit function. This allows to subsequently call \e AdcVinGet to read the absolute voltage level
 * at the given pin.
 *
 * The \e ADC_VIN_x I/O function is available for all subsystems using the #TtPinType type. For all of the below
 * subsystems it is possible to also initialize the pin for the \e ADC_VIN_x function:
 *
 * - DOP
 * - PWM
 * - LPO
 * - SENT
 *
 * For all of the below subsystems the \e ADC_VIN_x function is \b automatically initialized by the subsystem when
 * the pin is initialized. For these pins it is therefore \b not possible to call the \e AdcVinInit function; the
 * \e ADC_VIN_x functionality is available immediately after initializing the pin. The function  \e AdcVinGet can
 * therefore be used without a call to \e AdcVinInit:
 *
 * - TIN
 *
 * For all of the below subsystems the \e ADC_VIN_x function is \b automatically initialized by the ADC subsystem.
 * For these pins it is therefore also not possible to call the \e AdcVinInit function; the \e ADC_VIN_x functionality
 * is available immediately. The function  \e AdcVinGet can therefore be used without a call to \e AdcVinInit:
 *
 * - SSP
 *
 * After the secondary function \e ADC_VIN_x is initialized, \e AdcStatusGet can also be called for the given pin but
 * this function will always provide the status #TT_S_OK, see also \ref tt_adc_status "Status values for ADC inputs".
 *
 * \note The subsystem SSP uses the #TtPinType, but for sensor supply pins the absolute voltage measurement is always
 *       initialized and cannot be deinitialized since these pins belong to the \ref tt_adc_vin_default
 *       "pin groups with fixed I/O function ADC_VIN_x".
 *
 * If a pull resistor configuration is available for the primary function \b and for the \e ADC_VIN_x function
 * (see \ref tt_adc_vin_pull "Pull resistor configuration for ADC_VIN_x" below), then the same pull resistor
 * configuration must be passed to \e AdcVinInit.
 *
 *
 * Pull resistor configuration for ADC_VIN_x
 * -----------------------------------------
 * \anchor tt_adc_vin_pull
 *
 * The selectable pull resistor configuration for the pin mode \e ADC_VIN_x depends on the pin group and is configurable
 * to the values specified below:
 *
 * - For \ref tt_adc_4_mode :
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_NO_PULL
 * - For \ref tt_adc_2_mode \b with mounted pull-up resistors:
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_NO_PULL
 * - For \ref tt_tin_sent :
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_STRONG_PULL_UP
 *   - #E_TT_PULL_NO_PULL
 * - For \ref tt_tin_cl :
 *   - #E_TT_PULL_WEAK_PULL_UP
 *   - #E_TT_PULL_WEAK_PULL_DOWN
 *
 * The following pin groups use fixed pull resistors for the \e ADC_VIN_x mode. The pull resistor setting must therefore
 * be set to #E_TT_PULL_NA for the following groups:
 *
 * - \ref tt_adc_2_mode \b without mounted pull-up resistors.
 *
 * For all other groups the corresponding field in the configuration type is ignored and should be set to
 * #E_TT_PULL_NA, but the value is not checked by the driver.
 *
 * For pins that have already been initialized using another subsystem, the pull resistor configuration must match
 * the configuration passed to the primary driver function. E.g., a pin that is initialized for the I/O function
 * \e SENT/SPC must use the same pull configuration for the \e ADC_VIN initialization. See also,
 * \ref tt_adc_vin_secondary "Using ADC_VIN_x as secondary I/O function".
 *
 * \attention Configuring the pull resistor #E_TT_PULL_WEAK_PULL_UP for pins of the pin group \ref tt_adc_4_mode is
 *            equivalent to initializing the pin for resistive measurements. This mode must not be used for safety-
 *            related purposes.
 *
 *
 * Pin groups with fixed I/O function ADC_VIN_x
 * --------------------------------------------
 * \anchor tt_adc_vin_default
 *
 * For the following pin groups the I/O function \e ADC_VIN_x for absolute voltage measurement is automatically
 * initialized by the I/O Driver with the corresponding voltage range. The ADC initialization functions cannot be called
 * for these pin groups.
 *
 * - \ref tt_bat_power
 * - \ref tt_bat_cpu
 * - \ref tt_t15
 * - \ref tt_wake_up
 * - \ref tt_ssp_5v
 * - \ref tt_ssp_var
 *
 * The status sticky time for the battery voltage supply pins \ref tt_bat_cpu and \ref tt_bat_power is fixed to 1000 ms.
 *
 *
 * Status sticky time
 * --------------------------
 * \anchor tt_adc_sticky_time
 *
 * The field \e statusStickyTime of the corresponding configuration type configures the time in ms for which a status
 * persists until it is healed again. The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer
 * to \ref doc_ref "[FAM-SWM]" for more information.
 *
 * The status sticky time is only available for the following pin groups. For all other groups the corresponding field
 * in the configuration type is ignored and should be set to _0_.
 *
 * - \ref tt_adc_4_mode
 *
 *
 * User selectable runtime tests
 * -----------------------------
 * \anchor tt_adc_test_enable
 *
 * The field \e testEnable of the corresponding configuration type enables/disables additional runtime checks:
 * - #TT_FALSE disables the user selectable runtime checks.
 * - #TT_TRUE enables the user selectable runtime checks (any value unequal #TT_FALSE is interpreted as #TT_TRUE).
 *
 * The main purpose of the user selectable runtime tests is to detect stuck-at-low or stuck-at-high conditions inside
 * the ECU. Enabling this feature is mandatory for using pins of group \ref tt_adc_4_mode for safety-related purposes
 * (refer to\ref doc_ref "[FAM-SM]"). These tests are only available for the following pin groups. For all other groups
 * the corresponding field in the configuration type is ignored and should be set to #TT_FALSE.
 *
 * - \ref tt_adc_4_mode
 *
 *
 * Status values for ADC inputs
 * ----------------------------
 * \anchor tt_adc_status
 *
 * **Overload protection**
 *
 * The overload protection mechanism implemented by the I/O Driver can lead to the following status values:
 * - #TT_S_ADC_PROT_ACTIVE
 * - #TT_S_ADC_PROT_REENABLE
 * - #TT_S_ADC_PROT_PERMANENT_OFF
 *
 * The status values determined by the overload protection mechanism are prioritized over all others and only reported
 * for the following pins:
 * - Pins from any pin group initialized for \b current measurement using the function \b AdcCinInit.
 *
 * **Runtime tests**
 *
 * The mode check mechanism implemented by the I/O driver can lead to the following status values. They are reported
 * regardless of whether or not \ref tt_adc_test_enable "user selectable runtime tests" are enabled:
 * - #TT_S_ADC_SWITCH_CHECK_PERIODIC
 *
 * The status values determined by the mode check mechanism indicate that the input is in an invalid state and therefore
 * any values read using the \e Get function must be discarded. The runtime tests check that the mode of the input did
 * not change (meaning the configuration switches did not change their state) during runtime and therefore still match
 * the configuration that has been set during the initialization of the pin. The respective status values are
 * prioritized over #TT_S_ADC_LIMIT_MIN and #TT_S_ADC_LIMIT_MAX and only reported for the following pins:
 * - Pins of the pin group \ref tt_adc_4_mode initialized in any mode.
 *
 * The user selectable runtime tests implemented by the I/O driver can lead to the status values listed below. They are
 * reported only in case \ref tt_adc_test_enable "user selectable runtime tests" are enabled:
 * - #TT_S_ADC_LIMIT_MIN
 * - #TT_S_ADC_LIMIT_MAX
 *
 * The severity of the user selectable runtime tests depends on the application use case. The status values associated
 * with these tests are only reported for the following pins:
 * - Pins of the pin group \ref tt_adc_4_mode initialized for \b current measurement using the function \b AdcCinInit.
 * - Pins of the pin group \ref tt_adc_4_mode initialized for \e absolute voltage measurement using the function
 *   \b AdcVinInit with no pull resistor, i.e., an #TtAdcVinCfgType with \e cfg.pull set to #E_TT_PULL_NO_PULL.
 * - Pins of the pin group \ref tt_adc_4_mode initialized for \e ratiometric voltage measurement using the function
 *   \b AdcRatInit.
 *
 * \note For pins where the mode \e ADC_VIN_x is used as secondary function, e.g., for a pin initialized as \e DOP with
 *       a subsequent call to \e AdcVinInit, the status will always be #TT_S_OK since in \e ADC_VIN_x mode only the pin
 *       group \ref tt_adc_4_mode provides additional status values, and pins of the pin group \ref tt_adc_4_mode can
 *       only be used as ADC inputs.
 *
 * **Battery voltage**
 *
 * The battery voltage supply pins \ref tt_bat_cpu and \ref tt_bat_power are pre-initialized by the I/O Driver (cf.
 * \ref tt_adc_vin_default "pin groups with fixed I/O function ADC_VIN_x") and use the following status values to
 * indicate that the voltage is outside the valid operating range defined for the ECU:
 * - #TT_S_ADC_LIMIT_MIN
 * - #TT_S_ADC_LIMIT_MAX.
 *
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_ADC_H_FILE
#define TT_ADC_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPin.h"
#include "TtPull.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief ADC VIN voltage ranges.
 *
 * \note See also, #TtAdcVinCfgType.
 */
typedef enum
{
    E_TT_ADC_RANGE_5V,  /**< Voltage range [0,  5] V. */
    E_TT_ADC_RANGE_32V, /**< Voltage range [0, 32] V. */
    E_TT_ADC_RANGE_NA   /**< Value for pins that do not have a configurable voltage range. */
} TtAdcRangeType;

/**
 * \brief Voltage input configuration.
 *
 * ## Input range
 *
 * The field \e range configures the voltage range that is used by the I/O Driver for the given voltage input. This
 * field is configurable for all pin groups that support multiple \e ADC_VIN_x pin functions. E.g., pins of a pin
 * group may support both, \e ADC_VIN_5V and \e ADC_VIN_32V. The matching range definitions from #TtAdcRangeType can
 * be used to configure the respective function.
 *
 * Please refer to \ref doc_ref "[FAM-SWM]" for information about the available pin function for each pin group.
 * For any pin group that does not support different range settings the field is ignored.
 *
 * \note Choosing a lower input range increases the resolution and therefore accuracy of the values read using the
 *       corresponding \e VinGet function.
 */
typedef struct
{
    uint16 statusStickyTime; /**< See \ref tt_adc_sticky_time "Status sticky time". */
    TtPullType pull;         /**< See \ref tt_adc_vin_pull "Pull resistor configuration for ADC_VIN_x". */
    TtAdcRangeType range;    /**< Input range configuration. */
    boolean testEnable;      /**< See \ref tt_adc_test_enable "user selectable runtime tests". */
} TtAdcVinCfgType;

/**
 * \brief Ratiometric input configuration.
 */
typedef struct
{
    uint16 statusStickyTime; /**< See \ref tt_adc_sticky_time "Status sticky time". */
    boolean testEnable;      /**< See \ref tt_adc_test_enable "user selectable runtime tests". */
} TtAdcRatCfgType;

/**
 * \brief Current input configuration.
 */
typedef struct
{
    uint16 statusStickyTime; /**< See \ref tt_adc_sticky_time "Status sticky time". */
    boolean testEnable;      /**< See \ref tt_adc_test_enable "user selectable runtime tests". */
} TtAdcCinCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_ADC_H_FILE */
