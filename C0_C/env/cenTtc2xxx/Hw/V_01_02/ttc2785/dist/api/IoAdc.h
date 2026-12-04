/**
 * \file IoAdc.h
 *
 * \brief I/O Analog Digital Converter (ADC) subsystem.
 *
 * This I/O subsystem retrieves ADC values. It also offers an input protection against current overload.
 *
 *
 * ECU initialization
 * ==================
 *
 * ADC inputs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to
 * initialize and use an ADC input independent of the ECU state.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10283168, Specification} \sis
 * The I/O Analog Digital Converter (ADC) subsystem uses \ref io_drv_docs_owner "explicit ownership" to ensure freedom
 * from interference for ADC inputs.
 *
 * \note Ownership is only checked by #IoAdcDeInit, #IoAdcStatusReset and the \e Init functions. For all other \e Get
 *       functions the ownership does not need to be checked since those functions do not modify any resources.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - ADC_RAT_5V
 * - ADC_VIN_5V
 * - ADC_VIN_32V
 * - ADC_CIN_25mA
 * - ADC_CIN_CL_25mA
 * - ADC_RIN_100K
 * - ADC_RIN_100K_HP
 *
 * \trace{8119767, Specification} \process
 * \e IoAdc is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_ADC_H_FILE
#define IO_ADC_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtAdc.h"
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
 * \tracehead{4823774, Specification} \sis
 * \brief Initializes a pin as ADC for absolute voltage measurement.
 *
 * This function can also be used to initialize the absolute voltage readings for pins that have already been
 * initialized using a subsystem using the #TtPinType, see \ref tt_adc_vin_secondary
 * "Using ADC_VIN_x as secondary I/O function". E.g., if this function is called for a pin that has been initialized as
 * DOP, the absolute voltage at the pin can then be read using #IoAdcVinGet.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_adc_4_mode
 *                  - \ref tt_adc_2_mode
 *                  - \ref tt_tin_sent
 *                  - \ref tt_tin_cl
 *                  - \ref tt_dop_hs_4a_cs_lpo
 *                  - \ref tt_pwm_hs_4a_cm_fm
 *                  - \ref tt_dop_hs_4a_cs_fm
 *                  - \ref tt_pwm_ls_4a_cm
 *                  - \ref tt_pwm_ls_4a_cm_fm
 *                  - \ref tt_dop_ls_4a_cm
 *                  - \ref tt_dop_ls_4a_cs
 *                  - \ref tt_pwm_hs_8a_cm_fm
 *                  - \ref tt_eso_in
 *                  - \ref tt_eso_out
 * \param [in] cfg  Voltage input configuration. See #TtAdcVinCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * Diagnostics for ADC inputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * For pins that have already been initialized by another subsystem only the owning task is allowed to also initialize
 * the absolute voltage measurement using this function. For any task that is not the owner of such a pin this function
 * returns #TT_E_NOT_THE_OWNER, cf. \ref io_pin_ownership_multiple.
 *
 * For any \e pin of the pin group \ref tt_adc_4_mode with the pull resistor configuration \e cfg.pull "weak pull-up"
 * #E_TT_PULL_WEAK_PULL_UP, the user selectable runtime tests must be disabled by configuring \e cfg.testEnable to
 * #TT_FALSE or this function returns #TT_E_INVALID_PARAMETER.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For certain pin groups the I/O Driver automatically initializes absolute voltage measurements, refer to
 *       \ref tt_adc_vin_default "Pin groups with fixed I/O function ADC_VIN_x".
 *
 * \note For pins that have been successfully initialized using either this function, #IoAdcRatInit, #IoAdcCinInit or
 *       #IoAdcRinInit the function #IoAdcVinGet can be used to read the absolute input voltage at the connector pin.
 *
 * \attention Configuring a weak pull-up #E_TT_PULL_WEAK_PULL_UP on pins of the pin group \ref tt_adc_4_mode is
 *            equivalent to initializing them in the resistive mode (refer to #IoAdcRinInit). This mode must not be
 *            used for safety-related purposes and the parameter \e cfg.testEnable must be set to #TT_FALSE.
 */
TtErrorType IoAdcVinInit(TtPinType pin, TtAdcVinCfgType const *const cfg);

/**
 * \tracehead{4823779, Specification} \sis
 * \brief Initializes a pin as ADC for ratiometric measurement.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_adc_4_mode
 *                  - \ref tt_adc_2_mode
 *                  - \ref tt_pwm_ls_4a_cm
 *                  - \ref tt_pwm_ls_4a_cm_fm
 *                  - \ref tt_dop_ls_4a_cm
 *                  - \ref tt_dop_ls_4a_cs
 * \param [in] ssp  Used sensor supply:
 *                  - \ref tt_ssp_5v
 * \param [in] cfg  Ratiometric input configuration. See #TtAdcRatCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * Diagnostics for ADC inputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For pins that have been successfully initialized using this function the following interfaces can be used to
 *       read the input value at the connector pin:
 *         - #IoAdcRatGet: Input voltage at the pin, proportional to the corresponding sensor supply.
 *         - #IoAdcVinGet: Absolute voltage at the pin.
 */
TtErrorType IoAdcRatInit(TtPinType pin, TtPinType ssp, TtAdcRatCfgType const *const cfg);

/**
 * \tracehead{4823783, Specification} \sis
 * \brief Initializes a pin as ADC for current measurement.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_adc_4_mode
 *                  - \ref tt_tin_cl
 * \param [in] cfg  Current input configuration. See #TtAdcCinCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * Diagnostics for ADC inputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For pins that have been successfully initialized using this function the following interfaces can be used to
 *       read the input value at the connector pin:
 *         - #IoAdcCinGet: Current value at the input.
 *         - #IoAdcVinGet: Absolute voltage at the pin.
 */
TtErrorType IoAdcCinInit(TtPinType pin, TtAdcCinCfgType const *const cfg);

/**
 * \tracehead{4823787, Specification} \sis
 * \brief Initializes a pin as ADC for resistive measurement.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_adc_4_mode
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention Analog inputs in resistance measurement mode must not be used for safety-related applications.
 *
 * \note For pins that have been successfully initialized using this function the following interfaces can be used to
 *       read the input value at the connector pin:
 *         - #IoAdcRinGet: Resistance at the input.
 *         - #IoAdcVinGet: Absolute voltage at the pin.
 */
TtErrorType IoAdcRinInit(TtPinType pin);

/**
 * \tracehead{4823795, Specification} \sis
 * \brief Deinitializes the given ADC pin.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_adc_4_mode
 *                  - \ref tt_adc_2_mode
 *                  - \ref tt_tin_sent
 *                  - \ref tt_tin_cl
 *                  - \ref tt_dop_hs_4a_cs_lpo
 *                  - \ref tt_pwm_hs_4a_cm_fm
 *                  - \ref tt_dop_hs_4a_cs_fm
 *                  - \ref tt_pwm_ls_4a_cm
 *                  - \ref tt_pwm_ls_4a_cm_fm
 *                  - \ref tt_dop_ls_4a_cm
 *                  - \ref tt_dop_ls_4a_cs
 *                  - \ref tt_pwm_hs_8a_cm_fm
 *                  - \ref tt_eso_in
 *                  - \ref tt_eso_out
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the pin.
 *                                  See also, \ref io_pin_ownership.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Pin groups that are automatically initialized for absolute voltage measurement by the I/O Driver cannot
 *       be deinitialized. Refer to \ref tt_adc_vin_default "Pin groups with fixed I/O function ADC_VIN_x".
 *
 * \note The function #IoAdcVinInit can be called for pins that are already initialized by another subsystem (refer to
 *       the documentation of #IoAdcVinInit). The ownership of the pin, however, will only be released once both, this
 *       function and the deinitialization function of the other subsystem have been called. See also,
 *       \ref io_pin_ownership_multiple.
 */
TtErrorType IoAdcDeInit(TtPinType pin);

/**
 * \tracehead{4823776, Specification} \sis
 * \brief Retrieves the absolute voltage value of the given ADC pin.
 *
 * This function provides the absolute voltage at the connector pin regardless of the ADC initialization function
 * that has been called for the pin, including \ref tt_adc_vin_default "pin groups with fixed I/O function ADC_VIN_x".
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin from one of the following pin groups:
 *                         - \ref tt_adc_4_mode
 *                         - \ref tt_adc_2_mode
 *                         - \ref tt_tin_sent
 *                         - \ref tt_tin_cl
 *                         - \ref tt_dop_hs_4a_cs_lpo
 *                         - \ref tt_pwm_hs_4a_cm_fm
 *                         - \ref tt_dop_hs_4a_cs_fm
 *                         - \ref tt_pwm_ls_4a_cm_fm
 *                         - \ref tt_pwm_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cs
 *                         - \ref tt_pwm_hs_8a_cm_fm
 *                         - \ref tt_ssp_5v
 *                         - \ref tt_ssp_var
 *                         - \ref tt_t15
 *                         - \ref tt_wake_up
 *                         - \ref tt_eso_in
 *                         - \ref tt_eso_out
 *                         - \ref tt_bat_power
 *                         - \ref tt_bat_cpu
 * \param [out] value      Absolute voltage value in mV.
 * \param [out] timestamp  Timestamp in ms. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized for any ADC measurement mode.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoAdcVinGet(TtPinType pin, uint32 *const value, uint32 *const timestamp);

/**
 * \tracehead{4823781, Specification} \sis
 * \brief Retrieves the ratiometric measurement value of the given ADC pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin from one of the following pin groups:
 *                         - \ref tt_adc_4_mode
 *                         - \ref tt_adc_2_mode
 *                         - \ref tt_pwm_ls_4a_cm
 *                         - \ref tt_pwm_ls_4a_cm_fm
 *                         - \ref tt_dop_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cs
 * \param [out] value      Voltage in mV normalized with the sensor supply voltage, e.g, the proportional value of the
 *                         input voltage to sensor supply voltage chosen in #IoAdcRatInit. See \ref doc_ref "[FAM-SWM]".
 * \param [out] timestamp  Timestamp in ms. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized for ratiometric measurement mode.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoAdcRatGet(TtPinType pin, uint32 *const value, uint32 *const timestamp);

/**
 * \tracehead{4823785, Specification} \sis
 * \brief Retrieves the current value of the given ADC pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin from one of the following pin groups:
 *                         - \ref tt_adc_4_mode
 *                         - \ref tt_tin_cl
 * \param [out] value      Current value in uA.
 * \param [out] timestamp  Timestamp in ms. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized for current measurement mode.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoAdcCinGet(TtPinType pin, uint32 *const value, uint32 *const timestamp);

/**
 * \tracehead{4823789, Specification} \sis
 * \brief Retrieves the resistance value of the given ADC pin.
 *
 * This function can also be used to read the resistance value for any \e pin of the pin group \ref tt_adc_4_mode
 * that has been initialized using #IoAdcVinInit with the pull resistor configuration \e cfg.pull "weak pull-up"
 * #E_TT_PULL_WEAK_PULL_UP.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin from one of the following pin groups:
 *                         - \ref tt_adc_4_mode
 * \param [out] value      Resistance value in Ohm.
 * \param [out] timestamp  Timestamp in ms. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized for resistive measurement mode.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention Analog inputs in resistance measurement mode must not be used for safety-related applications.
 */
TtErrorType IoAdcRinGet(TtPinType pin, uint32 *const value, uint32 *const timestamp);

/**
 * \tracehead{4823793, Specification} \sis
 * \brief Retrieves the board temperature.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] value      Temperature value in 1/10 degree celsius steps.
 * \param [out] timestamp  Timestamp in ms. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK            Everything OK.
 * \retval #TT_E_NULL_POINTER  Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The board temperature measurement is initialized automatically by the I/O Driver, see also
 *       \ref tt_adc_vin_default "Pin groups with fixed I/O function ADC_VIN_x".
 */
TtErrorType IoAdcBoardTempGet(sint32 *const value, uint32 *const timestamp);

/**
 * \tracehead{4823791, Specification} \sis
 * \brief Resets permanent status values determined during runtime associated with the given ADC pin.
 *
 * The following status values can be reset:
 * - #TT_S_ADC_PROT_REENABLE
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin             ECU connector pin from one of the following pin groups:
 *                             - \ref tt_adc_4_mode
 *                             - \ref tt_tin_cl
 * \param [out] overloadCount  Number of occurred overloads [optional]. Up to 10 overloads can be reset. With the 11th
 *                             overload, the returned value is 11 and the returned error code is #TT_E_SEQUENCE_ERROR.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The status of the pin cannot be reset (e.g., protection reset impossible).
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * The output parameter \e overloadCount, if provided, is also set to the number of occurred overloads if this
 * function returns #TT_E_SEQUENCE_ERROR. Thus, even if it is not possible to reset the status this function provides
 * the number of overloads.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function is only relevant for analog inputs in current measurement mode (initialized using #IoAdcCinInit)
 *       since the status value #TT_S_ADC_PROT_REENABLE is only reported for that configuration. See also,
 *       \ref tt_adc_status "Status values for ADC inputs"
 *
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoAdcStatusGet,
 *       and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a single message to
 *       reset a specific status value does not increase the OS overhead noticeably, however, cyclically calling this
 *       function does. See also, \ref doc_ref "[FAM-SWM]".
 */
TtErrorType IoAdcStatusReset(TtPinType pin, uint8 *const overloadCount);

/**
 * \tracehead{5173807, Specification} \sis
 * \brief Retrieves the status of the given ADC pin.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_ADC_PROT_ACTIVE:
 *            Pin is disabled due to overload protection. Overload protection is active, but protection reset is not
 *            yet possible.
 *      - #TT_S_ADC_PROT_REENABLE:
 *            Pin is disabled due to overload protection. Protection reset is now possible by calling
 *            #IoAdcStatusReset.
 *      - #TT_S_ADC_PROT_PERMANENT_OFF:
 *            Pin is disabled due to overload protection. Protection reset is not possible any more.
 *      - #TT_S_ADC_SWITCH_CHECK_PERIODIC:
 *            The state of the configuration switches of the input does not match the setting applied during
 *            initialization of the input.
 *      - #TT_S_ADC_LIMIT_MIN:
 *           Voltage or current below valid operating range.
 *      - #TT_S_ADC_LIMIT_MAX:
 *           Voltage or current above valid operating range.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin     ECU connector pin from one of the following pin groups:
 *                         - \ref tt_adc_4_mode
 *                         - \ref tt_adc_2_mode
 *                         - \ref tt_tin_sent
 *                         - \ref tt_tin_cl
 *                         - \ref tt_dop_hs_4a_cs_lpo
 *                         - \ref tt_pwm_hs_4a_cm_fm
 *                         - \ref tt_dop_hs_4a_cs_fm
 *                         - \ref tt_pwm_ls_4a_cm_fm
 *                         - \ref tt_pwm_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cs
 *                         - \ref tt_pwm_hs_8a_cm_fm
 *                         - \ref tt_ssp_5v
 *                         - \ref tt_ssp_var
 *                         - \ref tt_t15
 *                         - \ref tt_wake_up
 *                         - \ref tt_eso_in
 *                         - \ref tt_eso_out
 *                         - \ref tt_bat_power
 *                         - \ref tt_bat_cpu
 * \param [out] status  ADC status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The sticky time for status values configured during initialization using the parameter \e cfg.statusStickyTime
 *       affects the following status values:
 *       - #TT_S_ADC_SWITCH_CHECK_PERIODIC
 *       - #TT_S_ADC_LIMIT_MIN
 *       - #TT_S_ADC_LIMIT_MAX
 *
 * \note Read the description of the \ref tt_adc_status "status values for ADC inputs" carefully to understand which
 *       pins can report the given status values or whether the given pin can report anything but #TT_S_OK.
 *
 * \note The voltage supply \ref tt_bat_power consists of several physical pins that are interconnected on the ECU.
 *       It is therefore sufficient to call this function for a single pin of this group.
 */
TtErrorType IoAdcStatusGet(TtPinType pin, TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_ADC_H_FILE */
