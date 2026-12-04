/**
 * \file IoDrv.h
 *
 * \brief General I/O Driver subsystem.
 *
 * The general I/O Driver subsystem handles the ECU and PXROS initialization and common I/O Driver tasks.
 *
 *
 * PXROS handlers
 * ==============
 *
 * For detailed information please refer to the \ref doc_ref "[FAM-SM]" and the dedicated
 * \ref io_drv_docs_pxros "page on trap- and PXROS handlers".
 *
 * ## PXROS default interrupt handler ##
 *
 * This subsystem implements the default interrupt handler for PXROS \e PxDefaultIntHandler. The handler is called
 * by PXROS for interrupts that do not have a registered handler. Interrupts without handlers may be called in the
 * following scenarios, where the second scenario can be considered theoretical:
 *
 * - A systematic error in the I/O Driver exists where an interrupt is enabled but no handler has been registered.
 * - The MCU triggers a disabled interrupt and thus no handler has been installed.
 *
 * In both scenarios, the \e PxDefaultIntHandler is called and a trap is triggered by the default interrupt handler.
 * On lockstep cores, the trap causes the activation of the safe state and a software reset (see \ref IoDrvTrap.h).
 *
 * ## PXROS abort routine ##
 *
 * This subsystem also provides an implementation for \e PxAbort. As documented in the PXROS manuals, the function
 * \e PxAbort can be substituted with an application specific function. For this PXROS integration the I/O Driver
 * implements the \e PxAbort function and triggers a trap on any call to \e PxAbort. The application cannot provide
 * an implementation for \e PxAbort.
 *
 * ## PXROS default message handling routine ##
 *
 * The \e PxMessageFunDefault is _not_ intended to be overwritten by the application software. However, for the
 * supported PXROS version #IO_DRV_PXROS_REQUIRED_VERSION the function \e PxMessageFunDefault is implemented in a
 * dedicated object file within the PXROS library and could thus be accidentally overwritten by the application.
 *
 * In order to avoid an invalid implementation of \e PxMessageFunDefault, the I/O Driver overwrites the message handling
 * routine with the same behavior as implemented in the default PXROS function: For the error classes \e PXError and
 * \e PXFatal the \e PxMessageFunDefault calls \e PxAbort. Invocations for all other error classes are ignored.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10847667, Specification} \sis
 * The general I/O Driver subsystem does not manage any resources and does therefore not implement
 * \ref io_drv_docs_owner "ownership" checks.
 * \endtrace
 *
 *
 * \trace{7874104, Specification} \process
 * \e IoDrv is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_H_FILE
#define IO_DRV_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "IoDrvLimits.h" // parasoft-suppress OPT-41-4 TTC-STYLE-OPT_41-4 "Tolerated/unused include for limits."
#include "TtError.h"
#include "TtVersion.h"

#include "pxdef.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{7714324, Comment}
 * \brief I/O Driver task priority configuration.
 *
 * The task priorities in the range [0, #IO_DRV_APP_TASKS_PRIO_MIN - 1] are reserved for the I/O Driver tasks. The
 * application must not use those priorities its own tasks. Priorities for application tasks must be in the
 * range [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX], with #IO_DRV_APP_TASKS_PRIO_MAX being the
 * lowest priority.
 *
 * Refer to the documentation for \ref io_drv_docs_setup_link "linking and symbols" for information about the mapping
 * of subsystems and therefore I/O Driver tasks to the corresponding core.
 *
 * \note In case a given subsystem is not available on the ECU variant the configuration of the corresponding tasks
 *       is ignored. E.g., an ECU without any external memories does not support the SAM subsystem and therefore the
 *       priorities \e samSync and \e samAsync are ignored.
 *
 * \note I/O Driver asynchronous tasks are event driven tasks. They are only scheduled and thus only need CPU time if
 *       the application requests a service that is processed via this task. Otherwise, any such task is sleeping and
 *       does not consume any CPU time.
 *
 * \attention The priority of the I/O Driver asynchronous task has to be chosen wisely. It must be low enough such that
 *            it cannot disturb realtime tasks of the application, but high enough to be scheduled and to prevent
 *            starvation.
 */
typedef struct
{
    uint8 feeSync;  /**< Priority of the I/O Driver FEE synchronous task. */
    uint8 feeAsync; /**< Priority of the I/O Driver FEE asynchronous task. */
    uint8 samSync;  /**< Priority of the I/O Driver SAM synchronous task. */
    uint8 samAsync; /**< Priority of the I/O Driver SAM asynchronous task. */
} IoDrvTaskPrioType;

/**
 * \tracehead{7714326, Comment}
 * \brief I/O cycle time configuration.
 *
 * The given times define the period with which the corresponding pins will be handled. E.g., new setpoints for the
 * low power outputs (LPOs) are applied with the given period.
 */
typedef struct
{
    /**
     * \brief Cycle time in milliseconds for the dedicated timer inputs (TINs).
     * The allowed range is [#IO_DRV_TIN_CYCLE_TIME_MIN, #IO_DRV_TIN_CYCLE_TIME_MAX].
     */
    uint16 tin;
    /**
     * \brief Cycle time in milliseconds for the low power outputs (LPOs).
     * The allowed range is [#IO_DRV_LPO_CYCLE_TIME_MIN, #IO_DRV_LPO_CYCLE_TIME_MAX].
     */
    uint16 lpo;
} IoDrvCycleTimeType;

/**
 * \tracehead{10847673, Comment}
 * \brief I/O Driver debug configuration.
 *
 * The options in this configuration only allow to modify the behavior of the I/O Driver while debugging. They do
 * not have influence on production software, i.e., any value can be used and no dedicated configuration is necessary.
 *
 * \note Using breakpoints and/or stepping through the execution of an application using a hardware debugger can lead
 *       to timing violations of the I/O Driver execution which in turn trigger runtime assertions implemented in the
 *       I/O Driver. In general, step debugging and breakpoints always break the execution flow of the I/O Driver and
 *       therefore the execution cannot be resumed after stopping a core due to a breakpoint or step debugging.
 *
 * \note By default, any violation of a runtime assertion in the I/O Driver triggers a trap. Therefore, when step
 *       debugging an application, it might be necessary to set the flag \e noTrapOnDrvAssert to #TT_TRUE.
 *       Please refer to the documentation of the \e noTrapOnDrvAssert field.
 */
typedef struct
{
    /**
     * \brief Enables/disables the \e debug statement for the I/O Driver trap handler.
     *
     * - #TT_FALSE: After a trap record has been created, the trap handler executes a \e debug instruction.
     * - #TT_TRUE:  The execution of the \e debug instruction is skipped (any value unequal #TT_FALSE is interpreted
     *              as #TT_TRUE).
     *
     * The \e debug instruction causes a "Debug Event" if a debugger is attached (debug mode is enabled, i.e.,
     * \e DBGSR.DE == 1). If no debugger is attached, the instruction executes a no-operation \e NOP. Setting this
     * flag to #TT_TRUE will prevent the I/O Driver from executing a \e debug instruction, please refer to
     * \ref io_drv_trap_dbg_flow.
     */
    boolean noDebugOnTrap;
    /**
     * \brief Enables/disables \e runtime assertions in the I/O Driver when a debugger is attached.
     *
     * The exact behavior is the following:
     * - If \e noTrapOnDrvAssert is set to #TT_FALSE, then a violation of any runtime assertion in the I/O Driver always
     *   leads to a trap. The behavior as specified for \e noDebugOnTrap applies:
     *      - If \e noDebugOnTrap is also set to #TT_FALSE, then the trap triggered by the runtime assertion will also
     *        cause a "Debug Event" and, if a debugger is attached, halts the execution of the CPU.
     *      - If \e noDebugOnTrap is set to any value that is not #TT_FALSE, the trap triggered by the runtime assertion
     *        will \b not lead to a "Debug Event" and the execution continues, eventually leading to a reset. Please
     *        refer to \ref io_drv_trap_dbg_flow.
     * - If \e noTrapOnDrvAssert is set to \b #TT_TRUE and a debugger is attached, then \b no trap is triggered for
     *   violations of runtime assertions. Also, no "Debug Event" is generated, the execution continues.
     *
     * If \b no debugger is attached the flag \e noTrapOnDrvAssert has no effect and runtime assertions in the I/O
     * Driver will always lead to a trap.
     */
    boolean noTrapOnDrvAssert;
} IoDrvDbgType;

/**
 * \tracehead{5312974, Comment}
 * \brief I/O Driver configuration.
 *
 * \note The configuration provided with this structure is \b global. Only the configuration passed to #IoDrvInit for
 *       the \b master core is used, i.e., all fields are ignored for the configuration of any core that is not the
 *       master core.
 */
typedef struct
{
    IoDrvTaskPrioType taskPriorities; /**< Priorities of I/O Driver tasks. */
    IoDrvCycleTimeType cycleTimes;    /**< Cycle time configuration. */
    IoDrvDbgType dbg;                 /**< Debug configuration. */
} IoDrvInitType;

/**
 * \tracehead{7100322, Comment}
 * \brief Maximum string length of the I/O Driver version string provided by #IoDrvVersionInfoGet.
 *
 * The function #IoDrvVersionInfoGet provides a reference to the constant I/O Driver version data. If this data needs to
 * be transferred to a local buffer, this buffer must be of size #IO_DRV_VERSION_INFO_MAX_STRLEN + 1.
 */
#define IO_DRV_VERSION_INFO_MAX_STRLEN 127U

/**
 * \tracehead{8019962, Comment}
 * \brief Driver event type (see \ref io_drv_evt).
 */
typedef uint8 IoDrvEvtType;

/**
 * \tracehead{8019964, Comment}
 * \section io_drv_evt I/O Driver events.
 * \name
 *
 * Value definitions for #IoDrvEvtType. Internally, the I/O Driver executes certain actions periodically, e.g., the
 * conversion of ADC samples or transferring results. These \e driver events can be useful for the application, e.g.,
 * to immediately react on input changes.
 *
 * For the following events it is possible to register a notification for a user task via #IoDrvEvtRegister.
 * \{ */
#define IO_DRV_EVT_EOC_1MS 0U /**< End of conversion event for current measurements of all outputs, 1 ms period. */
#define IO_DRV_EVT_EOC_2MS 1U /**< End of conversion event for ADC inputs, 2 ms period. */
#define IO_DRV_EVT_MAX     2U
/** \} */

/**
 * \tracehead{8789588, Comment}
 * \brief PXROS version required by the I/O Driver.
 *
 * The exact PXROS version including the TriCore derivate is specified by this string and is checked during
 * initialization by the call to the I/O Driver function #IoDrvTasksInit. It is not allowed to use the I/O Driver with
 * any other PXROS version.
 */
#define IO_DRV_PXROS_REQUIRED_VERSION                          \
    "@(#)  PXROS-HR Kernel v8.2.0 HighTec EDV-Systeme GmbH \n" \
    " @(#)  Revision:  95786e7119f28205 \n"                    \
    " @(#)  AURIX TC3xx, TriCore TC1.6.2"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5941657, Specification} \sis
 * \brief Initializes the I/O Driver.
 *
 * \param [in] cfg  I/O Driver configuration options.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called.
 *
 * On any other core that is not the master core this function does not perform any actions. The function returns
 * #TT_E_OK or #TT_E_ALREADY_INITIALIZED if it already has been executed on the master core.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-1-mode]
 *
 * \note This function must be called once, after the C startup code. The function must at least be called on the
 *       master core (with index #TT_BSP_CPU_MASTER_CORE_IDX).
 */
TtErrorType IoDrvInit(IoDrvInitType const *const cfg);

/**
 * \tracehead{4824567, Specification} \sis
 * \brief Configures the PXROS tick interrupt to the given time base.
 *
 * \param [in] timeBase  Time base in us, must be set to #IO_DRV_TIMEBASE_US (see note).
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-1-mode]
 *
 * \note Currently, this function only accepts #IO_DRV_TIMEBASE_US for the parameter \e timeBase. This parameter exists
 *       for compatibility reasons and might accept values other than #IO_DRV_TIMEBASE_US in future versions.
 *
 * \note This function must be called by the initialization task of each core before creating any other tasks. It
 *       must must be called on \b all available cores including non-lockstep cores. Calling this function outside of
 *       any task is not allowed; doing so will always lead to a trap.
 *
 * \note If this function is not called on all cores, then all initialization tasks that have called this function
 *       block indefinitely due to the missing calls to #IoDrvOsTimebaseInit.
 */
TtErrorType IoDrvOsTimebaseInit(uint32 timeBase);

/**
 * \tracehead{6498129, Specification} \sis
 * \brief Retrieves the configured time base.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism is used.
 *
 * \param [out] timeBase  Pointer to which the time base configured with #IoDrvOsTimebaseInit is written to.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  The function #IoDrvOsTimebaseInit has not been called yet.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDrvOsTimebaseGet(uint32 *const timeBase);

/**
 * \tracehead{5941659, Specification} \sis
 * \brief Initializes all I/O Driver tasks and checks the PXROS version.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NOT_INITIALIZED      At least one of #IoDrvInit and #IoDrvOsTimebaseInit has not been called yet.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called on this core.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 * \retval #TT_E_NOT_SUPPORTED        The version of the linked PXROS does not match #IO_DRV_PXROS_REQUIRED_VERSION.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 *
 * If the version of the linked PXROS doesn't match the one mentioned in driver release documentation, I/O Driver
 * tasks will not be initialized and #TT_E_NOT_SUPPORTED is returned.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-1-mode]
 *
 * \note This function must be called by the initialization task of each core before creating any other tasks. It
 *       must be called on \b all available cores including non-lockstep cores. The I/O Driver does not work on any
 *       core where this function has not been called.
 *
 * \note Calling this function outside of any task is not allowed; doing so will always lead to a trap.
 */
TtErrorType IoDrvTasksInit(void);

/**
 * \tracehead{8213477, Specification} \sis
 * \brief Completes the I/O Driver tasks initialization.
 *
 * This function ensures that the initialization of all driver tasks has been completed on all cores. After the
 * completion of this function user tasks on all cores are able to communicate with the driver tasks.
 *
 * This function reduces the initialization task's priority to _#IO_DRV_APP_TASKS_PRIO_MIN - 1_ and thereby already
 * starts the execution of all I/O Driver tasks. The function blocks the execution of the initialization tasks on all
 * cores until the supply voltage of the ECU is considered stable; refer to \ref doc_ref "[FAM-SYSM]" for the power-on
 * and power-off thresholds monitored by the I/O Driver.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NOT_INITIALIZED      The function #IoDrvTasksInit has not been called yet.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called on this core.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function must be called by the initialization task \b after #IoDrvTasksInit on \b all available cores. The
 *       function blocks the execution until the task initialization and supply monitoring is complete on all cores.
 *       Calling this function outside of any task is not allowed, doing so will always lead to a trap.
 *
 * \note This function must be called \b after all units with a dedicated I/O Driver task initialization function,
 *       i.e., functions with the name \e Io[Unit]TasksInit, have been called.
 *
 * \attention It is \b not allowed to increase the priority of the initialization task after executing this function
 *            since this prevents the execution of the I/O Driver tasks.
 */
TtErrorType IoDrvTasksInitComplete(void);

/**
 * \tracehead{7101180, Specification} \sis
 * \brief Retrieves the I/O Driver version.
 *
 * This function provides the I/O Driver version as #TtVersionType.
 *
 * \par OS mechanism
 *      This function provides a direct reference to the constant I/O Driver version data.
 *
 * \return Memory location of the I/O Driver version information of type #TtVersionType.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtVersionType const *IoDrvVersionGet(void);

/**
 * \tracehead{7100324, Specification} \sis
 * \brief Retrieves the I/O Driver version information.
 *
 * This function provides the I/O Driver version string which uses the following format:
 * _MAJOR.MINOR.PATCH-[pre-release-tag]+[build-meta-tag]_.
 *
 * Series releases only provide the version as string _MAJOR.MINOR.PATCH+[build-meta-tag]_.
 *
 * \par OS mechanism
 *      This function provides a direct reference to the constant I/O Driver version data.
 *
 * \return Memory location of the I/O Driver version string.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Use \e strcpy in case this information needs to be transferred to a local buffer (the buffer needs to be of
 *       size #IO_DRV_VERSION_INFO_MAX_STRLEN + 1).
 */
uint8 const *IoDrvVersionInfoGet(void);

/**
 * \tracehead{8019966, Specification} \sis
 * \brief Registers the calling task for the given I/O Driver event.
 *
 * On each core and for each \ref io_drv_evt "driver event", it is possible to register a \b single user task to receive
 * an event notification each time the driver event occurs, i.e.:
 *
 * On each core and for each driver event \e drvEvt exactly one task can call this function to receive a notification
 * with the configured value \e usrEvt each time the event \e drvEvt occurs.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] drvEvt  \ref io_drv_evt.
 * \param [in] usrEvt  Event mask to use for the driver event.

 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED      #IoDrvInit has not been called yet.
 * \retval #TT_E_ALREADY_INITIALIZED  A task has already been registered for the given \e drvEvt on this core.
 * \retval #TT_E_NOT_SUPPORTED        Events are not available on the executing core (e.g., non-lockstep cores).
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes, for different values of _drvEvt_]
 * \remark Privilege level: [user-0-mode]
 *
 * \note It is only possible to register **one task for each event and CPU core**. It is thus possible to register two
 *       different tasks for the same event if they run on different cores.
 *
 * \attention This notification cannot be used for an exact synchronization of tasks since the signaling of events
 *            is not guaranteed to be 100 % simultaneous since the I/O Driver essentially signals each registered task
 *            sequentially in a loop. Tasks on different cores are therefore receiving this event with a minimal
 *            delay of a few instruction cycles which might, however, be considered too large for synchronization.
 */
TtErrorType IoDrvEvtRegister(IoDrvEvtType drvEvt, PxEvents_t usrEvt);

/**
 * \tracehead{10847675, Specification} \sis
 * \brief I/O Driver message handling routine for PXROS.
 *
 * This function implements the same behavior as the default message handling routine provided by PXROS. For the error
 * classes \e PXError and \e PXFatal passed for \e msgClass the function calls \e PxAbort with the given \e err.
 * Invocations for all other error classes are ignored.

 * \param [in] msgClass  PXROS error class.
 * \param [in] err       PXROS error number.
 * \param [in] arg1      Unused argument.
 * \param [in] arg2      Unused argument.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note As \ref io_drv_docs_pxros_err "documented", this routine must be installed as message handling routine.
 */
void IoDrvPxMsgHdl(PxMessageClass_t msgClass, PxError_t err, PxArg_t arg1, PxArg_t arg2);

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_H_FILE */
