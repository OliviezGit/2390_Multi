/**
 * \file IoPwm.h
 *
 * \brief I/O Pulse Width Modulation (PWM) subsystem.
 *
 * The I/O subsystem PWM handles the PWM output of a pin. It also offers an output protection against current overload.
 *
 * ECU initialization
 * ==================
 *
 * PWM outputs are affected by the output tests performed by the ECU. The output tests can be disabled or enabled via
 * the configuration passed to #IoEcuInit. Therefore, it is \b not possible to initialize any PWM output before the
 * function #IoEcuInit has been called:
 *
 * - In case output tests are \b enabled, the PWM outputs behave as \ref io_pwm_operation "specified below".
 * - If output test are \b disabled, then the PWM outputs can be activated immediately after initialization.
 *
 *
 * PWM output operation
 * ========================
 * \anchor io_pwm_operation
 *
 * ## Initial state and startup ##
 *
 * PWM outputs can be initialized using #IoPwmInit after #IoEcuInit has been called. Initially, the PWM outputs
 * are \b off, #IoPwmStatusGet reports #TT_S_PWM_STARTUP to indicate that the startup tests still need to be triggered
 * by the application.
 *
 * The application initiates the ECU startup tests using #IoEcuInitComplete. While the startup tests are still
 * executing the status of the device remains #TT_S_PWM_STARTUP.
 *
 * \attention The I/O Driver does \b not prevent calling #IoPwmDutyCycleSet before executing the startup tests.
 *
 * The function #IoPwmDutyCycleSet can be called at any time after #IoPwmInit. The target value is stored by the I/O
 * Driver internally and is immediately applied after the startup tests have been executed successfully or the user has
 * acknowledged all errors reported for the pin. More details are provided below.
 *
 * ## Normal operation ##
 *
 * If no error is detected during the startup tests, the status of the PWM output is set to #TT_S_OK. The \e state
 * of the PWM output remains \b off unless #IoPwmDutyCycleSet has ben called before the completion of the startup
 * tests:
 *
 * In case #IoPwmDutyCycleSet has been called before the startup tests have been completed, the last duty cycle passed
 * to #IoPwmDutyCycleSet is immediately applied by the I/O Driver. Therefore, in such a case the output only remains
 * off if the last duty cycle passed to #IoPwmDutyCycleSet was _0_.
 *
 * \note If enabled, the diagnostic margin is immediately activated after the completion of the startup tests; it is
 *       not necessary to call #IoPwmDutyCycleSet.
 *
 * ## Handling startup errors ##
 *
 * If errors are detected during the startup tests, the function #IoPwmStatusGet reports any of the status
 * \e TT_S_PWM_STARTUP_[err], where \e err indicates the actual error (refer to the documentation of #IoPwmStatusGet);
 * the PWM output remains \b off.
 *
 * \attention Errors during the startup test indicate that the a safe operation of the PWM outputs may \b not possible.
 *            Please refer to \ref doc_ref "[FAM-SM]".
 *
 * \attention The status #TT_S_PWM_STARTUP_SHORT_BAT is especially dangerous because:
 *            - The load connected to the PWM output may be activated unintentionally.
 *            - Outputs that are connected to a safety switch compromise its operation if there is a short-to-battery
 *              condition because the output switches are reverse conducting. If a short-to-battery condition is
 *              detected on any output, no matter if it is used for safety-related purposes or not, it is recommended
 *              to enter the safe state. Please refer to \ref doc_ref "[FAM-SM]".
 *
 * The application must decide how to proceed in case of errors. If an error can be tolerated in the current driving
 * cycle, the application calls the function #IoPwmStatusReset to \e acknowledge the error on the PWM output.
 *
 * Once acknowledged, the pin behaves as if the startup tests completed normally: In case #IoPwmDutyCycleSet has been
 * called before the error has been acknowledged by the application, the last duty cycle passed to #IoPwmDutyCycleSet is
 * immediately applied by the I/O Driver. If #IoPwmDutyCycleSet has not been called before, the output remains \b off.
 *
 * If enabled, the diagnostic margin is immediately activated after the error has been acknowledged by the application.
 *
 * ## Safety switches ##
 *
 * PWM outputs that are connected to a safety switch report the status #TT_S_PWM_PWR_OFF in case the safety switch is
 * disabled, e.g., due to an error during the startup test, or if the safety switch has been disabled by the
 * application.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10601801, Specification} \sis
 * The I/O Pulse Width Modulation (PWM) subsystem uses \ref io_drv_docs_owner "implicit and explicit ownership" to
 * ensure freedom from interference for PWM outputs.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - PWM_HS_4A
 * - PWM_HS_8A
 * - PWM_LS_4A
 *
 * \trace{8118360, Specification} \process
 * \e IoPwm is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_PWM_H_FILE
#define IO_PWM_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtPin.h"
#include "TtPwm.h"
#include "TtStatus.h"
#include "UcmFifoTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5231158, Comment}
 * \brief Buffer size of the UCM FIFO used for sending the duty cycle to the I/O Driver task.
 *
 * \note The size is one byte for the FIFO and one byte for internal processing.
 */
#define IO_PWM_DUTY_CYCLE_BUFFER_SIZE (1U + 1U)

/**
 * \tracehead{5231160, Comment}
 * \brief PWM UCM producer type.
 *
 * Each pin that has been initialized for PWM has an assigned UCM producer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user. For #IoPwmDeInit and #IoPwmDutyCycleSet, the pin is passed together with the corresponding UCM producer.
 *
 * \note UCM data objects replace OS mechanisms for better performance. It must be located in the protected context of
 *       the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    /** \tracehead{10601803, Comment} PWM UCM producer data. */
    struct
    {
        UcmFifoProducerType producer;                 /**< UCM producer instance. */
        uint16 buffer[IO_PWM_DUTY_CYCLE_BUFFER_SIZE]; /**< UCM FIFO buffer for setting the duty cycle. */
    } dutyCycle;
    TtPinType pin; /**< UCM producer referred ECU pin. */
} IoPwmUcmType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5231164, Specification} \sis
 * \brief Initializes a pin as PWM with the given period.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given ECU pin and establishes the
 *      communication channel between the \e IoPwm and the \e IoDrv subsystems.
 *
 * \param [in]  pin  ECU connector pin from one of the following pin groups:
 *                   - \ref tt_pwm_hs_4a_cm_fm
 *                   - \ref tt_pwm_hs_8a_cm_fm
 *                   - \ref tt_pwm_ls_4a_cm_fm
 *                   - \ref tt_pwm_ls_4a_cm
 * \param [in]  cfg  PWM output configuration. See #TtPwmCfgType.
 * \param [out] ucm  Com-channel for communication with the I/O Driver task, see #IoPwmUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized or the ECU initialization function
 *                                    #IoEcuInit has not been called before.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 * \retval #TT_E_SEQUENCE_ERROR       The \e cfg.rsoPin has not been initialized or the startup test has already been
 *                                    executed (#IoEcuInitComplete has already been called).
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * If a low-side output is given in \e cfg.rsoPin as application managed redundant shut-off path, this pin must
 * be initialized in advance, i.e., the corresponding initialization function must be called before this function.
 * If the associated \e cfg.rsoPin is has not been initialized yet, this function returns #TT_E_SEQUENCE_ERROR.
 *
 * When reinitializing a PWM output \e after #IoEcuInitComplete has been called it is no longer possible to change the
 * configured redundant shut off pin \e cfg.rsoPin. For any value that does not match the previous configuration, the
 * function returns #TT_E_INVALID_PARAMETER. See also the below note for more details.
 *
 * Diagnostics for PWM outputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note If a pin has been initialized for a certain \e cfg.rsoPin before, it is \b not possible to change the
 *       \e cfg.rsoPin when reinitializing the pin (any other parameter in \e cfg may be changed). Consider the
 *       following call sequence:
 *       - The \e pin is initialized using #IoPwmInit for a given \e cfg.rsoPin.
 *       - After #IoEcuInitComplete has been called, the pin is deinitialized using #IoPwmDeInit.
 *       - In the next call to #IoPwmInit, the same value for \e cfg.rsoPin must be used.
 *       - For any other value, this function returns #TT_E_INVALID_PARAMETER.
 *
 * \note Refer to \ref tt_pwm_restrictions for information about PWM outputs with a restricted operation mode.
 */
TtErrorType IoPwmInit(TtPinType pin, TtPwmCfgType const *const cfg, IoPwmUcmType *const ucm);

/**
 * \tracehead{5231166, Specification} \sis
 * \brief Deinitializes the given PWM pin.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize the given ECU pin and tears down the
 *      communication channel between the \e IoPwm and the \e IoDrv subsystems.
 *
 * \param [in] pin   ECU connector pin from one of the following pin groups:
 *                   - \ref tt_pwm_hs_4a_cm_fm
 *                   - \ref tt_pwm_hs_8a_cm_fm
 *                   - \ref tt_pwm_ls_4a_cm_fm
 *                   - \ref tt_pwm_ls_4a_cm
 * \param [out] ucm  Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoPwmInit.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The startup phase has been triggered using #IoEcuInitComplete but has not been
 *                                  completed yet.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the pin.
 *                                  See also, \ref io_pin_ownership.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case \e pin is a valid ECU connector pin but the \e ucm is not
 * associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoPwmDeInit(TtPinType pin, IoPwmUcmType *const ucm);

/**
 * \tracehead{5231168, Specification} \sis
 * \brief Sets the duty cycle of the given PWM pin.
 *
 * Refer to \ref tt_pwm_restrictions for information about PWM outputs with a restricted operation mode.
 *
 * \par OS mechanism
 *      For better performance this function sends the duty cycle via a UCM data object to the I/O Driver task.
 *
 * \param [in] pin        ECU connector pin from one of the following pin groups:
 *                        - \ref tt_pwm_hs_4a_cm_fm
 *                        - \ref tt_pwm_hs_8a_cm_fm
 *                        - \ref tt_pwm_ls_4a_cm_fm
 *                        - \ref tt_pwm_ls_4a_cm
 * \param [in] dutyCycle  Duty cycle in digits (value 0 is for 0 % duty cycle, 0xFFFF is for 100 % duty cycle):
 *                        - \ref tt_pwm_hs_4a_cm_fm : 0 to 0xFFFF.
 *                        - \ref tt_pwm_hs_8a_cm_fm : 0 to 0xFFFF.
 *                        - \ref tt_pwm_ls_4a_cm_fm : 0 to 0xFFFF.
 *                        - \ref tt_pwm_ls_4a_cm    : #TT_PWM_DUTY_CYCLE_STATIC_OFF \b or #TT_PWM_DUTY_CYCLE_STATIC_ON.
 *                          As documented in \ref tt_pwm_restrictions in stand-alone setup only the value
 *                          #TT_PWM_DUTY_CYCLE_STATIC_ON is interpreted as "on" and therefore as _100_ % duty cycle for
 *                          this pin group.
 * \param [inout] ucm  Com-channel assigned to the parameter \e pin in the call to #IoPwmInit.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The function has been called too often. PWM outputs can be updated with the update
                                    rate specified in \ref io_drv_cycle_times.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e pin is a valid ECU connector pin but the \e ucm is not associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note No ownership checks are performed by this function. It is assumed that only the owning task has write access
 *       to the \e ucm data object. For any task that is not the owner, calling this function with the correct \e ucm
 *       object will lead to a memory access violation and therefore to a trap.
 *
 * \attention As outlined in the \ref io_pwm_operation "section on the PWM output operation", this function stores
 *            the new target duty cycle. If called before the completion of the startup tests this new duty cycle will
 *            be immediately applied if the startup test was successful or after the application acknowledges startup
 *            test errors using #IoPwmStatusReset.
 */
TtErrorType IoPwmDutyCycleSet(TtPinType pin, uint16 dutyCycle, IoPwmUcmType *const ucm);

/**
 * \tracehead{5231170, Specification} \sis
 * \brief Retrieves the measured current in mA of the given PWM pin.
 *
 * The returned current value is the moving average over a number of periods. The number of periods depends on the
 * frequency. See also, \ref doc_ref "[FAM-SYSM]".
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin        ECU connector pin from one of the following pin groups:
 *                         - \ref tt_pwm_hs_4a_cm_fm
 *                         - \ref tt_pwm_hs_8a_cm_fm
 *                         - \ref tt_pwm_ls_4a_cm_fm
 *                         - \ref tt_pwm_ls_4a_cm
 * \param [out] current    Current in mA.
 * \param [out] timestamp  Timestamp in ms. [optional]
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
 * \attention For low-side PWM outputs, the function only delivers accurate values in digital operation and therefore
 *            for a duty cycle of 100 % since the current on these outputs is (by design) only measured during the
 *            conduction phase.
 */
TtErrorType IoPwmCurrentGet(TtPinType pin, uint32 *const current, uint32 *const timestamp);

/**
 * \tracehead{5231172, Specification} \sis
 * \brief Resets permanent status values determined during startup or runtime.
 *
 * The following status values can be reset:
 * - #TT_S_PWM_STARTUP_SHORT_GND
 * - #TT_S_PWM_STARTUP_OPEN_LOAD
 * - #TT_S_PWM_STARTUP_SHORT_BAT
 * - #TT_S_PWM_STARTUP_SHORT_OTHER
 * - #TT_S_PWM_STARTUP_RSO
 * - #TT_S_PWM_PROT_REENABLE
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to reset the status of the given ECU pin.
 *
 * \param [in]  pin            ECU connector pin from one of the following pin groups:
 *                             - \ref tt_pwm_hs_4a_cm_fm
 *                             - \ref tt_pwm_hs_8a_cm_fm
 *                             - \ref tt_pwm_ls_4a_cm_fm
 *                             - \ref tt_pwm_ls_4a_cm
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
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoPwmStatusGet,
 *       and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a single message to
 *       reset a specific status value does not increase the OS overhead noticeably, however, cyclically calling this
 *       function does. See also, \ref doc_ref "[FAM-SWM]".
 */
TtErrorType IoPwmStatusReset(TtPinType pin, uint8 *const overloadCount);

/**
 * \tracehead{5231174, Specification} \sis
 * \brief Retrieves the status of the given PWM pin.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_UNKNOWN:
 *            Status could not be determined.
 *      - #TT_S_PWM_STARTUP:
 *            The PWM driver is in the startup state waiting for the completion of the startup tests. User control over
 *            the PWM outputs is disabled.
 *      - #TT_S_PWM_STARTUP_SHORT_GND:
 *            Short-to-ground detected during startup tests.
 *      - #TT_S_PWM_STARTUP_OPEN_LOAD:
 *            Open-load detected during startup tests.
 *      - #TT_S_PWM_STARTUP_SHORT_BAT:
 *            Short-to-battery detected during startup tests.
 *      - #TT_S_PWM_STARTUP_SHORT_OTHER:
 *            Short to other signal source detected during startup tests.
 *      - #TT_S_PWM_STARTUP_RSO:
 *            Startup test for Redundant Shut-Off path failed.
 *      - #TT_S_PWM_PROT_ACTIVE:
 *            Pin is disabled due to overload protection. Overload protection is active, but protection reset is not
 *            yet possible.
 *      - #TT_S_PWM_PROT_REENABLE:
 *            Pin is disabled due to overload protection. Protection reset is now possible by calling
 *            #IoPwmStatusReset.
 *      - #TT_S_PWM_PROT_PERMANENT_OFF:
 *            Pin is disabled due to overload protection. Protection reset is not possible any more.
 *      - #TT_S_PWM_SHORT_GND:
 *            Short-to-ground detected. For \b high-side PWM pins, this value is superseded by the status
 *            #TT_S_PWM_PROT_ACTIVE.
 *      - #TT_S_PWM_SHORT_BAT:
 *            Short-to-battery detected. For \b low-side PWM pins, this value is superseded by the status
 *            #TT_S_PWM_PROT_ACTIVE.
 *      - #TT_S_PWM_OPEN_LOAD:
 *            Open-load detected.
 *      - #TT_S_PWM_PWR_OFF:
 *            The power to the PWM output has been disabled.
 *      - #TT_S_PWM_BUSY:
 *            Diagnosis is busy determining status.
 *      - #TT_S_PWM_PULSE_LENGTHENED:
 *            The measured pulse-width is larger than the applied pulse width. This can be caused by:
 *            - Short circuit with another signal source
 *            - Open-load condition
 *            - Short-to-ground (low-side outputs only) or short-to-battery (high-side outputs only).
 *      - #TT_S_PWM_PERIOD_MISMATCH:
 *            The measured period time differs significantly from the applied period time. The probable cause for this
 *            status is a short to another signal source.
 *      - #TT_S_PWM_FM_INVALID:
 *            The PWM signal diagnosis is running unstable and may produce invalid results. If this status is reported
 *            sporadically when using the output in a special scenario (e.g. DC motor control via an H-bridge setup)
 *            then it might be caused by disturbances that can't be filtered by the output's diagnosis. In all other
 *            scenarios it must be assumed that the PWM frequency measurement malfunctions.
 *      - #TT_S_PWM_FM_FAULT:
 *             Severe malfunction detected in the PWM frequency measurement mechanism. It is required to deactivate the
 *             output on the first occurrence of this status value. For safety relevant applications it is furthermore
 *             highly recommended to trigger the safe state since the cause of this status value might be a HW fault.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin     ECU connector pin from one of the following pin groups:
 *                      - \ref tt_pwm_hs_4a_cm_fm
 *                      - \ref tt_pwm_ls_4a_cm
 *                      - \ref tt_pwm_ls_4a_cm_fm
 *                      - \ref tt_pwm_hs_8a_cm_fm
 * \param [out] status  PWM output status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    The pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The cycle time of the diagnostics specified in \ref io_drv_cycle_times also applies to the diagnosis of PWM
 *       outputs. To detect sporadic values, the application must call this function within the specified cycle time or
 *       use the status sticky time configuration in #IoPwmInit.
 *
 * \note The duty cycle of a PWM output directly affects the diagnosis of a PWM output. Since the duty cycle is set by
 *       the application software, additional steps are required to correctly diagnose certain conditions. Please read
 *       the information given in \ref tt_pwm_hs_diag and \ref tt_pwm_ls_diag carefully.
 *
 * \note The status #TT_S_PWM_PULSE_LENGTHENED is always reported, for both, the **high-side** and **low-side** PWMs,
 *       if the pulse length measured on the feedback channel does not match the expected pulse length.
 *
 * \note Shortened pulses are considered to originate from an overload scenario. Thus, this kind of pulse-width
 *       deviations is signaled by this function via the status value #TT_S_PWM_PROT_ACTIVE.
 *
 * \note The status #TT_S_PWM_FM_FAULT indicates that the diagnosis for the PWM output is not available anymore and
 *       faults in the output path go undetected. The decision whether to activate the safe state and in which time
 *       frame is left to the application since the severity of this fault depends on the application setup.
 *       E.g., if the application implements its own safeguards for such a fault and other safety relvant outputs by
 *       plausibilizing the output current and the movement of the controlled actuators via independent sensors, a
 *       graceful shutdown is still possible.
 *
 * \note The sticky time for status values configured during initialization (parameter \e cfg.statusStickyTime)
 *       affects the following status values:
 *       - #TT_S_PWM_SHORT_GND
 *       - #TT_S_PWM_SHORT_BAT
 *       - #TT_S_PWM_OPEN_LOAD
 *       - #TT_S_PWM_PULSE_LENGTHENED
 *       - #TT_S_PWM_PERIOD_MISMATCH
 *
 * \attention The following values for \e status \b must be acknowledged using #IoPwmStatusReset to continue operation
 *            after a failed startup test (refer to the \ref io_pwm_operation "PWM output operation"):
 *            - #TT_S_PWM_STARTUP_SHORT_GND
 *            - #TT_S_PWM_STARTUP_OPEN_LOAD
 *            - #TT_S_PWM_STARTUP_SHORT_BAT
 *            - #TT_S_PWM_STARTUP_SHORT_OTHER
 *            If any of the above values is reported after the startup tests are run then the PWM output remains
 *            disabled until the status has been acknowledged using #IoPwmStatusReset. Please notice that the PWM output
 *            might still be on, e.g., in case of #TT_S_PWM_STARTUP_SHORT_BAT or #TT_S_PWM_STARTUP_SHORT_OTHER. It is
 *            the software integrators responsibility to decide for an error reaction. Refer to \ref doc_ref "[FAM-SM]".
 *
 * \attention For the following status values the control signal for the PWM output is disabled. In case the output
 *            stage is damaged (internal short), the output might still be on! Only if #IoAdcVinGet reports a voltage
 *            level that does not actuate the load, the application can assume the output is switched off:
 *            - #TT_S_PWM_PROT_ACTIVE
 *            - #TT_S_PWM_PROT_REENABLE
 *            - #TT_S_PWM_PROT_PERMANENT_OFF
 */
TtErrorType IoPwmStatusGet(TtPinType pin, TtStatusType *const status);

/**
 * \tracehead{8118362, Specification} \sis
 * \brief Checks the status of the given UCM communication channel.
 *
 * \par OS mechanism
 *      This function directly evaluates the given parameters, no communication with the I/O Driver is necessary.
 *
 * \param [in]  pin      ECU connector pin from one of the following pin groups:
 *                       - \ref tt_pwm_hs_4a_cm_fm
 *                       - \ref tt_pwm_ls_4a_cm
 *                       - \ref tt_pwm_ls_4a_cm_fm
 *                       - \ref tt_pwm_hs_8a_cm_fm
 * \param [in]  ucm      Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoPwmInit.
 * \param [out] isEmpty  Status of the given Com-channel FIFO:
 *                       - #TT_TRUE:  The FIFO is empty.
 *                       - #TT_FALSE: The FIFO is not empty.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e pin is a valid ECU connector pin but the \e ucm is not associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoPwmUcmFifoCheck(TtPinType pin, IoPwmUcmType const *const ucm, boolean *const isEmpty);

#ifdef __cplusplus
}
#endif

#endif /* IO_PWM_H_FILE */
