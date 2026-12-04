/**
 * \file IoDin.h
 *
 * \brief I/O Digital Input (DIN) subsystem.
 *
 * The I/O subsystem DIN determines the digital level from the measured voltage level of a pin using configurable
 * voltage thresholds.
 *
 *
 * Concept
 * =======
 *
 * The \e DIN_x I/O functions (see below) are software functions that evaluate absolute voltage measurements and
 * interpret them as digital levels. This subsystem is therefore only a facade for the corresponding ADC I/O functions,
 * e.g., \e ADC_VIN_5V.
 *
 * The main functionality provided by this subsystem is #IoDinGet, which retrieves the absolute voltage level at the
 * given pin and interprets it as digital level according to the given parameters. The functions #IoDinInit and
 * #IoDinDeInit simply call the documented functions from the \ref IoAdc.h subsystem.
 *
 *
 * ECU initialization
 * ==================
 *
 * DINs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to
 * initialize and use a DIN independent of the ECU state.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10472404, Specification} \sis
 * The I/O Digital Input (DIN) subsystem is a facade for the corresponding ADC I/O functions \e ADC_VIN_x and is
 * therefore subject to ownership checks defined in the I/O ADC subsystem.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - DIN_5V
 * - DIN_32V
 *
 * \trace{8119963, Specification} \process
 * \e IoDin is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DIN_H_FILE
#define IO_DIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtAdc.h"
#include "TtDin.h"
#include "TtError.h"
#include "TtPin.h"
#include "TtPull.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5230869, Specification} \sis
 * \brief Initializes the given pin as digital input.
 *
 * This function is a facade for the function #IoAdcVinInit; this function only calls #IoAdcVinInit with the provided
 * parameters. Please refer to #IoAdcVinInit for details.
 */
TtErrorType IoDinInit(TtPinType pin, TtAdcVinCfgType const *const cfg);

/**
 * \tracehead{5230871, Specification} \sis
 * \brief Retrieves the digital level at the given pin with respect to the given voltage thresholds.
 *
 * This function can be called for all pins that support absolute voltage measurement via the function #IoAdcVinGet.
 * Please refer to \ref IoAdc.h for more details.
 *
 * If \ref tt_din_hysteresis_mode "hysteresis mode" is active, i.e., \e thresholds.lowMax > \e thresholds.highMin, the
 * digital level is evaluated with respect to the previously retrieved digital level. The previously retrieved digital
 * level must be passed to \e level.
 *
 * \par Default thresholds
 *      If the parameter \e thresholds is not given, \ref tt_din_default_thresholds "predefined threshold values" are
 *      used by the I/O Driver to interpret the digital level at the given pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin for digital input from one of the following pin groups:
 *                         - \ref tt_t15
 *                         - \ref tt_wake_up
 *                         - \ref tt_adc_4_mode
 *                         - \ref tt_adc_2_mode
 *                         - \ref tt_tin_sent
 *                         - \ref tt_tin_cl
 *                         - \ref tt_dop_hs_4a_cs_lpo
 *                         - \ref tt_pwm_hs_4a_cm_fm
 *                         - \ref tt_dop_hs_4a_cs_fm
 *                         - \ref tt_pwm_ls_4a_cm
 *                         - \ref tt_pwm_ls_4a_cm_fm
 *                         - \ref tt_dop_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cs
 *                         - \ref tt_pwm_hs_8a_cm_fm
 *                         - \ref tt_eso_in
 *                         - \ref tt_eso_out
 *                         - \ref tt_ssp_5v
 *                         - \ref tt_ssp_var
 *                         - \ref tt_bat_cpu
 *                         - \ref tt_bat_power
 * \param [in] thresholds  Voltage thresholds to determine the digital level. [optional]
 * \param [inout] level    Digital level evaluated from the input voltage (set as output _[out]_). For
 *                         \ref tt_din_hysteresis_mode "hysteresis mode" the digital level evaluated by the previous
 *                         function call must be passed as input _[in]_.
 * \param [out] timestamp  Timestamp in milliseconds of retrieved digital level. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin or driver tasks have not been initialized before.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the passed voltage thresholds are \ref tt_din_thresholds "invalid".
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDinGet(
    TtPinType pin, TtDinThresholdsType const *const thresholds, TtDinLevelType *const level, uint32 *const timestamp);

/**
 * \tracehead{5230873, Specification} \sis
 * \brief Deinitializes the given pin.
 *
 * This function is a facade for the function #IoAdcDeInit; this function only calls #IoAdcDeInit with the provided
 * parameters. Please refer to #IoAdcDeInit for details.
 */
TtErrorType IoDinDeInit(TtPinType pin);

#ifdef __cplusplus
}
#endif

#endif /* IO_DIN_H_FILE */
