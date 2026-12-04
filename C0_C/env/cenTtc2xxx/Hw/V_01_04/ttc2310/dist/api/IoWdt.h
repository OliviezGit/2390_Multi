/**
 * \file IoWdt.h
 *
 * \brief I/O Watchdog Timer (WDT) subsystem.
 *
 *
 * \section io_wdt_concept Watchdog supervision concept
 *
 * This subsystem implements a transparent software interface for the watchdogs on the ECU. A single interface is
 * provided for all watchdogs, allowing to register \b periodic tasks for supervision. The handling of the internal and
 * external watchdogs is implemented by the I/O Driver, no direct access is available for the application. Supervision
 * of user tasks is available on each \b lockstep core. Any periodic task may register itself for supervision by calling
 * the function #IoWdtRegister.
 *
 * \note The number of tasks that can register for supervision is limited by the available task priorities per core.
 *       On each core at most #IO_WDT_TASKS_PER_CORE_MAX can register themselves for supervision.
 *
 * \note This supervision is only implemented for \b periodic tasks, i.e., this supervision is intended to be used for
 *       tasks which are executed with a fixed cycle time. The supervision of execution times of cyclic tasks which do
 *       not run with a fixed period, or the supervision of tasks that are executed on request by other tasks, is not
 *       supported by this subsystem.
 *
 *
 * \section io_wdt_window Watchdog supervision configuration
 *
 * The configuration of the task supervision is performed using the configuration parameter #IoWdtCfgType of the
 * function #IoWdtRegister.
 *
 * Any task registering for supervision using #IoWdtRegister specifies the upper limit \e limits.max of its supervision
 * window in milliseconds. E.g., if a task using maximum supervision timeout of 2 ms does not call #IoWdtService within
 * this upper limit, then the I/O Driver will report a violation (see below). The configuration of an upper limit of the
 * supervision window is \b mandatory (see #IoWdtCfgType).
 *
 * Optionally, tasks can also enable the lower limit \e limits.min check, ensuring that #IoWdtService can only be called
 * exactly \b once within the specified lower limit. Calling #IoWdtService more than once will again lead to a violation
 * of the supervision parameters.
 *
 * The parameter \e onError specifies the error behavior executed by the I/O Driver upon a violation of the supervision
 * parameters. The error behavior of safety-related user tasks must either be configured to the value
 * #E_IO_WDT_ON_ERROR_RESET_ECU, thus leading to an ECU reset on an error, or to the activation of the safe state
 * using the value #E_IO_WDT_ON_ERROR_ENTER_SAFE_STATE.
 *
 * For other tasks, the behavior #E_IO_WDT_ON_ERROR_STOP_SUPERVISION instructs the I/O Driver to stop monitoring the
 * user task on a violation of the supervision parameters; the violation will be reported via the \e StatusGet function.
 * Therefore, to ensure that a stuck application will always be detected, another user task must monitor the status of
 * every other task using the behavior #E_IO_WDT_ON_ERROR_STOP_SUPERVISION by calling any of the available
 * \e StatusGet functions.
 *
 * \note At least one of the user tasks should use the \e onError behavior #E_IO_WDT_ON_ERROR_RESET_ECU, e.g.,
 *       the user task that is monitoring the safe state and/or is monitoring the supervision status of other user
 *       tasks. Otherwise, upon a software error, the ECU might become unresponsive due to a SW fault.
 *
 * The optional parameter \e limits.initMax can be used to time out the task initialization, i.e., the time in
 * milliseconds between the call to #IoWdtRegister and the first call to #IoWdtService. A value of _0_ disables the
 * initialization timeout.
 *
 *
 * \section io_wdt_usecases Usecases
 *
 * \subsection io_wdt_uc_init Initialization timeout
 *
 * Without specifying an initialization timeout, the task supervision starts with the first call to #IoWdtService. If
 * the task activation time is important for the application, the parameter \e limits.initMax allows to specify a
 * maximum timeout from the call to #IoWdtRegister until the first call to #IoWdtService.
 *
 * \subsection io_wdt_uc_mon Watchdog monitoring
 *
 * For classic watchdog monitoring, the #IoWdtCfgType must provide a valid upper limit \e limits.max and does not use
 * any lower limit in its supervision parameters, i.e., \e limits.min is set to _0_. In such a scenario the I/O Driver
 * checks that the function #IoWdtService is called **at least once** every \e limits.max milliseconds: Upon each call
 * to #IoWdtService the supervision timeout is reset and the calling task again must call #IoWdtService within
 * \e limits.max milliseconds.
 *
 * This type of monitoring only ensures that #IoWdtService is called within the specified timeout, but it does not
 * check that the task is not stuck in a loop, calling #IoWdtService indefinitely.
 *
 * \note When specifiying a task cycle time and therefore also the limits for the cycle time supervision it is important
 *       to also take task pre-emption into account, i.e., a cyclic task may be pre-empted by a task with a higher
 *       priority. The cycle time of a task must be chosen such that the task execution including pre-emption times does
 *       not exceed the task's cycle time. Specifying the desired \e limit.max will lead to a supervision timeout if the
 *       excecution time exceeds the task's cycle time.
 *
 * \subsection io_wdt_uc_sup Supervision window
 *
 * If a lower limit \e limits.min is specified the I/O Driver also ensures that there is a minimum time between calls to
 * #IoWdtService, e.g., to ensure that a task is not stuck in a servicing loop.
 *
 * Upon a successful call to #IoWdtService, both the minimum and maximum supervision timeouts are reset, the user
 * task must call #IoWdtService not earlier than \e limits.min and not later than \e limits.max milliseconds after the
 * previous call to #IoWdtService.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10655369, Specification} \sis
 * The I/O Watchdog Timer (WDT) subsystem does not manage any resources and does therefore not implement
 * \ref io_drv_docs_owner "ownership" checks.
 * \endtrace
 *

 * The application software must ensure that enough slots are available to register all safe, periodic user tasks
 * subject to supervision by the I/O WDT. At most #IO_WDT_TASKS_PER_CORE_MAX tasks can be registered for supervision on
 * each lockstep core.
 *
 * Thus, this requirement is implicitly fulfilled if at most #IO_WDT_TASKS_PER_CORE_MAX tasks are running on each
 * lockstep core, since in such a case a call to #IoWdtRegister cannot fail.
 *
 * It is highly unlikely that more than #IO_WDT_TASKS_PER_CORE_MAX are used on a single core since this would have a
 * significant performance impact. In such a case, the application must ensure that all safe, periodic user tasks call
 * #IoWdtRegister before any unsafe task is executed.
 *
 * \note In case the access right \e PXACCESS_TASK_CREATE is granted to unsafe user tasks, the number of tasks cannot
 *       be known a priori by the application software and therefore all unsafe user tasks must only be executed after
 *       all safe user tasks requiring supervision called #IoWdtRegister.
 *
 *
 * \trace{10778170, Specification} \process
 * \e IoWdt is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_WDT_H_FILE
#define IO_WDT_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtStatus.h"
#include "UcmFifoTypes.h"

#include "pxdef.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10655373, Comment}
 * \brief Buffer size of the UCM FIFO used for WDT servicing.
 *
 * The WDT is serviced using a UCM FIFO; this FIFO is read out by the I/O Driver tasks of the corresponding core.
 * Two bytes are used to support a window watchdog implementation, i.e., supervision of the lower execution time limit.
 *
 * \note The size is two bytes for the FIFO and one byte for internal processing.
 */
#define IO_WDT_PRODUCER_BUFFER_SIZE (2U + 1U)

/**
 * \tracehead{10655375, Comment}
 * \brief Number of tasks that can register for supervision on each core.
 */
#define IO_WDT_TASKS_PER_CORE_MAX (((IO_DRV_APP_TASKS_PRIO_MAX) - (IO_DRV_APP_TASKS_PRIO_MIN)) + 1U)

/**
 * \tracehead{10655377, Comment}
 * \brief WDT UCM producer type.
 *
 * Each task that is subject to supervision has an assigned UCM producer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user.
 *
 * \note UCM data objects replace OS mechanisms for better performance. It must be located in the protected context of
 *       the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    UcmFifoProducerType producer;              /**< UCM producer instance. */
    uint8 buffer[IO_WDT_PRODUCER_BUFFER_SIZE]; /**< UCM FIFO buffer for WDT servicing. */
} IoWdtUcmType;

/**
 * \tracehead{10655379, Comment}
 * \brief I/O Driver error behavior.
 *
 * This type is used to configure the behavior of the I/O Driver in case of a violation of any of the supervision
 * parameters of a registered task. The following options are available:
 *
 * - #E_IO_WDT_ON_ERROR_RESET_ECU:
 *      Executes an ECU reset.
 * - #E_IO_WDT_ON_ERROR_ENTER_SAFE_STATE:
 *      Stops monitoring the task and enters the safe state using the diagnostic device #TT_ECU_DEV_DRV.
 * - #E_IO_WDT_ON_ERROR_STOP_SUPERVISION:
 *      Stops monitoring the task. No additional actions are executed by the I/O Driver. To detect runtime violations,
 *      another task must monitor the supervised task using any of the \e StatusGet functions.
 */
typedef enum
{
    E_IO_WDT_ON_ERROR_RESET_ECU,        /**< Executes an ECU reset. */
    E_IO_WDT_ON_ERROR_ENTER_SAFE_STATE, /**< Enters the safe state using the diagnostic device #TT_ECU_DEV_DRV. */
    E_IO_WDT_ON_ERROR_STOP_SUPERVISION, /**< Stops monitoring the user task on errors. */
} IoWdtOnErrorType;

/**
 * \tracehead{10655381, Comment}
 * \brief WDT configuration.
 */
typedef struct
{
    /**
     * \brief Upper and lower limits of the supervision window and initialization time.
     *
     * The parameter \e max specifies the time in milliseconds for the upper limit of the supervision window: The task
     * is required to call #IoWdtService at \b least once every \e max ms.
     *
     * Any value for the parameter \e min that is not _0_ specifies that the I/O Driver should also supervise the lower
     * limit: This value specifies the minimum time in milliseconds between calls to #IoWdtService, i.e., the user task
     * is allowed to call #IoWdtService at \b most once every \e min ms.
     *
     * \note A value of _0_ for \e min disables the lower limit supervision.
     *
     * The parameter \e initMax specifies the Initialization timeout. A value of _0_ disables the initialization
     * timeout, the task supervision starts with the first call to #IoWdtService. Any other value specifies the time in
     * milliseconds between the initialization of the task, i.e., the first call to #IoWdtRegister, and the first call
     * to the servicing routine #IoWdtService.
     */
    struct
    {
        uint16 max;     /**< Time in milliseconds for the \b upper limit of the supervision window. */
        uint16 min;     /**< Optional time in milliseconds for the \b lower limit of the supervision window. */
        uint16 initMax; /**< Optional time in milliseconds for the initialization timeout. */
    } limits;

    /** Error behavior executed by the I/O Driver upon a violation of the supervision parameters \e limits. */
    IoWdtOnErrorType onError;
} IoWdtCfgType;

/**
 * \tracehead{10655383, Comment}
 * \brief WDT status list element.
 *
 * This type is used as element type for the list provided by #IoWdtStatusListGet.
 */
typedef struct
{
    PxTask_t taskId;     /**< Supervised task. */
    TtStatusType status; /**< Supervision status of the task with ID \e taskId, see #IoWdtStatusGet. */
} IoWdtTaskStatusType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{10655385, Specification} \sis
 * \brief Registers the calling task for supervision.
 *
 * The periodic supervision starts after the first call to #IoWdtService; the initialization timeout starts immediately
 * after calling this function.
 *
 * \par OS mechanism
 *      Sends a synchronous PXROS message to register the calling task and establishes the communication channel
 *      between the \e IoWdt and the \e IoDrv subsystems.
 *
 * \param [in]  cfg  Supervision configuration, see #IoWdtCfgType.
 * \param [out] ucm  Com-channel for communication with the I/O Driver task, see #IoWdtUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED      The function #IoDrvTasksInit has not been called on this core.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called by the calling task.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NOT_SUPPORTED        The function has been called from a non-lockstep core.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class or
 *                                    supervision limit has been reached.
 *
 * The return value #TT_E_RESOURCE_LIMIT is used if more than #IO_WDT_TASKS_PER_CORE_MAX tasks try to call this
 * function. Since the number of tasks is limited by the available task priorities, this can only occur if at least two
 * periodic user tasks share a priority, which is not supported by this driver.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Please notice that the supervision starts with a delay of at most 1 ms since the I/O Driver task performing the
 *       supervision runs with a cycle time of 1 ms and can therefore only start with the supervision in its next cycle.
 */
TtErrorType IoWdtRegister(IoWdtCfgType const *const cfg, IoWdtUcmType *const ucm);

/**
 * \tracehead{10655387, Specification} \sis
 * \brief Services the WDT subsystem.
 *
 * \par OS mechanism
 *      For better performance this function sends the service request via a UCM data object to the I/O Driver task.
 *
 * \param [in] ucm  Com-channel set up in the call to #IoWdtRegister.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  The function #IoWdtRegister has not been called for this task.
 * \retval #TT_E_SEQUENCE_ERROR   The function has been called too often. The WDT can be serviced at most twice per ms.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The error code #TT_E_SEQUENCE_ERROR does not necessarily report a violation of the \e limits.min parameter in
 *       the WDT configuration #IoWdtCfgType, but simply indicates that no new values could be passed to the driver
 *       since the \e ucm channel is full and therefore this function has been called to often.
 */
TtErrorType IoWdtService(IoWdtUcmType *const ucm);

/**
 * \tracehead{10655389, Specification} \sis
 * \brief Reports the supervision status of the specified task.
 *
 * Once a task has triggered a violation, the supervision for the corresponding task is suspended, i.e., subsequent
 * triggers are consumed to avoid a #TT_E_SEQUENCE_ERROR on the #IoWdtService call, but ignored.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_WDT_MISSED_LO:
 *        #TT_S_WDT_FATAL_MISSED_LO:
 *            A lower bound \e limits.min has been specified and the task called #IoWdtService too often.
 *      - #TT_S_WDT_MISSED_HI:
 *      - #TT_S_WDT_FATAL_MISSED_HI:
 *            The function #IoWdtService was not called within the specified upper bound \e limits.max.
 *      - #TT_S_WDT_MISSED_START:
 *        #TT_S_WDT_FATAL_MISSED_START:
 *            An initialization timeout \e limits.initMax was specified and the task has not called #IoWdtService
 *            within the specified timeout.
 *
 *      The values \e TT_S_WDT_FATAL_<x> are reported in case #E_IO_WDT_ON_ERROR_ENTER_SAFE_STATE has been chosen when
 *      registering a task for being supervised via function #IoWdtRegister.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  taskId  Task for which to check the status.
 * \param [out] status  Supervision status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    The function #IoWdtRegister has not been called for the task \e taskId.
 * \retval #TT_E_NOT_SUPPORTED      The function has been called from a non-lockstep core.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoWdtStatusGet(PxTask_t taskId, TtStatusType *const status);

/**
 * \tracehead{10655391, Specification} \sis
 * \brief Reports the supervision status of all supervised tasks on the specified core.
 *
 * \par OS mechanism
 *      The status values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  coreIdx     Core index of the supervision, range [0 .. #TT_BSP_NUMBER_OF_LOCKSTEP_CORES - 1].
 * \param [out] statusList  List of current tasks and status values, must at least of size #IO_WDT_TASKS_PER_CORE_MAX.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_SUPPORTED      The function has been called from a non-lockstep core.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to #IoWdtStatusGet for the interpretation of the status values in \e statusList.
 */
TtErrorType IoWdtStatusListGet(uint32 coreIdx, IoWdtTaskStatusType *const statusList);

#ifdef __cplusplus
}
#endif

#endif /* IO_WDT_H_FILE */
