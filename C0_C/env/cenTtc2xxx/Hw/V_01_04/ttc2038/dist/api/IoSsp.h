/**
 * \file IoSsp.h
 *
 * \brief I/O Sensor Supply (SSP) subsystem.
 *
 * The I/O subsystem SSP enables and sets the voltage of the sensor supplies.
 *
 *
 * ECU initialization
 * ==================
 *
 * SSPs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to initialize
 * and use an SSP independent of the ECU state.
 *
 *
 * Fixed I/O function ADC_VIN_x
 * ============================
 *
 * The absolute voltage measurement mode is automatically initialized as secondary pin function for all pins supported
 * by the sensor supply subsystem, see also \ref tt_adc_vin_default "pin groups with fixed I/O function ADC_VIN_x". It
 * is therefore always possible to call #IoAdcVinGet for any sensor supply pin and regardless whether or not #IoSspInit
 * has been called.
 *
 *
 * Ownership of SSPs and the LPO supply
 * ====================================
 * \anchor io_ssp_ownership
 *
 * \trace{10601577, Specification} \sis
 * The I/O Sensor Supply (SSP) subsystem uses \ref io_drv_docs_owner "explicit ownership" to ensure freedom
 * from interference for SSP pins.
 * \endtrace
 *
 * In contrast to other subsystems using the #TtPinType and as documented in #IoSspInit, sensor supply pins are
 * automatically initialized by the I/O Driver and the functions #IoSspInit and #IoSspDeInit are only used to set and
 * reset parameters of the SSP and to claim ownership of the given pin.
 *
 * The first task to call #IoSspInit claims ownership of the SSP. Until the first call to #IoSspInit, any task is
 * allowed to call any function from this subsystem. Only once a task has claimed ownership of an SSP, certain
 * functions, e.g., #IoSspLpoSupplySet, can no longer be called by other tasks. This prevents any task but the owner
 * from changing the sensor supply output voltage.
 *
 * The ownership of the LPO supply setting can be claimed by calling #IoSspInit for the corresponding variable sensor
 * supply: If ownership has been claimed for the variable sensor supply by a task, then only the owning task can call
 * #IoSspLpoSupplySet.
 *
 * In case the level of an SSP pin or the LPO supply setting is considered safety-related by the application software,
 * a safe user task must claim ownership of the corresponding SSP pin by calling #IoSspInit.
 *
 * \note Claiming ownership of an SSP pin prevents any unsafe user task from modifying the SSP settings during runtime.
 *
 *
 * Avoiding race conditions
 * ==========================
 * \anchor io_ssp_parallelism
 *
 * As documented, the following functions always compare the current state of the sensor supply with the passed target
 * value. This avoids unnecessary context switches in case the state of the sensor supply already matches the requested
 * target values and therefore allows calling the functions periodically without major performance penalties:
 *
 * - #IoSspEnable
 * - #IoSspVoltageSet
 * - #IoSspLpoSupplySet and #IoSspLpoSupplyGet
 *
 * However, the comparison of the target state with the current state is not atomic and makes these functions subject to
 * race conditions since the comparison might use a value that is being updated due to a call from another task. E.g.:
 *
 * - Assume that the voltage for a sensor supply is currently set to 5000 mV.
 * - Task 10, running on core 1 attempts change the voltage using #IoSspVoltageSet to 10000 mV.
 * - At the same time task 20, running on core 2 attempts change the voltage using #IoSspVoltageSet to 5000 mV.
 *
 * Depending on whether the comparison of the target voltage happens after Task 10 changed the target state, the final
 * target state of the sensor supply can be either 5000 or 10000 mV.
 *
 * This behaviour is by design since typically the sensor supply and supply settings are not controlled by multiple
 * tasks. It is the responsibility of the user application to prevent such scenarios, e.g., by enforcing mutual
 * exclusion on task level or by assigning ownership of a sensor supply to dedicated tasks.
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - SSP_5V
 * - SSP_VAR
 * - LPO_VOUT (see #IoSspLpoSupplySet and #IoSspLpoSupplyGet)
 *
 * \trace{8566564, Specification} \process
 * \e IoSsp is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_SSP_H_FILE
#define IO_SSP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtPin.h"
#include "TtSsp.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{7602808, Specification} \sis
 * \brief Initializes the sensor supply configuration parameters and claims ownership of the given SSP.
 *
 * A call to this function resets the healing mechanism (refer to \ref doc_ref "[FAM-SWM]" and the note below).
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_ssp_5v
 *                  - \ref tt_ssp_var
 * \param [in] cfg  Sensor supply configuration parameters. See #TtSspCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_SEQUENCE_ERROR       Sensor supply is not operational due to a hardware failure,
 *                                    see #IoSspStatusGet for the status value #TT_S_SSP_OPERATION_FAILED.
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
 * Diagnostics for SSP outputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The functions in this subsystem can be used without calling this function.
 *
 * \note The healing mechanism is only active if the status sticky time has been configured in a previous call to
 *       #IoSspInit (followed by a call to #IoSspDeInit, allowing to call #IoSspInit again) and the function
 *       #IoSspStatusGet reports a transient status value.
 */
TtErrorType IoSspInit(TtPinType pin, TtSspCfgType const *const cfg);

/**
 * \tracehead{7602810, Specification} \sis
 * \brief Releases ownership of the given SSP.
 *
 * This function does neither reset the configuration parameters configured in the call to #IoSspInit nor
 * deactivate the sensor supply; only the ownership is released. The sensor supply driver remains operational after
 * call of this function.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_ssp_5v
 *                  - \ref tt_ssp_var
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
 */
TtErrorType IoSspDeInit(TtPinType pin);

/**
 * \tracehead{5231194, Specification} \sis
 * \brief Sets the target enable state of the given SSP.
 *
 * \par OS mechanism
 *      The function passes the target state to the I/O Driver asynchronous task using a synchronous PXROS message.
 *      To check if the state change is pending, use #IoSspStatusGet.
 *
 * \param [in] pin     ECU connector pin from one of the following pin groups:
 *                     - \ref tt_ssp_5v
 *                     - \ref tt_ssp_var
 * \param [in] enable  Enable/disable sensor supply output:
 *                     - #TT_TRUE:  Enables (activates) the output (any value unequal #TT_FALSE is treated as #TT_TRUE).
 *                     - #TT_FALSE: Disables (deactivates) the output.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Sensor supply pin has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 * \retval #TT_E_SEQUENCE_ERROR     Sensor supply is not operational due to a hardware failure,
 *                                  see #IoSspStatusGet for the status value #TT_S_SSP_OPERATION_FAILED.
 *
 * If the target state of the sensor supply matches the passed \e enable parameter, then no operation is performed and
 * the ownership is not checked. Consequently, the SSP's state and status remain unchanged and the function returns
 * #TT_E_OK.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention By design this function is subject to race conditions if called from multiple tasks for the same \e pin.
 *            Refer to \ref io_ssp_parallelism "avoiding race conditions" for additional information.
 */
TtErrorType IoSspEnable(TtPinType pin, boolean enable);

/**
 * \tracehead{5231196, Specification} \sis
 * \brief Sets the voltage of the given SSP.
 *
 * If the sensor supply pin is disabled (and operational), the given voltage is stored internally by the I/O Driver and
 * will be applied when the sensor supply is enabled using #IoSspEnable.
 *
 * \par OS mechanism
 *      The function passes the target state to the I/O Driver asynchronous task using a synchronous PXROS message.
 *      To check if the state change is pending, use #IoSspStatusGet.
 *
 * \param [in] pin      ECU connector pin from one of the following pin groups:
 *                      - \ref tt_ssp_var
 * \param [in] voltage  Voltage in mV, range [#TT_SSP_VOLTAGE_MIN, #TT_SSP_VOLTAGE_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Sensor supply has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 * \retval #TT_E_SEQUENCE_ERROR     Sensor supply is not operational due to a hardware failure,
 *                                  see #IoSspStatusGet for the status value #TT_S_SSP_OPERATION_FAILED.
 *
 * If the target voltage of the sensor supply matches the passed \e voltage parameter, then no operation is performed
 * and the ownership is not checked. Consequently, the SSP's state and status remain unchanged and the function returns
 * #TT_E_OK.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention By design this function is subject to race conditions if called from multiple tasks for the same \e pin.
 *            Refer to \ref io_ssp_parallelism "avoiding race conditions" for additional information.
 */
TtErrorType IoSspVoltageSet(TtPinType pin, uint16 voltage);

/**
 * \tracehead{6563891, Specification} \sis
 * \brief Sets the given supply for LPO pins with configurable supply.
 *
 * The pins with configurable LPO supply are listed in \ref tt_ssp_lpo_vout_supply_switch "ECU specific section".
 * After power on, the default setting for the supply voltage is #E_TT_SSP_LPO_SUPPLY_BAT. Refer to
 * \ref tt_ssp_lpo_supply for additional information.
 *
 * If all conditions are met this function switches the LPO supply regardless of the status of the variable sensor
 * supply. E.g., even if the sensor supply is not operational this function allows to set the LPO supply setting to
 * #E_TT_SSP_LPO_SUPPLY_SSP_VAR.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] supply  LPO supply voltage. See #TtSspLpoSupplyType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_SEQUENCE_ERROR     Supply setting is locked to battery voltage.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner of the variable sensor supply.
 *
 * If the configured LPO supply matches the passed \e supply parameter, then no operation is performed and the ownership
 * is not checked. Consequently, the SSP's state and status remain unchanged and the function returns #TT_E_OK.
 *
 * If no variable sensor supply pin is available, i.e., #TT_SSP_LPO_SUPPLY_SSP_VAR_PIN is #TT_PIN_NA, then the function
 * returns #TT_E_INVALID_PARAMETER for the setting #E_TT_SSP_LPO_SUPPLY_SSP_VAR.
 *
 * The setting #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED is used internally by the I/O Driver and cannot be passed as value for
 * \e supply or this function returns #TT_E_INVALID_PARAMETER. See #TtSspLpoSupplyType.
 *
 * The supply setting can only be changed if none of the pins with configurable supply are initialized as \e DOP_HS_x
 * since in that case the supply is locked to the value #E_TT_SSP_LPO_SUPPLY_BAT_LOCKED. This function returns
 * #TT_E_SEQUENCE_ERROR. See also, \ref tt_ssp_lpo_supply_dop "Dependency for DOP_HS_x".
 *
 * The return code #TT_E_NOT_THE_OWNER is used if an owner is set for the variable sensor supply and if the
 * calling task is not the owner. Only the owner of the variable sensor supply is allowed to modify the setting.
 * In case no ownership has been claimed (using #IoSspInit) any task is allowed to call this function.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Switching the supply after the initialization of the low power outputs will cause a change of the output
 *       voltage on the outputs that are connected internally to the switchable supply.
 *
 * \attention By design this function is subject to race conditions if called from multiple tasks for the same \e pin.
 *            Refer to \ref io_ssp_parallelism "avoiding race conditions" for additional information.
 */
TtErrorType IoSspLpoSupplySet(TtSspLpoSupplyType supply);

/**
 * \tracehead{6563893, Specification} \sis
 * \brief Reads the LPO supply voltage setting for LPO pins with configurable supply voltage.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \return #TtSspLpoSupplyType
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtSspLpoSupplyType IoSspLpoSupplyGet(void);

/**
 * \tracehead{5231198, Specification} \sis
 * \brief Retrieves the status of the given SSP.
 *
 * The I/O Driver monitors the voltage at the sensor supply pins and compares this voltage to the target state set using
 * #IoSspEnable and #IoSspVoltageSet. Each time a new target state is applied, the I/O Driver checks whether or not
 * the feedback voltage reaches the requested target state within the assumed settling time for nominal load conditions.
 * If the feedback voltage does not match the requested target state, the \e status is set to #TT_S_SSP_LIMIT_MIN or
 * #TT_S_SSP_LIMIT_MAX accordingly.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_SSP_LIMIT_MIN:
 *            Measured sensor supply voltage \e lower than requested.
 *      - #TT_S_SSP_LIMIT_MAX:
 *            Measured sensor supply voltage \e higher than requested.
 *      - #TT_S_SSP_OPERATION_FAILED:
 *            The sensor supply is not operational due to a harware failure.
 *      - #TT_S_SSP_BUSY:
 *            The requested target value from #IoSspEnable or #IoSspVoltageSet has not been applied yet.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin      ECU connector pin for sensor supply from one of the following pin groups:
 *                      - \ref tt_ssp_5v
 *                      - \ref tt_ssp_var
 * \param [out] status  SSP status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Sensor supply has not been initialized.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function can be used to check whether any operation requested via #IoSspVoltageSet or #IoSspEnable is
 *       still pending; if the voltage or supply state has not been applied yet, this function reports #TT_S_SSP_BUSY.
 *
 * \note The settling time of the target state (voltage set via #IoSspVoltageSet or supply state via #IoSspEnable)
 *       depends on the connected load and can have an especially high impact when disabling the sensor supply and when
 *       lowering the target voltage. Lower loads typically lead to longer settling times.
 *
 * \note The sticky time for status values configured during initialization (parameter \e cfg.statusStickyTime)
 *       affects the following status values:
 *       - #TT_S_SSP_LIMIT_MIN
 *       - #TT_S_SSP_LIMIT_MAX
 *
 * \attention The status value #TT_S_SSP_OPERATION_FAILED is permanent and indicates a hardware failure. The sensor
 *            supply is unavailable throughout the whole driving cycle, the peripheral is disabled upon such a failure.
 */
TtErrorType IoSspStatusGet(TtPinType pin, TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_SSP_H_FILE */
