/**
 * \file IoSsw.h
 *
 * \brief I/O Safety Switch (SSW) subsystem.
 *
 * ECU initialization
 * ==================
 *
 * Safety switch state
 * ===================
 * \anchor io_ssw_state
 *
 * The safety switches are driven by a charge pump that is controlled with a 500 kHz PWM signal. Therefore a new state,
 * requested using #IoSswSet, is not applied immediately due to the response time needed by the charge pump.
 *
 * - \e Enabling a safety switch means setting the duty cycle of the control signal for the charge pump to 50 %.
 * - \e Disabling a safety switch means setting the duty cycle of the control signal for the charge pump to 0 %.
 *
 * The function #IoSswGet provides the the current state of a safety switch. It can therefore be used to verify whether
 * the state requested via #IoSswSet has already been applied (end-to-end check).
 *
 * Safety switch operation
 * =======================
 * \anchor io_ssw_operation
 *
 * The safety switches are operated by the application software and implement a redundant shut-off path for
 * safety-related outputs. The following describes the necessary procedure that needs to be followed by the application:
 *
 * ## Initial state and startup ##
 *
 * Initially the safety switches are \b disabled, #IoSswStatusGet reports #TT_S_SSW_STARTUP to indicate that
 * the startup tests are not yet executed.
 *
 * The application initiates the ECU startup tests using #IoEcuInitComplete. While the startup tests are still
 * executing the status of the device remains #TT_S_SSW_STARTUP.
 *
 * \attention The I/O Driver does \b not prevent calling #IoSswSet before executing the startup tests.
 *
 * The function #IoSswSet can be called at any time. The target value is stored by the I/O Driver internally and is
 * immediately applied after the startup tests have been executed successfully, or the user has acknowledged the status
 * reported for the safety switch device. More details are provided below.
 *
 * ## Normal operation ##
 *
 * If no error is detected by the startup tests, the status of the safety switch is set to #TT_S_OK. The \e state
 * of the safety switch remains \b disabled unless #IoSswSet has ben called before the completion of the startup tests.
 *
 * In case #IoSswSet has been called before the startup tests have been completed, the last target value passed to
 * #IoSswSet is immediately applied by the I/O Driver. Therefore, in such a case the safety switch only remains
 * \b disabled if the last target value passed to #IoSswSet was #TT_FALSE.
 *
 * ## Handling of errors detected by the startup tests ##
 *
 * If errors are detected by the startup tests, the function #IoSswStatusGet reports any of the status
 * \e TT_S_SSW_STARTUP_[err], where \e err indicates the actual error (refer to the documentation of #IoSswStatusGet);
 * the safety switch remains \b disabled.
 *
 * \attention Errors detected by the startup tests indicate that the a safe operation of the safety switches is \b not
 *            possible. Please refer to \ref doc_ref "[FAM-SM]".
 *
 * \attention For the status #TT_S_SSW_STARTUP_SHORT_BAT only the control signal of the safety switch is disabled. This
 *            error is especially dangerous since it indicates that the safety switch is incapable of cutting the power
 *            to the safety-related output stages. The root cause can be a damaged safety switch or a short-to-battery
 *            condition on an output stage (output stages are reverse conducting).
 *
 * The application must decide how to proceed in case of errors. If an error can be tolerated in the current driving
 * cycle, the application calls the function #IoSswStatusReset to \e acknowledge the error on the safety switch
 * device.
 *
 * Once acknowledged, the safety switch behaves as if the startup tests completed normally: In case #IoSswSet has been
 * called before the error has been acknowledged by the application, the target value passed to #IoSswSet is immediately
 * applied by the I/O Driver. If #IoSswSet has not been called before, the output remains
 * \b off.
 *
 *
 * Effects on outputs
 * ==================
 *
 * Safety switches have a direct effect on outputs since they control the power supply of a certain set of outputs.
 * While a safety switch is \b disabled the power supply of the affected outputs is switched off, the application
 * cannot activate the output. This is indicated by the \e StatusGet function of the corresponding output,
 * reporting the status \e PWR_OFF.
 *
 *
 * Ownership of SSWs
 * ========================
 * \anchor io_ssw_ownership
 *
 * \trace{9891835, Specification} \sis
 * The I/O Safety Switch (SSW) subsystem uses \ref io_drv_docs_owner "implicit and explicit ownership" to ensure freedom
 * from interference for SSW devices.
 * \endtrace
 *
 * As documented in #IoSswInit, safety switch devices are automatically initialized by the I/O Driver. The functions
 * #IoSswInit and #IoSswDeInit, however, must still be used by the application in case it needs to control the
 * corresponding SSW device: The call to #IoSswInit is implicitly required for controlling the SSW device since UCMs
 * are used to modify the state of the SSW device.
 *
 * Safe user tasks must claim ownership of SSW devices that are considered safety-related by the application software.
 *
 * \note Claiming ownership of an SSW device prevents any unsafe user task from modifying the SSW state during runtime.
 *
 *
 * \trace{8052148, Specification} \process
 * \e IoSsw is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_SSW_H_FILE
#define IO_SSW_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtSsw.h"
#include "TtSswCfg.h"
#include "TtStatus.h"
#include "UcmFifoTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{6875265, Comment}
 * \brief Buffer size of UCM FIFO used for sending the target value to the I/O Driver task.
 *
 * \note The size of the FIFO is actually one but for the FIFO implementation a "+1" is necessary.
 */
#define IO_SSW_VALUE_BUFFER_SIZE (1U + 1U)

/**
 * \tracehead{6875269, Comment}
 * \brief SSW UCM producer type.
 *
 * Each device that has been initialized for SSW has an assigned UCM producer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user. For #IoSswDeInit and #IoSswSet, the device is passed together with the corresponding UCM producer.
 *
 * \note UCM data objects replace OS mechanisms for better performance. It must be located in the protected context of
 *       the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    /** \tracehead{10730300, Comment} PWM UCM producer data. */
    struct
    {
        UcmFifoProducerType producer;             /**< UCM producer instance. */
        boolean buffer[IO_SSW_VALUE_BUFFER_SIZE]; /**< UCM FIFO buffer for setting output value. */
    } outputValue;
    TtSswDevType dev; /**< UCM producer referred SSW device. */
} IoSswUcmType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{6875273, Specification} \sis
 * \brief Initializes user control and configures the given safety switch.
 *
 * The safety switch driver is initialized during ECU startup automatically. This function only updates the
 * configuration parameters of the safety switch and claims ownership for the calling task
 * (refer to \ref doc_ref "[FAM-SWM]" and the note below).
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given SSW device and establishes the
 *      communication channel between the \e IoSsw and the \e IoDrv subsystems.
 *
 * \param [in]  dev  SSW device, one of \ref tt_ssw_devices
 * \param [in]  cfg  Safety switch configuration, see #TtSswCfgType.
 * \param [out] ucm  Com-channel for communication with driver task, see #IoSswUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Safety switch has already been initialized.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the SSW device.
 *                                    See also, \ref io_drv_docs_owner.
 *
 * For any task that is not the owner of the SSW device, the error code #TT_E_NOT_THE_OWNER is returned if the
 * SSW device has already been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * The return code #TT_E_INVALID_PARAMETER is also used if \e dev is not a safety switch device.
 *
 * Diagnostics for SSW devices are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Initializing the safety switch subsystem is necessary if the application needs to operate the safety switches
 *       separately (i.e. to disable only single safety switches for limp-home modes or to do application specific
 *       startup tests).
 *
 * \note The reverse polarity protection can not be initialized by this function. The functions #IoSswGet and
 *       #IoSswStatusGet can be used without initialization.
 */
TtErrorType IoSswInit(TtSswDevType dev, TtSswCfgType const *const cfg, IoSswUcmType *const ucm);

/**
 * \tracehead{6875275, Specification} \sis
 * \brief Deinitializes user control for the given safety switch.
 *
 * Calling this function does only deactivate the user control for the safety switches. The safety switches remain
 * operational after calling this function. The configuration parameters applied by a previous call of #IoSswInit stay
 * active.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize the given SSW device and tears down the
 *      communication channel between the \e IoSsw and the \e IoDrv subsystems.
 *
 * \param [in]  dev  SSW device, one of \ref tt_ssw_devices
 * \param [out] ucm  Com-channel for communication with driver task, see #IoSswUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Safety switch has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the SSW device.
 *                                  See also, \ref io_drv_docs_owner.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case \e dev is a valid SSW device but the \e ucm is not
 * associated with the given SSW device.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The reverse polarity protection cannot be deinitialized by this function.
 */
TtErrorType IoSswDeInit(TtSswDevType dev, IoSswUcmType *const ucm);

/**
 * \tracehead{6875277, Specification} \sis
 * \brief Enables/disables the given safety switch.
 *
 * This function passes the target state to the I/O Driver which applies the new state asynchronously. No error is
 * reported by this function in case the safety switch does not accept a new target state due to its status, i.e., the
 * state will not change before or during the startup test (#TT_S_SSW_STARTUP), or in case of errors
 * (#TT_S_SSW_PROT_PERMANENT_OFF or any of the \e TT_S_SSW_STARTUP_[err] states). Only if the function #IoSswStatusGet
 * provides the status #TT_S_OK the value is applied. Alternatively, #IoSswGet can be used to verify if the set value
 * has been applied (as documented in the \ref io_ssw_state "Introduction").
 *
 * \par OS mechanism
 *      For better performance this function sends the target state via a UCM data object to the I/O Driver task.
 *
 * \param [in] dev     SSW device, one of \ref tt_ssw_devices
 * \param [in] enable  Enable/disable:
 *                     - #TT_TRUE : Enable safety switch (any value unequal #TT_FALSE is interpreted as #TT_TRUE).
 *                     - #TT_FALSE: Disable safety switch.
 * \param [out] ucm    Com-channel for communication with driver task, see #IoSswUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Safety switch has not been initialized.
 * \retval #TT_E_SEQUENCE_ERROR     The function has been called too often. Safety switches can be updated with the
 *                                  update rate specified in \ref io_drv_cycle_times.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e dev is a valid SSW device but the \e ucm is not associated with the given SSW device.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention As outlined in the \ref io_ssw_operation "section on the safety switch operation", this function stores
 *            the new target state. If called before the completion of the startup tests this new target state will be
 *            immediately applied if the startup test was successful or after the application acknowledges startup test
 *            errors using #IoSswStatusReset.
 *
 * \note Reverse polarity protection devices cannot be controlled by this function.
 *
 * \note No ownership checks are performed by this function. It is assumed that only the owning task has write access
 *       to the \e ucm data object. For any task that is not the owner, calling this function with the correct \e ucm
 *       object will lead to a memory access violation and therefore to a trap.
 */
TtErrorType IoSswSet(TtSswDevType dev, boolean enable, IoSswUcmType *const ucm);

/**
 * \tracehead{6875279, Specification} \sis
 * \brief Gets the state of the given safety switch.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  dev      SSW device, one of \ref tt_ssw_devices
 * \param [out] enabled  Device state:
 *                       - #TT_TRUE : Device enabled.
 *                       - #TT_FALSE: Device disabled.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note A new target state, requested using #IoSswSet, is not reflected immediately by this function due to the
 *       response time needed by the charge pump (refer to the \ref io_ssw_state "introduction"). This function allows
 *       to perform an end-to-end check of for the state of the device.
 *
 * \note The state of reverse polarity protection devices cannot be read by this function.
 */
TtErrorType IoSswGet(TtSswDevType dev, boolean *const enabled);

/**
 * \tracehead{8052150, Specification} \sis
 * \brief Resets permanent status values determined during the safety switch startup test and enables user control.
 *
 * The following status values can be reset:
 * - #TT_S_SSW_STARTUP_SHORT_GND
 * - #TT_S_SSW_STARTUP_SHORT_BAT
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to reset the status of the given SSW device.
 *
 * \param [in] dev  SSW device, one of \ref tt_ssw_devices
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_SEQUENCE_ERROR     No permanent status value present (reset impossible).
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the SSW device.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention Problems detected by the startup test indicate a malfunction of the safety switch or a short to battery
 *            condition on one of its associated high side outputs. Especially #TT_S_SSW_STARTUP_SHORT_BAT represents
 *            a dangerous situation because the safety switch is incapable of cutting the power to the safety-related
 *            outputs stages. Refer to \ref doc_ref "[FAM-SM]".
 *
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoSswStatusGet,
 *       and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a single message to
 *       reset a specific status value does not increase the OS overhead noticeably, however, cyclically calling this
 *       function does. See also, \ref doc_ref "[FAM-SWM]".
 *
 * \note The status values of the reverse polarity protection devices cannot be reset by this function.
 */
TtErrorType IoSswStatusReset(TtSswDevType dev);

/**
 * \tracehead{6875281, Specification} \sis
 * \brief Gets the status of the given safety switch.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_SSW_STARTUP:
 *            The SSW driver is in the startup state waiting for the completion of the startup tests. User control over
 *            the safety switches is disabled.
 *      - #TT_S_SSW_STARTUP_SHORT_GND:
 *            Safety switch defect detected during startup. The safety switch cannot be enabled. Possible root causes
 *            are a short to ground level on the ECU or a malfunction in the charge pump that controls the safety switch
 *            (refer to \ref io_ssw_state "Introduction").
 *      - #TT_S_SSW_STARTUP_SHORT_BAT:
 *            Severe safety switch defect detected during startup! Safety switch is probably shorted to battery voltage
 *            and cannot be turned off! No output stage powered by the affected safety switch should be enabled.
 *      - #TT_S_SSW_STARTUP_SHORT_OTHER:
 *            Severe safety switch defect detected during startup! Safety switches are probably shorted to each other.
 *            Safety switch cannot be reliably turned off! No output stage powered by the affected safety switch should
 *            be enabled.
 *      - #TT_S_SSW_PROT_PERMANENT_OFF:
 *            Overload/voltage drop detected (can only be detected when the safety switch is enabled). The safety
 *            switch/reverse polarity protection is turned off permanently if this condition occurs.
 *      - #TT_S_SSW_SHORT_BAT:
 *            Short to battery voltage detected (can only be detected when safety switch is disabled). This means that
 *            either the safety switch is damaged or it has a short to another signal source via one of its associated
 *            output stages. The safety switch can still be enabled by the user if this status is being reported.
 *      - #TT_S_SSW_PWR_OFF:
 *            The safety switch has been disabled by the I/O Driver because the safe state was initiated. User
 *            control over the safety switches is disabled.
 *      - #TT_S_SSW_BUSY:
 *            Diagnosis is busy determining the status.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  dev     SSW device, one of \ref tt_ssw_devices
 * \param [out] status  SSW status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note A voltage drop on the safety switch means that the voltage after the safety switch dropped under a critical
 *       limit and the majority of the battery voltage is applied on the safety switch if put under load. This leads to
 *       a tremendous increase of power dissipation on the safety switch. The root cause for this status might be a
 *       failure in the safety switch control. To avoid further damage the affected safety switch is disabled
 *       permanently for the current driving cycle.
 *
 * \note A voltage drop on the reverse polarity protection means that the voltage on the gate of the reverse polarity
 *       protection FET dropped under a critical limit and the majority of the battery voltage is applied on the reverse
 *       polarity protection if put under load. This leads to a tremendous increase of power dissipation on the reverse
 *       polarity protection FET. The root cause for this status might be a failure in the reverse polarity protection
 *       control. To avoid further damage the reverse polarity protection is disabled permanently for the current
 *       driving cycle.
 *
 * \note The cycle time of the diagnostics specified in \ref io_drv_cycle_times also applies to the diagnosis of safety
 *       switches. To detect sporadic values, the application must call this function within the specified cycle time or
 *       use the status sticky time configuration in #IoSswInit.
 *
 * \note The \e cfg.statusStickyTime may not be respected if there's another important status that needs to be reported.
 *       Status values that are in their healing phase are overwritten by active status values.
 *
 * \note The sticky time for status values applied during initialization (parameter \e cfg.statusStickyTime) affects the
 *       following status values:
 *       - #TT_S_SSW_SHORT_BAT
 *
 * \attention The following values for \e status \b must be acknowledged using #IoSswStatusReset to continue operation
 *            after a failed startup test (refer to the \ref io_ssw_operation "safety switch operation"):
 *            - #TT_S_SSW_STARTUP_SHORT_GND
 *            - #TT_S_SSW_STARTUP_SHORT_BAT
 *            If any of the above values is reported after the startup tests are executed then the safety switch remains
 *            disabled until the status has been acknowledged using #IoSswStatusReset. Please notice that the output of
 *            the safety switch might still be on, e.g., in case of #TT_S_SSW_STARTUP_SHORT_BAT. It is the software
 *            integrator's responsibility to decide for an error reaction. Refer to \ref doc_ref "[FAM-SM]".
 *
 * \attention The application must decide whether or not the reported startup test errors can be tolerated and thus
 *            whether it is acceptable to drive the safety switches.
 */
TtErrorType IoSswStatusGet(TtSswDevType dev, TtStatusType *const status);

/**
 * \tracehead{8052152, Specification} \sis
 * \brief Checks the status of the given UCM communication channel.
 *
 * \par OS mechanism
 *      This function directly evaluates the given parameters, no communication with the I/O Driver is necessary.
 *
 * \param [in]  dev      SSW device, one of \ref tt_ssw_devices
 * \param [in]  ucm      Com-channel for communication with driver task, see #IoSswUcmType.
 * \param [out] isEmpty  Status of the given Com-channel FIFO:
 *                       - #TT_TRUE   The FIFO is empty.
 *                       - #TT_FALSE  The FIFO is not empty.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    SSW device has not been initialized before.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e dev is a valid SSW device but the \e ucm is not associated with the given SSW device.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSswUcmFifoCheck(TtSswDevType dev, IoSswUcmType const *const ucm, boolean *const isEmpty);

#ifdef __cplusplus
}
#endif

#endif /* IO_SSW_H_FILE */
