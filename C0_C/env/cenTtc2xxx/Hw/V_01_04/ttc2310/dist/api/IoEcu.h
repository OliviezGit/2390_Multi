/**
 * \file IoEcu.h
 *
 * \brief I/O ECU subsystem.
 *
 * The I/O EC subsystem handles the global state of the ECU and its components.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10705242, Specification} \sis
 * The I/O ECU subsystem uses \ref io_drv_docs_owner "explicit ownership" to ensure freedom from interference.
 * \endtrace
 *
 *
 * Initialization sequence
 * ============================
 * \anchor io_ecu_init_sequence
 *
 * The functions #IoEcuInit and #IoEcuInitComplete control the diagnostics performed for ECU pins. With #IoEcuInit the
 * application can decide whether or not to enable output tests, and with #IoEcuInitComplete the application indicates
 * that the pin configuration is complete and the diagnostics can be executed by the I/O Driver.
 *
 * \frame
 * The function #IoEcuInit can only be called once. Since ECU global safety-related configuration parameters are passed
 * to this function, it must be called by a \b safe user task.
 *
 * \note To ensure that the function can only be called by a safe user task it is recommended that the application
 *       ensures that this function is executed before any unsafe user task starts its execution. The application may
 *       choose different measures, e.g., a safe task may activate the safe state in case of a failed call to
 *       #IoEcuInit.
 * \endframe
 *
 * The call sequence of the functions #IoEcuInit and #IoEcuInitComplete is fixed and does affect other subsystems.
 * Whether or not a subsystem is affected is documented individually for each subsystem. E.g., the PWM and the DOP
 * subsystems both require that #IoEcuInit is called before any of the supported functionalities.
 *
 * - The initialization of subsystems that are not affected by the ECU initialization can be called before #IoEcuInit.
 * - #IoEcuInit must be called by a \b safe user task before calling functions of subsystems affected by ECU tests.
 * - #IoEcuInitComplete can be called by any task to initiate the ECU tests.
 *
 * After the call to #IoEcuInitComplete and after the ECU tests have been completed, subsystems may prevent the
 * reinitialization of a pin. E.g., assuming that output tests have been enabled in the call to #IoEcuInit, any PWM pin
 * that has been initialized with a redundant shut-off pin cannot be reinitialized with a different shut-off pin. Please
 * refer to the corresponding subsystem documentation and to the documentation of #IoEcuInitComplete.
 *
 *
 * Safe state activation
 * ====================================
 * \anchor io_ecu_safe_state_activation
 *
 * The I/O Driver does not restrict calls to #IoEcuSafeStateRequest and therefore the safe state can be requested by any
 * application task. Since by definition the safe state activation by an unsafe task cannot be ensured, the application
 * must implement additional measures to safeguard the safe state activation in case it uses unsafe application tasks:
 *
 * \frame
 * It is highly recommended \b not to call #IoEcuSafeStateRequest from a non-lockstep core and \b not to use unsafe
 * tasks on any core for the safe state activation. If an unsafe task is used for the safe state activation, a safe
 * application task must monitor all unsafe tasks. If an unsafe task requests the activation of the safe state, the safe
 * application task must ensure that the safe state is activated.
 *
 * If the safe state is not activated, the safe application task must itself \e force the ECU to enter the safe state by
 * either calling #IoEcuSafeStateRequest itself or by causing a severe error, e.g., by  triggering a trap or causing a
 * runtime violation of a safe task supervised by \e IoWdt.
 * \endframe
 *
 * \trace{8057545, Specification} \process
 * \e IoEcu is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_ECU_H_FILE
#define IO_ECU_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtEcu.h"
#include "TtEcuSmu.h"
#include "TtError.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{8057547, Specification} \sis
 * \brief Initiates the ECU initialization.
 *
 * This function initializes the ECU diagnostic state machine based on the provided ECU configuration and sets up the
 * ownership for the \e IoEcu subsystem (see also, \ref io_drv_docs_owner).
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] cfg  ECU configuration, see #TtEcuCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The ECU has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the subsystem.
 *                                    See also, \ref io_drv_docs_owner.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * For any task that is not the owner of \e IoEcu, the error code #TT_E_NOT_THE_OWNER is returned if it has already been
 * initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function must be called by a \b safe application task before any other I/O pin initialization function of
 *       the DOP and PWM subsystems.
 */
TtErrorType IoEcuInit(TtEcuCfgType const *const cfg);

/**
 * \tracehead{8057549, Specification} \sis
 * \brief Completes the ECU initialization.
 *
 * This function is used to signal the I/O Driver that the initialization functions of all I/Os have been called.
 * If enabled in the call to #IoEcuInit, the I/O Driver initiates the execution of the startup tests.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  The function #IoEcuInit has not been called before.
 * \retval #TT_E_SEQUENCE_ERROR   The function #IoEcuInitComplete has been called already.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note If the output tests have been \b enabled for the ECU in the call to #IoEcuInit, then any pin that is used as
 *       output, i.e., initialized as \e DOP_x or \e PWM_x, must be initialized \b before calling this function. If the
 *       output tests are enabled it is is not possible to initialize pins as outputs after calling this function.
 *
 * \note If an output has been initialized before calling this function, then it is possible to change its configuration
 *       during runtime using \e DeInit or \e Init functions also after calling this function. Possible restrictions
 *       are documented for the \e Init function of the corresponding subsystem.
 *
 * \note If output tests are \b disabled, or for any \e input functionality, the pin functionality can be changed
 *       during runtime using \e DeInit or \e Init functions also after calling this function.
 *
 * \attention The supply voltage for the power outputs \ref tt_bat_power must be within operating range to successfully
 *            run the startup tests, i.e., the function #IoAdcStatusGet must deliver the status #TT_S_OK for the
 *            supply voltage \ref tt_bat_power. Because all \ref tt_bat_power supply pins are interconnected to each
 *            other on the ECU, it is sufficient to call #IoAdcStatusGet for one of the referenced supply pins.
 *            If the startup tests are triggered when the supply voltage is outside its valid range they might fail.
 */
TtErrorType IoEcuInitComplete(void);

/**
 * \tracehead{8057551, Specification} \sis
 * \brief Requests the safe state.
 *
 * This function requests the activation of the safe state from the I/O Driver. If accepted, the safe state is initiated
 * by the I/O Driver on the next diagnostic cycle (refer to \ref io_drv_cycle_times). Three simultaneous requests are
 * possible per core.
 *
 * Only the \e usrStatus of the first task to request the safe state is set by the I/O Driver, any subsequent request
 * is ignored since in such a case the safe state is already active with the \e usrStatus of the first request.
 *
 * In case of software errors, this function triggers a memory protection null address trap (MPN; class 1, TIN 6) to
 * enforce the activation of the safe state in case the function is called on a lockstep core. The function does
 * therefore \b not return in case of failures and, if called on a lockstep core, always ensures that the safe state
 * is activated. The following conditions are considered software errors:
 *
 * - The safe state request could not be sent because #IoDrvTasksInit has not been called before this function.
 * - The safe state request could not be sent because the internal message pool is depleted. This can only happen if
 *   several tasks, potentially running on different cores, request the activation of the safe state at the same time.
 * - Due to internal software errors the safe state request timed out. See the below paragraph on the OS mechanism: The
 *   calling task is blocked for a pre-defined time to ensure that the safe state request has been accepted. If,
 *   for some unknown reason, this request times out, a trap is triggered as an alternative way to enforce the
 *   activation of the safe state. The I/O Driver ensures that this timeout is within the specified failure reaction
 *   time of the ECU.
 *
 * \par OS mechanism
 *      This function sends a PXROS message to perform the operation and blocks until the request has been successfully
 *      passed to the I/O Driver. The message for requesting the safe state is taken from a dedicated message pool and
 *      sent as high priority message.
 *
 * \param [in] usrStatus  User defined status value. This value will be reported
 *                        - for the ECU device #TT_ECU_DEV_USR,
 *                        - with the offset #TT_STATUS_SCOPE_OFFS_ECU_USR,
 *                        - and the severity #TT_STATUS_SEVERITY_FATAL,
 *                        by the functions #IoEcuStateGet, #IoEcuStatusGet, #IoEcuStatusListGet after a successful
 *                        activation of the safe state.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The safe state #E_TT_ECU_STATE_SAFE_STATE is irrevocable. It can only be left by an ECU reset, or, under
 *       certain conditions, only via a power cycle of the ECU. Refer to the documentation about the
 *       \ref tt_ecu_safe_fault "permanent safe state activation".
 *
 * \attention It is highly recommended that the task requesting the safe state is safe-guarded by the watchdog timer
 *            functionality (refer to \ref io_wdt_concept). This ensures that either the safe state activation request
 *            is accepted by the I/O Driver or the watchdog supervision fails, leading to the activation of the safe
 *            state.
 *
 * \attention It is highly recommended to only call this function from \b lockstep cores since it is not possible to
 *            ensure the successful activation of the safe state by a non-lockstep core. Additional measures are
 *            necessary in case this function is also called by application tasks running on a non-lockstep core.
 *            Refer to \ref doc_ref "[FAM-SM]" and the \ref io_ecu_safe_state_activation "general documentation" of this
 *            subsystem.
 */
void IoEcuSafeStateRequest(uint16 usrStatus);

/**
 * \tracehead{8057553, Specification} \sis
 * \brief Retrieves the ECU state.
 *
 * If provided, the parameters \e dev and \e status provide additional information in case the ECU is in the safe state,
 * i.e., #E_TT_ECU_STATE_SAFE_STATE:
 *
 * - If the ECU is in the safe state, \e dev and \e status provide the \ref tt_ecu_diag_dev "diagnostic device" and the
 *   corresponding status that led to the activation of the safe state.
 * - Otherwise, \e dev is set to #TT_ECU_DEV_MAX and the \e status is set to #TT_S_OK.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] dev     \ref tt_ecu_diag_dev "Diagnostic device". [optional]
 * \param [out] status  Status, one of the \ref tt_ecu_dev_status_values "available ECU status values". [optional]
 *
 * \return #TtEcuStateType  ECU state.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtEcuStateType IoEcuStateGet(TtEcuDevType *const dev, TtStatusType *const status);

/**
 * \tracehead{NEW_IN_DOC_11930638, Specification} \sis
 * \brief Resets permanent status values determined during startup for the given ECU device.
 *
 * This function allows to reset non-fatal status values listed in
 * \ref tt_ecu_dev_resettable_status_values "Resettable startup status values".
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] dev  ECU device, one of \ref tt_ecu_diag_dev
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_SEQUENCE_ERROR     The status of the given device cannot be reset.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to reset the status.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_SEQUENCE_ERROR in case
 * - the ECU is in any other state than #E_TT_ECU_STATE_PRE_RUNNING.
 * - no resettable status value is active for the given ECU device.
 *
 * \remark Re-entrant: [yes, for different values of _dev_]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoEcuStatusGet or
 *       #IoEcuStatusListGet, and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a
 *       single message to reset a specific status value does not increase the OS overhead noticeably, however,
 *       cyclically calling this function does.
 */
TtErrorType IoEcuStatusReset(TtEcuDevType dev);

/**
 * \tracehead{8057555, Specification} \sis
 * \brief Reports the status of the given ECU device.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  dev     ECU device, one of \ref tt_ecu_diag_dev
 * \param [out] status  Status, one of the \ref tt_ecu_dev_status_values "available ECU status values".
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoEcuStatusGet(TtEcuDevType dev, TtStatusType *const status);

/**
 * \tracehead{8057557, Specification} \sis
 * \brief Retrieves the status values of all ECU devices.
 *
 * This is a helper function that allows to retrieve the status of all devices at once instead of calling
 * #IoEcuStatusGet for each device.
 *
 * \par OS mechanism
 *      The status values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] statusList     List of \ref tt_ecu_dev_status_values "ECU status values", indexed by the
 *                             \ref tt_ecu_diag_dev "ECU device values".
 * \param [in]  statusListLen  Length of the array given in \e list, minimum length #TT_ECU_DEV_MAX.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case the passed \e statusListLen is less than #TT_ECU_DEV_MAX.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoEcuStatusListGet(TtStatusType *const statusList, uint8 statusListLen);

/**
 * \tracehead{9162831, Specification} \sis
 * \brief Retrieves the fault indication of all SMU alarms.
 *
 * This function reports the extended SMU fault status information by reading the alarms reported by the SMU. The alarms
 * are read cyclically by the I/O Driver in case the SMU is in the fault state.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] alarms  List of SMU alarms and their fault indication.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK            Everything OK.
 * \retval #TT_E_NULL_POINTER  Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note In case the ECU has been put into the safe state because the ECU device #TT_ECU_DEV_SMU reported a fault, i.e.,
 *       the function #IoEcuStateGet returns #E_TT_ECU_STATE_SAFE_STATE with the device \e dev #TT_ECU_DEV_SMU, the
 *       \e alarms reported by this function can be used to further analyze the reason for the activation of the
 *       safe state.
 *
 * \note Only for specific alarms, as documented in the \ref tt_ecu_smu_alarms "ECU SMU alarm table" the SMU activates
 *       the fault state and thus the ECU enters the safe state with the ECU device #TT_ECU_DEV_SMU. Notice that calling
 *       this function while the ECU is not in the safe state is unnecessary: Only if the ECU is in the safe state
 *       the reported alarms might have caused the activation of the safe state.
 *
 * \note Any power cycle or ECU reset, e.g., triggered by a trap or via a call to reset functions in the STB subsystem,
 *       clears the SMU alarm table even if the SMU is still in its fault state. Therefore, the alarms reported by this
 *       function are only valid for the current execution cycle.
 */
TtErrorType IoEcuSmuAlarmStatusGet(TtEcuSmuAlarmsType *const alarms);

#ifdef __cplusplus
}
#endif

#endif /* IO_ECU_H_FILE */
