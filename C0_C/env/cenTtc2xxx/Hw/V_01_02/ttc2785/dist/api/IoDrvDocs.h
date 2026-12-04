/**
 * \file IoDrvDocs.h
 *
 * \brief General I/O Driver subsystem, documentation.
 *
 * This header file is used for documentation purposes only. It contains the following pages:
 *
 * - \ref io_drv_docs_os
 * - \ref io_drv_docs_lfs
 * - \ref io_drv_docs_err
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_DOCS_H_FILE
#define IO_DRV_DOCS_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Assumptions of use
 **********************************************************************************************************************/

/**
 * \page io_drv_docs_os Assumptions of use
 * \tableofcontents{HTML:1}
 *
 * The I/O Driver provides all the necessary functions for a safe control of the peripherals of the ECU in an
 * operating system context. It does not, however, implement any mechanisms that restrict:
 *
 * - The system configuration,
 * - the system \b protection configuration,
 * - the application task configuration,
 * - the implementation and configuration of the initialization task,
 * - the implementation of \e main function and startup hooks.
 *
 * It is therefore the responsibility of the application developer to ensure the correct configuration and execution
 * of the system. This page serves as a summary of measures defined in \ref doc_ref "[FAM-SM]" relevant for any
 * application using PXROS. Any information in \ref doc_ref "[FAM-SM]" superseeds the content of this page.
 *
 * \attention The system configuration, system protection configuration, application task configurations and the
 *            initialization tasks, including their configurations, that are provided by the I/O Driver release package
 *            are \b reference implementations only. It is the responsibility of the application developer to provide
 *            the implementation and configuration that matches the application's needs. The provided reference
 *            implementation is \b not certified and has \b not been developed to meet any safety goals.
 *
 *
 * General assumptions
 * ===================
 *
 * PXROS version and TriCore hardware platform
 * -------------------------------------------
 * \anchor io_drv_docs_os_version
 *
 * \frame
 * The operating system is \b not part of the deliverables included in the I/O Driver release. The correct PXROS version
 * must be linked by the application software. Only the PXROS version specified by #IO_DRV_PXROS_REQUIRED_VERSION must
 * be used by the system integrator. This requirement fulfills _GNR-HW-SUP_ in \ref doc_ref "[PXROS-SM]".
 *
 * \note The I/O Driver initialization function #IoDrvTasksInit fails in case an invalid PXROS _version_ is used. The
 *       version string #IO_DRV_PXROS_REQUIRED_VERSION also specifies the processor hardware platform core that must
 *       be used with the I/O Driver.
 * \endframe
 *
 *
 * PXROS libraries
 * ---------------------------
 * \anchor io_drv_docs_os_libs
 *
 * \frame
 * The system integrator must ensure that the following prelinked PXROS kernel images are \b not used in the linking
 * step of the application software:
 *
 * - _libpxros-oasc.a_
 * - _libpxros.a_
 *
 * \note The I/O Driver replaces functions implemented in the prelinked PXROS libraries and therefore any attempt to
 *       link both, the I/O Driver library and the prelinked PXROS libraries, fails. The prelinked libraries attempt to
 *       place PXROS in a single, continuous memory region, which is not recommended.
 * \endframe
 *

 * \frame
 * The system integrator must carefully read the section "Product Identification and Certification Scope" in
 * \ref doc_ref "[PXROS-SM]" and ensure that only certified files of the PXROS installation are being used.
 *
 * \note This requirement exists to specifically emphasize that the utilities additionally provided with PXROS
 *       are \b not a part of the kernel and do not belong to the certification scope. The application is therefore only
 *       allowed to use these utilities in unsafe application tasks or must treat the utilities as part of the
 *       certification scope of the application.
 * \endframe
 *
 *
 * Compiler use
 * ----------------------------
 * \anchor io_drv_docs_compiler
 *
 * \frame
 * For generating object files, libraries and executables of the application software, the _HighTec TriCore Development
 * Platform v4.9.4.1_ or higher must be used. This requirement fulfills _GNR-SW-CMPL_ in \ref doc_ref "[PXROS-SM]".
 *
 * \endframe
 *
 *
 * Use of safety-related PXROS functions
 * -------------------------------------
 * \anchor io_drv_docs_px_fun
 *
 * This subsection contains general requirements for the application software related to the
 * "Requirements for the Use of Safety-Related Functions of the SEooC" in \ref doc_ref "[PXROS-SM]".
 *
 * \frame
 * According to _API-CALL-TEST_ in \ref doc_ref "[PXROS-SM]", for \b all calls to PXROS API functions the developer must
 * consult \ref doc_ref "[PXROS-COP]" to determine the test methods that must be applied for the corresponding
 * function call.
 *
 * The test methods specified in \ref doc_ref "[PXROS-COP]" include:
 *
 * - _V:_ The function call must be validated by a visual check during the code review.
 * - _C:_ The return value must be compared against the expected value by the calling function.
 * - _F:_ Additional test functions must be called during runtime by the calling function.
 * \endframe
 *
 *
 * \frame
 * Since the application cannot implement any handlers, according to _API-CALL-TEST_ in \ref doc_ref "[PXROS-SM] the
 * application must only call PXROS API functions which do \b not have the \e _Hnd suffix.
 *
 * \note The PXROS API functions \e with the \e _Hnd suffix are only used by handlers. Calling such a function will
 *       lead to the return code \e PXERR_HND_ILLCALL.
 * \endframe
 *
 *
 * Safe state and safety mechanisms
 * --------------------------------
 * \anchor io_drv_docs_safety
 *
 * \frame
 * The I/O Driver implements the required safety mechanism of the AURIX TriCore and controls the safety measures
 * implemented for the ECU. The system integrator must evaluate whether the ECU's safety functions and safety measures
 * are suitable for the application. This requirement fulfills _GNR-HW-TST_ and _GNR-SW-SS_ in
 * \ref doc_ref "[PXROS-SM]".
 *
 * \endframe
 *
 *
 * Additional requirements for PXROS
 * ---------------------------------
 * \anchor io_drv_docs_pxros_add
 *
 * \frame
 * The following requirements in \ref doc_ref "[PXROS-SM]" are not fulfilled or repeated in \ref doc_ref "[FAM-SM]".
 * The system integrator must fulfill the requirements as specified in \ref doc_ref "[PXROS-SM]".
 *
 * - Task time slices _API-TIME-SLS_
 * - Message sending between processor cores _API-MSG-TM_
 * \endframe
 *

 * PXROS services
 * -----------------------------
 * \anchor io_drv_docs_pxros_srv
 *
 * **Abort mechanism**
 *
 * \frame
 * According to according to _API-ABT-REL_ in \ref doc_ref "[PXROS-SM]" the abort mechanism implemented by PXROS
 * requires to modify the mode bits to avoid resource shortage. To modify the mode bits, however, an application task
 * requires the \ref io_drv_docs_access_none "forbidden access right" \e PXACCESS_MODEBITS.
 *
 * Therefore, the application software must \b not use the PXROS abort mechanism.
 *
 * \note Since the abort mechanism is not allowed, the requirements _API-ABT-EV_, _API-ABT-REL_ and _API-ABT-MSG_ in
 *       \ref doc_ref "[PXROS-SM]  are implicitly fulfilled.
 * \endframe
 *
 * **Delay jobs**
 *
 * \frame
 * The I/O Driver function #IoDrvOsTimebaseInit, called by the application's initialization task, sets up the PXROS time
 * base and thereby fulfills _API-TIME-OBJ_ in \ref doc_ref "[PXROS-SM]". This would enable the use of delay jobs.
 * To use delay jobs, however, an application task requires the \ref io_drv_docs_access_none "forbidden access right"
 * \e PXACCESS_INSTALL_HANDLERS.
 *
 * Therefore, the application software must \b not use the PXROS delay jobs.
 * \endframe
 *
 *
 * Application tasks
 * =================
 *
 * Application task privilege level
 * --------------------------------
 *
 * \frame
 * Except for the initialization task, all application tasks must use the **privilege level** _Usermode0_.
 * The privilege level _Usermode1_ is only used by the initialization tasks (see
 * \ref io_drv_docs_inittask "Initialization task context") and the I/O Driver tasks. The _Systemmode_ must not be used
 * by any task and is reserved for the operating system.
 *
 * \note Requiring _Usermode0_ also has the effect that application tasks cannot disable interrupts. This is not allowed
 *       since interrupts can influence the I/O Driver and could thus affect the safety mechanisms of the ECU.
 * \endframe
 *
 *
 * Application task access rights
 * ------------------------------
 *
 * ### Forbidden access rights for application tasks ###
 * \anchor io_drv_docs_access_none
 *
 * \frame
 * Application tasks must \b not be granted any of the following **access rights**:
 *
 * - \e PXACCESS_HANDLERS
 *   The right to execute _PxHndcall_s and install interrupt handlers with \b system privileges.
 * - \e PXACCESS_INSTALL_HANDLERS
 *   The right to install interrupt handlers which are executed as PXROS handlers, like delay jobs and normal
 *   interrupts, but within the rights of the task.
 * - \e PXACCESS_INSTALL_SERVICES
 *   The right to install PXROS services as handlers.
 * - \e PXACCESS_REGISTERS
 *   The right to execute system functions with access to special function registers.
 * - \e PXACCESS_RESOURCES
 *   The right to access resources which are \b not owned by the task itself, i.e.,
 *   not _Taskdefault_ and not created by the task.
 * - \e PXACCESS_SYSTEM_CONTROL
 *   The right to execute special system functions which can influence the system behaviour, e.g., _PxTaskSuspend_.
 * - \e PXACCESS_MODEBITS
 *   The right for a task to set its modebits.
 *
 * The above restrictions ensure the following:
 *
 * - No application task is allowed to install **handlers**, not even with the rights of the application task.
 *   Handlers can interfere with the I/O Driver and are therefore not allowed (ensured by \e PXACCESS_HANDLERS).
 * - Application tasks cannot use delay jobs (ensured by \e PXACCESS_INSTALL_HANDLERS).
 * - Application tasks are not allowed to modify special processor registers (ensured by \e PXACCESS_REGISTERS).
 * - Application tasks cannot claim resources from other tasks (ensured by \e PXACCESS_RESOURCES).
 * - Application tasks cannot influence the system behaviour and cannot suspend I/O Driver tasks (ensured by
 *   \e PXACCESS_SYSTEM_CONTROL, \e PXACCESS_HANDLERS and \e PXACCESS_MODEBITS).
 * - Application tasks cannot disable task switching (ensured by \e PXACCESS_MODEBITS).
 * \endframe
 *
 * ### Required access rights for application tasks ###
 *
 * \frame
 * Application tasks calling functions from the I/O Driver \b must be granted the following **access rights**:
 *
 * - \e PXACCESS_SYSTEMDEFAULT
 *   The right to allocate from the system default resources _PXMcSystemdefault_ and _PXOpoolSystemdefault_.
 * - \e PXACCESS_GLOBAL_OBJECTS
 *   The right to allocate objects from the system default resource _PXOpoolGlobalSystemdefault_, e.g., required  for
 *   the communication between tasks on different cores.
 *
 * These access rights are needed since the I/O Driver uses the system memory class and system object pool for the
 * communication between the application task and the I/O Driver task when using PXROS messages; the I/O Driver task
 * might also be executed on a different core.
 * \endframe
 *
 * ### Permissible access rights for safe application tasks ###
 *
 * \frame
 * Only \b safe application tasks may use the following access rights:
 *
 * - \e PXACCESS_TASK_CREATE_HIGHER_PRIO
 *   The right to create a task with a higher priority.
 * - \e PXACCESS_TASK_SET_HIGHER_PRIO
 *   The right for a task to set its priority to a higher priority than the one it has been created with.
 * - \e PXACCESS_TASK_CREATE_HIGHER_ACCESS
 *   The right for a task to create a task which has access to memory areas outside of the creator's memory areas.
 *
 * The application software must ensure that the priorities are always outside of the range that is reserved for
 * the I/O Driver, i.e., the priority of any application task must always be within the following range
 * [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX], see also, #IoDrvTaskPrioType.
 *
 * \attention The access right \e PXACCESS_TASK_CREATE_HIGHER_ACCESS must be used with care and should only be granted
 *            if needed since it could be potentially be used by a task to circumvent the memory protection unit (MPU).
 *            E.g., assume that task _A_ does not have access to the region _X_. With this permission, task _A_ can
 *            create a task _B_ that has access to _X_, and thus task _A_ can implement access to _X_ by delegating all
 *            required modifications to task _B_.
 *
 * The above access rights must \b not be used for unsafe tasks.
 * \endframe
 *
 * ### Permissible access rights for safe and unsafe application tasks ###
 *
 * The following access rights can be used by safe and unsafe applications:
 *
 * - \e PXACCESS_NEW_RESOURCES
 *   The right to create new resources, i.e., new object pools and memory classes.
 * - \e PXACCESS_OVERRIDE_ABORT_EVENTS
 *   The right to override the aborting events from _PxExpectAbort_; a task can use aborting events itself inside a
 *   supervised function.
 * - \e PXACCESS_TASK_CREATE
 *   The right to create a task.
 * - \e PXACCESS_CHANGE_PRIO
 *   The right for a task to change its priority to a \e lower priority than the one it has been created with.
 * - \e PXACCESS_TASK_RESTORE_ACCESS_RIGHTS
 *   The right for a task to set its access rights to those it has been created with.
 * - \e PXACCESS_TRACECTRL
 *   The right for a task to use the function _PxTraceCtrl_ to control and manipulate the trace interface.
 *
 *
 * Application task configuration and initialization
 * -------------------------------------------------
 *
 * ### Task configuration ###
 *
 * \frame
 * The task configuration of \b all, safe and unsafe tasks, is safety-related and must therefore be developed according
 * to the highest safety level in the software system.
 *
 * \note The I/O Driver does not include any mechanisms that restrict the configuration of user tasks. It is therefore
 *       required that the task configuration must be implemented according to the restrictions listed in
 *       \ref doc_ref "[FAM-SM]". Since these restrictions only apply to safe application tasks, all task configurations
 *       are safety-related. Otherwise, an unsafe task might unintentionally gain privileges or access to memory that
 *       it is not allowed to access.
 * \endframe
 *
 * ### Protection ###
 *
 * \frame
 * The task context and advanced protection regions of \b all application tasks must be configured to only unlock access
 * to memory areas that the task is intentionally allowed to access.
 *
 * \endframe
 *
 * ### API calls ###
 *
 * \frame
 * The application software must \b not call internal I/O Driver functions.
 *
 * \note All I/O Driver functions that are intended to be called by any part of the application software, e.g.,
 *       the initialization task, application tasks or callout functions from \e main, are declared in the provided
 *       header files. Since the I/O Driver is provided as library, it cannot be prevented that an internal I/O Driver
 *       function  is called via its symbol, it can only be forbidden.
 * \endframe
 *
 * ### Task stack ###
 *
 * \frame
 * If the application decides not to use the OS stack allocation _PXStackAlloc_ but instead manually specifies the stack
 * area, e.g., using linker scripts and using the stack specification _PXStackFall_, then the application must ensure
 * that the task stack is always on the lowest memory address a task has access to.
 *
 * This means that the task context must be on a lower address than any of the memory regions that are specified for the
 * task via the advanced protection regions.
 *
 * \note The task stack is placed in the task \e context, whereas advanced protection regions are specified separately.
 *       It is necessary to check this for each protection region. Otherwise, a stack overflow can overwrite an
 *       unlocked memory region instead of leading to a trap: The stack grows from its highest address to its lowest
 *       address. If a task would have access to an address that is \e lower than the lowest stack address and if this
 *       area is adjacent to the stack area, then a stack overflow would overwrite this region.
 *
 * \note The demo applications provided by the I/O Driver release package use the stack configuration _PXStackFall_ and
 *       define the stack via the linker scripts, therefore the above check must be implemented in case the
 *       configuration is used as template for application tasks.
 * \endframe
 *
 *
 * System configuration
 * ===========================
 * \anchor io_drv_docs_sys_cfg
 *
 * \frame
 * The system configuration and the system \b protection configuration are both safety-related and must therefore be
 * developed according to the highest safety level in the software system.
 *
 * \endframe
 *
 *
 * Startup and the initialization task
 * ===================================
 *
 * Startup code and the initialization task
 * ----------------------------------------
 * \anchor io_drv_docs_startup
 *
 * \frame
 * Certain functions of the operating system and certain I/O Driver functions need to be called in the context of the
 * _main_ function or the initialization task. Since both, the startup code and the initialization task have elevated
 * or even unrestricted privileges its implementation is safety-related and must therefore be developed according
 * to the highest safety level in the software system.
 *
 * \endframe
 *
 *
 * Startup code context
 * --------------------
 *
 * \frame
 * The startup code, i.e, the \e main functions of each executing core, run without any restrictions. Therefore, only
 * the I/O Driver initialization and the PXROS initialization must be executed in the context of the startup code.
 *
 * It is \b not allowed to execute any application specific functions in the context of the startup code since
 * these functions are not subject to any restrictions. The startup code may only be used to initialize the I/O Driver
 * and the operating system.
 * \endframe
 *
 *
 * Initialization task context
 * ----------------------------
 * \anchor io_drv_docs_inittask
 *
 * \frame
 * The initialization task uses the privilege level _Usermode1_ since this level is required for calling certain
 * I/O Driver functions during the initialization, e.g., #IoDrvInit. Therefore, only the I/O Driver initialization
 * and the creation of application tasks must be executed in the context of the initialization task.
 *
 * It is \b not allowed to execute any application specific functions in the context of the initialization task since
 * these functions would be called with elevated privileges. The initialization task may only be used as idle task.
 * \endframe
 *
 *
 * PXROS handlers and routines
 * ===========================
 * \anchor io_drv_docs_pxros
 *
 *
 * Panic routine
 * -------------
 *
 * \frame
 * The \e PxPanic panic routine can be substituted by an application specific implementation. The I/O Driver does \b not
 * call this routine and therefore any calls to \e PxPanic can only originate from the application software. It is,
 * however, highly recommended to use this routine only for situations where a safe execution is no longer possible.
 * If an application specific implementation for \e PxPanic is provided, it is recommended to trigger a trap within
 * this routine, which in turn leads to the activation of the safe state on lockstep cores.
 *
 * \endframe
 *
 *
 * Abort routine
 * -------------------------------
 * \anchor io_drv_docs_pxros_abort
 *
 * \frame
 * The I/O Driver provides an implementation for \e PxAbort which triggers a trap on any call to the function. The
 * application software must \b not attempt to provide its own implementation for \e PxAbort.
 *
 * \note The I/O Driver attempts to prevent overwriting \e PxAbort accordingly, i.e., it should not be possible to
 *       link the I/O Driver with an application that provides its own implementation for \e PxAbort. Nevertheless, it
 *       is forbidden to attempt to circumvent this safeguard.
 * \endframe
 *
 *
 * Message handling routine
 * -----------------------------
 * \anchor io_drv_docs_pxros_err
 *
 * \frame
 * PXROS uses a so called "message handling routine" as error reporting function. If not explicitly overwritten using
 * \e PxSetMessageFun, the default message handling routine \e PxMessageFunDefault is called by PXROS on error events.
 *
 * The \e PxMessageFunDefault is _not_ intended to be overwritten. However, for the PXROS version supported by the
 * I/O Driver the function \e PxMessageFunDefault is implemented in a dedicated object file within the PXROS library and
 * could thus be accidentally overwritten by the application.
 *
 * In order to avoid an invalid implementation of \e PxMessageFunDefault, the I/O Driver overwrites the message handling
 * routine with a call to #IoDrvPxMsgHdl.
 *
 * \attention As documented in the \ref io_drv_docs_os_libs "requirements for the use of PXROS libraries" the PXROS
 *            library \e libpxros.a must \b not be used by an application that is linked with the I/O Driver.
 *            This is enforced by the I/O Driver by providing an implementation for \e PxMessageFunDefault since linking
 *            against \e libpxros.a and the I/O Driver fails due to duplicated symbols.
 *
 * The application software must \b not attempt to provide its own implementation for \e PxMessageFunDefault and is
 * \b not allowed to call \e PxSetMessagefun to install its own default message handling routine. The function
 * #IoDrvPxMsgHdl provided by the I/O Driver must be used.
 *
 * \note Similar to \e PxAbort the I/O Driver prevents overwriting \e PxMessageFunDefault and it should therefore not be
 *       possible to link the I/O Driver with an application that provides its own implementation for
 *       \e PxMessageFunDefault. Nevertheless, it is forbidden to attempt to circumvent this safeguard or to install
 *       an application specific message handler.
 *
 * \note The \ref io_drv_docs_access_none "forbidden access rights for application tasks" include
 *       \e PXACCESS_SYSTEM_CONTROL, which is required to call the PXROS function \e PxSetMessagefun. Therefore, it
 *       would only be possible to call \e PxSetMessagefun in the context of the initialization task.
 *
 * \note This requirement fulfills _API-RT-ERR_ in \ref doc_ref "[PXROS-SM].
 * \endframe
 *
 *
 * Default interrupt handler
 * -----------------------------
 * \anchor io_drv_docs_pxros_int
 *
 * PXROS installs the function \e PxDefaultIntHandler for interrupts that do not have a registered handler. This
 * function is provided by the I/O Driver. Interrupts without handlers may be called in the following scenarios, where
 * the second scenario can be considered theoretical:
 *
 * - A systematic error in the I/O Driver exists where an interrupt is enabled but no handler has been registered.
 * - The MCU triggers a disabled interrupt and thus no handler has been installed.
 *
 * In both scenarios, the \e PxDefaultIntHandler is called and a trap is triggered by the default interrupt handler.
 * On lockstep cores, the trap causes the activation of the safe state and a software reset.
 *
 *
 * Trap handling
 * =============
 * \anchor io_drv_docs_trap
 *
 * I/O Driver trap handler
 * ----------------------------
 * \anchor io_drv_docs_trap_hdl
 *
 * \frame
 * The I/O Driver provides a trap handler routine #IoDrvTrapHandler that must be installed using \e PxTrapInstallHandler
 * in the initialization task of each core and for each available trap class. This routine is invoked by the operating
 * system each time a trap occurs.
 *
 * \endframe
 *
 * Traps triggered by the I/O Driver
 * ---------------------------------
 *
 * In general, the I/O Driver implements a \e defensive error handling strategy, i.e,. no runtime assertions are used
 * within the I/O Driver and whenever possible errors are propagated to the application. Only for the following
 * scenarios the I/O Driver still systematically triggers traps:
 *
 * - For systematic errors in the activation sequence for the safe state, triggering a trap ensures that the safe state
 *   is still unconditionally activated by the trap handler on lockstep cores.
 * - For unexpected events or safety-related errors detected in the basic software (BSW) used by the I/O Driver a trap
 *   is triggered since no recovery is possible.
 * - The implementation of the \ref io_drv_docs_pxros_abort "abort routine" triggers a trap. The \e PxAbort routine is
 *   not called by the I/O Driver, but by the operating system.
 * - The implementation of the \ref io_drv_docs_pxros_int "default interrupt handler" triggers a trap each time an
 *   interrupt occurs which does not have a registered handler.
 * \endframe
 *
 * \frame
 * Due to the safety-related nature of traps, the application software \b must read and evaluate the trap information
 * on each application start. Refer to the \ref io_drv_trap_eval "documentation on trap handling" for more information.
 *
 * \note Trap handling is also required to fulfill _GNR-SW-HNDL_ in \ref doc_ref "[PXROS-SM]".
 * \endframe
 *
 * Traps triggered by the Floating Point Unit (FPU)
 * ------------------------------------------------
 *
 * As described in the \ref io_drv_trap_fpu "documentation on traps triggered by the FPU", the application software can
 * configure the trap generation for exceptions triggered by the FPU. As documented in #BspCpuFpuTrapCfgSet, by default
 * the I/O Driver only enables the trap generation for the FPU exceptions \b FI (Invalid operation) and \b FZ
 * (Division by zero).
 *
 * \frame
 * Since both, operating systems and the I/O Driver use floating point operations, the application software must ensure
 * that the FPU trap generation is enabled for at least the following FPU exceptions:
 * - \b FI .. Invalid operation.
 * - \b FZ .. Division by zero.
 *
 * The application must \b not attempt to enable the FPU trap generation for the FPU exception \b FX (Inexact) since it
 * is triggered by internal calculations of the I/O Driver.
 *
 * \note The I/O Driver function #BspCpuFpuTrapCfgSet intentionally ignores the setting for the FPU exception \e FX. It
 *       is therefore not possible to enable the trap generation for this exception using the I/O Driver.
 *
 * The application software \e should consider activating the trap generation for the following FPU exceptions on
 * all cores (#BspCpuFpuTrapCfgSet must be called for each core individually).
 * - \b FV .. Overflow.
 * - \b FU .. Underflow.
 * \endframe
 *
 *
 * Blocking API function calls
 * =============================
 * \anchor io_drv_docs_api_block
 *
 * As mentioned in \ref io_drv_docs_err "the documentation on the I/O Driver error handling", the \e Io layer of the
 * I/O Driver is an abstraction layer on the operating system level: The application software calls \e Io layer
 * functions, which are thus partially executed in the context of the application. This abstraction layer implements
 * certain messaging or event sequences to and from the I/O Driver tasks.
 *
 * The method implemented by the I/O Driver is documented in the corresponding function, e.g., #IoPwmInit implements a
 * message exchange with the I/O Driver and would thus potentially block the calling task indefinitely in case the
 * I/O Driver does not release the message correctly.
 *
 * \ref doc_ref "[PXROS-SM]" addresses this potential problem with the requirement _API-BLK-CALL_ by identifying any
 * potentially blocking calls to the PXROS API. Since these functions are also called by the I/O Driver internally, this
 * requirement, including features in the I/O Driver for implementing the requirement, are further explained in this
 * section.
 * \endframe
 *
 * \frame
 * The requirement _API-BLK-CALL_ in \ref doc_ref "[PXROS-SM]" explains that the communication between tasks - and
 * therefore also calls to I/O Driver functions - can potentially and indefinitely \b block a task that is controlling
 * safety-related parts of the system. This is especially critical since tasks run concurrently on the \e same core and
 * even in parallel when running on \e different cores.
 *
 * \attention Traditional methods such as watchdog timers can only ensure the timely occurrence of a single event, e.g.,
 *            the execution of a service function. It is therefore always necessary to implement additional measures in
 *            the application software when using multiple tasks.
 *
 * At all times, the application must ensure the \e timely and \e correct execution sequence of any task controlling
 * safety-related parts of the system. A task is \e timely if its execution does not violate any timing assumption, and
 * \e correct if its execution \e sequence performs all required operations.
 *
 * \note A task that is not correct might still meet all of its deadlines. E.g., a supervised user task may still call
 *       #IoWdtService or a similar function to satisfy its supervision while not performing the required actions due to
 *       a systematic software error.
 *
 * \note It does not matter whether or not a task fails to execute its safety-related functions because it is polling
 *       certain information, or waiting for resources, messages, events or to be scheduled. It is only important that
 *       the execution of the safety-related function of a task is not blocked at any time \b or can be detected and
 *       thus handled by a supervising task.
 * \endframe
 *
 *
 * Direct calls to blocking PXROS functions
 * ----------------------------------------
 *
 * \frame
 * For any call to the PXROS functions listed below, by a task controlling safety-related parts of the system, the
 * application software must implement measures to prevent it from blocking. The following measures may be used:
 *
 * - For function calls that can block by waiting for a resource to be available, e.g., message object, the application
 *   can check that all required resources are indeed available \e before calling the blocking function.
 * - The application can reserve resources for exclusive use by the corresponding task to prevent resource shortage.
 * - If available and applicable, instead of using the blocking function variant, the may choose to use use the
 *   non-blocking function variant, identified by the  \e _NoWait suffix.
 * - In case of periodic user tasks, the application can supervise the execution of the task by using the \e IoWdt
 *   subsystem provided by the I/O Driver.
 * - For application tasks that are not executed periodically, the application must implement an appropriate timeout
 *   mechanism.
 *
 * \note Checking whether or not enough resources are available during runtime is subject to race conditions in case the
 *       resources are not owned exclusively by a task, e.g., if the default object pool is being used. This measure
 *       therefore only prevent blockings for certain scenarios. Therefore, additional measures, e.g., timeouts, may
 *       still be necessary.
 *
 * The following functions - and their versions with \e _EvWait suffix - can block the execution of a task:
 *
 * - \e PxMsgRequest
 * - \e PxMbxRequest
 * - \e PxMsgEnvelop
 * - \e PxMsgAwaitRel
 * - \e PxMsgReceive
 * - \e PxOpoolRequest
 * - \e PxMcRequest
 * - \e PxPeRequest
 * - \e PxDelayRequest
 * - \e PxToRequest
 * - \e PxInterruptRequest
 * - \e PxTaskCreate
 *
 * Since additional information is available in _API-BLK-CALL_ in \ref doc_ref "[PXROS-SM]", the system integrator is
 * required to read and follow the given instructions.
 * \endframe
 *
 *
 * Potentially blocking I/O Driver function calls
 * ----------------------------------------------
 *
 * \frame
 * Functions from the \e Io layer of the I/O Driver use PXROS functions that can block the execution of a task
 * indefinitely. Therefore, for any call of a function from the \e Io layer that is \b synchronous, by a task that is
 * controlling a safety-related part of the system, the application must implement measures to prevent the task from
 * blocking.
 *
 * - In case of periodic user tasks, the application can supervise the execution of the task by using the \e IoWdt
 *   subsystem provided by the I/O Driver.
 * - For application tasks that are not executed periodically, the application must implement an appropriate timeout
 *   mechanism.
 *
 * \note Whether or not an \e Io layer function is \b synchronous is documented by the "OS mechanism" for each
 *       function individually. Functions without a documented "OS mechanism" cannot be called during runtime, e.g.,
 *       task initialization functions.
 *
 * The parts of the I/O Driver functions that are executed in the context of the calling user task, as documented, use
 * the \b default object pool and memory class when requesting resources from PXROS. As indicated by the return value
 * #TT_E_RESOURCE_LIMIT, the I/O Driver acquires resources from PXROS using non-blocking function calls and thus
 * indirectly checks whether or not enough resources are available.
 *
 * \attention This may \b not apply for additional libraries provided with the I/O Driver, e.g., LFS or the ethernet
 *            integration. Refer to the corresponding documentation for details.
 *
 * Synchronous function calls, however, may still block the user task since the I/O Driver calls \e PxMsgAwaitRel to
 * wait for the completion of the requested action. This call could therefore theoretically indefinitely block the user
 * task executing the \e Io driver function.
 *
 * \note All I/O Driver functions are subject to extensive testing. However, absence of bugs cannot be proven and
 *       therefore the application software must also implement measures to prevent possible blocking of user tasks.
 *       The application software should therefore treat all synchronous I/O Driver function calls in the same way
 *       as direct calls to blocking PXROS API functions.
 * \endframe
 *
 *
 * I/O Driver functions with "Wait" suffix
 * ---------------------------------------
 *
 * \frame
 * For certain subsystems, e.g., \e IoFee, the I/O Driver implements both, synchronous and asynchronous functions.
 * The synchronous functions of such subsystems use the \b Wait suffix. This indicates that the function call is not
 * only synchronous, but potentially blocks the executing task for a considerable amount of time.
 *
 * E.g., erasing large blocks using the \e IoFee or erasing large areas of external memories using the \e IoSam
 * subsystems (if available) can take a significant time due to the nature of the operation performed by the peripheral.
 *
 * Therefore, for any call of a function from the \e Io layer with the \b Wait suffix, by a task that is controlling a
 * safety-related part of the system, the application must implement an appropriate timeout mechanism.
 *
 * \note The \e IoWdt subsystem can typically not be used for such operations since the execution time is usually
 *       significantly higher than the failure reaction time of the system. The system integrator must therefore always
 *       ensure that the implemented timeout mechanism is appropriate.
 * \endframe

 *
 *
 * Task supervision with the IoWdt subsystem
 * =========================================
 *
 * As documented in the previous section on \ref io_drv_docs_api_block "blocking API calls", the execution of \b all
 * safety-related user tasks must be supervised.
 *
 * The I/O Driver provides the \e IoWdt subsystem which can be used to monitor \b periodic user tasks, i.e., cyclic
 * user tasks with a fixed cyclce time. The supervision concept implemented by the \e IoWdt system is described in
 * detail in the \ref io_wdt_concept "subsystem's documentation". This section outlines the safety-related
 * considerations.
 *
 * \frame
 * The application software must either include at least one \b periodic user task and register this task for
 * supervision with the \e IoWdt subsystem, or implement its own task monitoring solution.
 *
 * All other safety-related user tasks must either also be supervised by the chosen monitoring solution, or can be
 * supervised by the periodic user task that is registered with the chosen implementation.
 *
 * \note The application does not have direct access to the watchdog timers of the ECU. Therefore, the \e IoWdt is the
 *       only subsystem provided by the I/O Driver that can be used to monitor user tasks.
 * \endframe

 *
 * The goal of the task supervision is to avoid that any tasks controlling safety-related system parts block unnoticed
 * during runtime. The application software has the freedom to choose between using its own implementation or using
 * the \e IoWdt subsystem to supervise safety-related application tasks, \b but either one of the solutions must be
 * applied, i.e., supervision of safety-related tasks is never optional.
 *
 * Typically, the application registers all periodic, safety-related user tasks with the \e IoWdt subsystem such that
 * only the remaining safety-related user tasks must be monitored by a custom solution, if applicable.
 *
 * __Use case__
 *
 * The following use case outlines why it is important to monitor \e all task types and not just periodic user tasks:
 * The application may decide to implement a "synchronous" user task: This task controls all safety-related outputs
 * used by the application; all other user tasks simply provide the required levels and configuration, e.g., a PWM
 * configuration and duty cycle, to this synchronous user task. If no message is received from any other task, this
 * synchronous user task is idle, i.e., it has no periodic execution function.
 *
 * Assume that the system is operational and that safety-related outputs are active. This synchronous user task may now
 * be instructed (via a message) to initialize a chosen pin as PWM output, leading to a call to #IoPwmInit. Without any
 * additional measures, this function call could indefinitely block the synchronous user task and prevent it from
 * receiving a message requiring to turn off a safety-related output.
 *
 * While this scenario may seem rather theoretical, complex application designs can easily lead to deadlocks or blocked
 * application task. It is therefore crucial to always monitor the execution of all safety-related user tasks.
 *
 *
 * Safe inter-core communication with PXROS
 * ========================================
 * \anchor io_drv_cos_intercore
 *
 * In a multi-core configuration where there is communication between tasks on different cores, PXROS implements the
 * communication via the internal memory of the corresponding core. Therefore, whenever communicating between different
 * cores, the corresponding \e cores must write to eachothers internal memory.
 *
 * \note The inter-core communication is not only affected by the write restrictions of the executing \b task, but also
 *       by the executing \b core: The bus MPU of the Aurix configures access restrictions for so called "bus masters".
 *       The bus MPU is OS agnostic and therefore limits access for MCU components, e.g., the executing CPU core. This
 *       feature is used to isolate the inherently unsafe non-lockstep cores, as outlined below.
 *
 * The inter-core communication with PXROS is an implementation detail explained in \ref doc_ref "[PXROS-Safecom]".
 * This section describes the restrictions required for a safe use of PXROS with the I/O Driver. The requirements
 * for inter-core communication fulfill _API-COM-NLSC_ in \ref doc_ref "[PXROS-SM]".
 *
 *
 * \frame
 * The system integrator must read and apply the measures documented in \ref doc_ref "[PXROS-Safecom]" for safe
 * inter-core communication. The I/O Driver only restricts the communication with non-lockstep cores but does \b not
 * add additional measures to protect the inter-core communication between lockstep cores.
 *
 * \note Unsafe user tasks may also be running on lockstep cores. It is the responsibility of the system integrator to
 *       ensure that such tasks do not corrupt any memory areas used by safe user tasks, e.g., the global object pool.
 *       See also, \ref doc_ref "[PXROS-Safecom]".
 * \endframe
 *
 *
 * Inter-core communication within I/O Driver function calls
 * ---------------------------------------------------------
 *
 * The \e Io layer of the I/O Driver is an abstraction layer on the operating system level. The application software
 * calls \e Io layer functions which are thus partially executed in the context of the application. This abstraction
 * layer implements messaging and event sequences to and from the I/O Driver tasks. Calls to such functions can
 * therefore lead to communication sequences with I/O Driver tasks running on a different core.
 *
 * When requesting PXROS resources, I/O Driver functions use the \e PXOpoolTaskdefault and \e PXMcTaskdefault
 * definitions provided by PXROS. This has the following consequence:
 *
 * - Every \b memory request using \e PXMcTaskdefault performed by the I/O Driver will be served from the memory
 *   class specified by \e PxTaskSpec_T.ts_mc of the calling task.
 * - Every \b object request using \e PXOpoolTaskdefault performed by the I/O Driver will be served from the
 *   object pool specified by \e PxTaskSpec_T.ts_opool of the calling task.
 *
 * If the memory class \e PXMcTaskdefault or object pool \e PXOpoolTaskdefault has been specified as default in the
 * corresponding field of in \e PxTaskSpec_T when creating the task, then this task inherits the memory class and object
 * pool from the creator, e.g., the initialization task.
 *
 * \note According to the PXROS documentation the constants \e PXMcTaskdefaultInit and \e PXOpoolTaskdefaultInit should
 *       be used when initializing the \e PxTaskSpec_T structure. Using these definitions has the effect that the
 *       default memory class and object pool still resolve to \e PXMcTaskdefault and \e PXOpoolTaskdefault, leading to
 *       the behavior defined below.
 *
 * In case the default memory class or object pool resolve to \e PXMcTaskdefault or \e PXOpoolTaskdefault respectively,
 * the following memories will be used:
 *
 * - For the default task memory class \e PXMcTaskdefault the \b core-specific task memory section is used, i.e.,
 *   the memory specified for the initialization configuration \e PxInitSpec_T.is_taskmc_blk. The constant
 *   \e PXMcTaskdefault thus becomes alias for \e UserMc.
 * - For the default task object pool \e PXOpoolTaskdefault the \b core-specific default _system_ object pool
 *   \e PXOpoolSystemdefault is used. The constant \e PXOpoolTaskdefault thus becomes alias for \e UserOpool.
 *
 * \frame
 * For safe inter-core communication according to in \ref doc_ref "[PXROS-Safecom]" the _global object pool_ must be
 * used. Therefore, for all user tasks calling I/O Driver functions the definitions \e PXMcTaskdefault and
 * \e PXOpoolTaskdefault must resolve to the global object pool and global memory class.
 * \endframe
 *
 * \note The \ref io_drv_docs_setup "default application setup" provided with the I/O Driver already configures the
 *       initialization task and all user tasks accordingly.
 *
 *
 * Communication with non-lockstep cores
 * -------------------------------------
 *
 * In contrast to lockstep cores, \b non-lockstep cores can corrupt any memory that is accessible by the corresponding
 * core in case no additional no measures are in place to detect such a memory corruption. Therefore, the bus MPU of the
 * Aurix is used to only allow write access from non-lockstep cores to predefined memory ranges on lockstep cores.
 *
 * As documented in \ref doc_ref "[PXROS-Safecom]", inter-core communication with PXROS requires that both, the
 * sending \e and the receiving task, must have access to core internal memory areas:
 *
 * - Both, the sender and the receiver must have write access to the memory of the sending core.
 * - The sending core must have write access to the \e Sysjob list reserved for the sending core on the receiving core.
 * - Optionally, i.e., if used, both cores must have write access to the _global memory class_ of the sending core.
 *
 * \note Inter-core event signaling also requires communication objects, see \ref doc_ref "[PXROS-Safecom]".
 *
 * The bus MPU configuration is part of the I/O Driver and cannot be changed by the application software. The following
 * outlines the restrictions imposed by the bus MPU configuration. Simplified scenarios are used and details are
 * omitted, please refer to \ref doc_ref "[PXROS-Safecom]" for a comprehensive description.
 *
 * ### Solution space ###
 *
 * For inter-core communication the _object pool_ of the core initiating the communication, i.e., the "sender" core _A_,
 * has to be writable by the receiving core _B_. Thus, if core _A_ is a lockstep core sending a message to the
 * non-lockstep core _B_, then the non-lockstep core _B_ needs write access to the object pool of the lockstep
 * core _A_. For inter-core event signaling, this object pool is the \b global object pool.
 *
 * Two possible solutions exist to ensure a safe inter-core communication for safe tasks running on the lockstep cores:
 * 1. Tasks running on the lockstep cores do \b not use the global object pool for safety-related data.
 * 2. Non-lockstep cores do not have access to the global object pool of lockstep cores.
 *
 * The first solution severely restricts safe user tasks and also prevents safe inter-core event signaling since events
 * sent across cores use the global object pool. In case non-lockstep cores have access to the global object pools
 * of lockstep cores, the consistency of the corresponding memory area cannot guaranteed and therefore all global
 * objects must be considered unsafe to use.
 *
 * Therefore, the I/O Driver implements the second solution.
 *
 * ### I/O Driver bus MPU configuration ###
 *
 * Since the I/O Driver uses objects from the global object pool for inter-core event signaling, the I/O Driver
 * \b disables access to the global object pool of lockstep cores for all non-lockstep cores via the bus MPU.
 *
 * Therefore, it is only possible to communicate between lockstep and non-lockstep cores in case the communication is
 * initiated by the non-lockstep core. It is \b not possible to send a message or event from a lockstep core to a
 * non-lockstep core.
 *
 * For a safe inter-core communication the following bus MPU configuration is implemented for the \b non-lockstep
 * cores by the I/O Driver (refer to the note below for information about the \e SysJob list):
 *
 * - Non-lockstep cores do \b not have access to the \e PSPR of lockstep cores.
 * - Except for the \e SysJob list non-lockstep cores do \b not have access to any RAM of lockstep cores.
 * - Non-lockstep cores have access to the \e SysJob list entries of non-lockstep cores on lockstep cores.
 * - All non-lockstep cores have access to the \e PSPR and RAM of all other non-lockstep cores.
 *
 * The bus MPU configuration implemented for \b lockstep cores by the I/O Driver provides access to the \e PSPR and RAM
 * of all other cores, i.e., non-lockstep \e and lockstep cores.
 *
 * \note Even though it is possible to access the \e PSPR of all lockstep cores from any core, i.e., not only the local
 *       \e PSPR of the executing core, this RAM must not be treated as a normal global RAM. Also, future I/O Driver
 *       releases may reserve a portion of the \e PSPR for performance optimizations.
 *
 * \note The \e SysJob list exists on each core and for each core, e.g., CPU0 has a list entry for all other CPUs.
 *       In case another core _n_ communicates with CPU0 it writes the \e SysJob entry _n_ of CPU0, which is then
 *       used by the PXROS kernel to perform the inter-core communication. Therefore, access to the corresponding
 *       element is required.
 *
 * \note Notice that this bus MPU configuration only restricts access on a bus-master, e.g., CPU core basis. User tasks
 *       and driver tasks are still isolated and thus do not have access to the same memory areas as specified by the
 *       bus MPU configuration: The Memory Protection Unit (MPU) - or "CPU-MPU" - is used to control which memory
 *       regions a task is allowed to access, and what access types are permitted.
 *
 *
 * I/O Driver PXROS integration
 * ============================
 *
 * In order to simplify the use of the I/O Driver, the data exchange mechanism between the I/O Driver and the
 * application software is implemented as part of the I/O Driver. For all functions, the corresponding mechanism, e.g.,
 * whether or not a message exchange is used, is documented as part of the function prototype and explained in
 * \ref doc_ref "[FAM-SWM]".
 *
 *
 * I/O Driver tasks
 * ----------------
 *
 * In terms of safety, the I/O Driver uses two different sets of tasks:
 *
 * - \b Safe tasks are I/O Driver tasks that are developed according to the documented safety standards.
 * - \b Unsafe tasks are I/O Driver tasks that are developed according to TTControl \b quality standards but do not
 *   fully satisfy the development process of any safety standard.
 *
 * The behavior of safe tasks is tested and therefore predictable, whereas unsafe tasks can include calls to functions
 * of unsafe, third-party software and are therefore considered unpredictable. The safety mechanisms of the MCU and
 * operating system, e.g., the MPU, are used by the I/O Driver to isolate the execution of unsafe tasks, preventing
 * interference with safe tasks and thus making unsafe tasks safe to use.
 *
 * \note Due to this isolation safe application tasks are allowed to call \b any function of the I/O Driver,
 *       independent of whether the function communicates with unsafe or safe I/O Driver tasks.
 *
 * Typically, an application does not need to know whether a call to an I/O Driver function is executed by a safe or
 * an unsafe task. However, due to the use of message \b envelopes, the handling of input parameters of I/O Driver
 * functions of safe and unsafe tasks is slightly different, as explained in the section below.
 *
 *
 * Message envelopes and buffer boundaries
 * ---------------------------------------
 *
 * Under certain circumstances and due to the underlying MPU and OS, additional assumptions must be made by the I/O
 * Driver when unlocking large output parameters passed by the application to I/O Driver tasks:
 *
 * Large data buffers, e.g., #TtCanMsg8Type or arrays of #uint8, that are passed _from_ the application _to_ the I/O
 * Driver are sent as message \b envelopes: Instead of using a separate message buffer, message envelopes unlock direct
 * write access to the given address for the receiving task - in this case, an I/O Driver task. Please refer to the
 * documentation provided with PXROS for more information about message envelopes.
 *
 * Message envelopes internally use the memory protection unit (MPU) of the microcontroller to unlock write access to
 * the given address _and length_ for the receiving task. This has the following implications:
 *
 * - The _address_ of the given buffer must be aligned with the MPU boundary #TT_MPU_DATA_ALIGN.
 * - The _length_ of the buffer must be a multiple of the MPU boundary #TT_MPU_DATA_ALIGN.
 *
 *
 * Handling of message envelopes by I/O Driver tasks
 * -------------------------------------------------
 * \anchor io_drv_docs_os_env
 *
 * Both, safe and unsafe I/O Driver tasks check the alignment of the given address for \b all functions that use message
 * envelopes. In case the address of the affected output parameter is not aligned with the MPU boundary, any such
 * function returns the error code #TT_E_INVALID_PARAMETER.
 *
 * When it comes to the \e length of the provided buffer, the behavior of the functions is different depending on
 * whether or not the receiving I/O Driver task is safe or unsafe.
 *
 *
 * ### Envelopes for safe I/O Driver tasks ###
 *
 * To avoid unnecessary padding and thus RAM consumption, functions sending envelopes to \b safe I/O Driver tasks do
 * \b not check the length of the provided buffer. Instead, the I/O Driver automatically \b rounds the length to the
 * next MPU boundary.
 *
 * Thus, depending on the buffer size, the I/O Driver possibly also unlocks access to up to #TT_MPU_DATA_ALIGN - 1 bytes
 * \b beyond the provided buffer. The I/O Driver task therefore may also have access to variables that are placed
 * immediately behind the provided buffer in memory.
 *
 * Since the receiving task is a \b safe I/O Driver task, however, this is not problematic since safe I/O Driver tasks
 * do not write to memory areas outside the given envelope length.
 *
 * E.g., the function #IoFeeRead takes a pointer and length to a buffer owned by an application task. The task calling
 * #IoFeeRead only needs to ensure that the address of the buffer is aligned to the MPU boundary, but the buffer length
 * can be any size supported by the corresponding block. Internally, however, the I/O Driver rounds up the buffer length
 * to the next MPU boundary and therefore possibly also unlocks access to up to #TT_MPU_DATA_ALIGN - 1 bytes beyond the
 * provided buffer. The fact that all subsystems involved in the call to #IoFeeRead are either isolated or have a safety
 * process claim ensures that the function does not write beyond the specified length and is safe to use.
 *
 *
 * ### Envelopes for unsafe I/O Driver tasks ###
 *
 * For functions sending envelopes to unsafe I/O Driver tasks it must be ensured that the envelope only provides access
 * to the correct memory areas to the receiving, unsafe task. Therefore, the I/O Driver is not allowed to round up the
 * given length to the next MPU boundary since otherwise, an unsafe function might unintentionally overwrite the content
 * of a safe application variable.
 *
 * Because of this, for each such function, the I/O Driver requires that also the length of the given parameter is
 * aligned to the MPU boundary or the function returns #TT_E_INVALID_PARAMETER.
 *
 * \note This only applies for to buffers that are passed to the I/O Driver function, e.g., #uint8 arrays. The given
 *       length of the buffer must be a multiple of the MPU boundary. For any \e type declared by the I/O Driver, the
 *       necessary padding is provided by the type declaration.
 *
 * E.g., the execution of the function #IoDdiDeviceSerialGet internally involves calls to unsafe subsystems. This
 * function uses an envelope to unlock access to the buffer buffer owned by an application task. Since it cannot be
 * guaranteed that the unsafe subsystems do not write beyond a specified length it is not allowed to round the
 * provided length to the nearest MPU boundary. The calling task must therefore provide a buffer \e and length that is
 * MPU aligned and by doing so ensures that the entire memory area is safe to write.
 *
 *
 * ### Implications for the application software ###
 *
 * The above sections are intended to clarify why some I/O Driver functions can have different behavior than others.
 * The application still only needs to ensure that valid parameters are passed to I/O Driver functions. The difference
 * is, that I/O Driver functions sending envelopes to unsafe I/O Driver tasks also require \b aligned buffer lengths as
 * input parameters. All I/O Driver functions are still always safe to be called from any application context.
 *
 * Whether or not a function call requires an aligned buffer length is documented for each function accordingly.
 * Only functions from the \e IoDdi subsystem are affected.
 *
 * \note The process claim is documented for each subsystem provided by TTControl. Third-party software that is executed
 *       directly in the context of the application software must \b not be called by safe application tasks and it is
 *       the responsibility of the application to isolate such calls, e.g., the
 *       \ref io_drv_docs_lfs "Little File System (LFS)".
 *
 *
 * Userspace Communication Mechanism (UCM)
 * ---------------------------------------
 *
 * UCMs are used by I/O Driver to reduce the OS overhead for functions that are intended to be called periodically, and
 * to ensure that critical functions are always available and cannot be affected by resource shortages, e.g.,
 * #IoPwmDutyCycleSet:
 *
 * A UCM is formed by a \b single producer and a \b single consumer. The producer maintains the write location and a
 * memory area that is used for the data exchange, the consumer maintains the read location. All memory is statically
 * allocated and therefore not subject to resource shortages, e.g., operations using UCMs do not fail in case of an OS
 * message object depletion.
 *
 * UCMs are based on memory operations: Producers update the write location and the memory area on each write, and the
 * consumer updates the read location after reading data from the producer. The communication does not involve any OS
 * calls. Therefore, the execution time of write or read operations is determined only by the required memory access.
 * Refer to \ref doc_ref "[FAM-SM]" for details.
 *
 * \note Accessing RAM areas of a different core than the executing task has a slight performance penalty. Of course,
 *       this also applies to the UCMs, but is negligible compared to the overhead of inter-core OS messaging or events.
 *
 * \frame
 * The application must ensure the \b single producer and a \b single consumer paradigm for UCMs. This can be guaranteed
 * by ensuring exclusive access to any variable of a type that uses either a UCM producer \e UcmFifoProducerType or UCM
 * consumer \e UcmFifoConsumerType.
 *
 * It is highly recommended to ensure exclusive access by restricting the access to UCM variables to single user
 * tasks, and by placing any such variable in the protected context of the \b "owning" task. In such a case, exclusive
 * access is guaranteed by the Memory Protection Unit (MPU).
 *
 * E.g., user tasks set the duty cycle of a PWM output by calling #IoPwmDutyCycleSet and using variables of the type
 * #IoPwmUcmType. This type contains the field \e dutyCycle.producer, which is the UCM producer of type
 * \e UcmFifoProducerType. According to the above requirement, the application must ensure exclusive access to any
 * variable of the type #IoPwmUcmType. It is recommended to place any variable of type #IoPwmUcmType in a memory area
 * that is only accessible by a single user task. In case multiple tasks need to set the duty cycle of the same pin, it
 * is recommended that only a single user task owns #IoPwmUcmType. This task calls #IoPwmDutyCycleSet based on the
 * agreed or shared duty cycle value.
 *
 * \attention The re-entrancy of API functions of the I/O layer using UCM data objects is \b only guaranteed if the user
 *            application ensures that the single producer and single consumer paradigm holds. I.e., for producer
 *            types \e UcmFifoProducerType and \e UcmFifoConsumerType the application must ensure exclusive access for
 *            any I/O Driver calls.
 * \endframe
 *
 * \frame
 * \field{Keywords} SM \endfield
 * Any variable of a type declared by the I/O Driver that uses either an UCM producer \e UcmFifoProducerType or UCM
 * consumer \e UcmFifoConsumerType must \b not be modified directly by the application. Any modification must only
 * happen via I/O Driver functions.
 *
 * E.g., The #IoPwmUcmType. contains the field \e dutyCycle.producer, which is the UCM producer of type
 * \e UcmFifoProducerType. #IoPwmUcmType has additional fields, used by the I/O Driver for consistency checks, and thus
 * the application must not modify any fields directly.
 * \endframe
 *
 * \frame
 * Any variable of a type declared by the I/O Driver that uses either a UCM producer \e UcmFifoProducerType or UCM
 * consumer \e UcmFifoConsumerType must \b not be placed into cached RAM. Any such variable must be placed in
 * uncached memory.
 *
 * \note The I/O Driver does not use cached memory locations and therefore all UCM producers or consumers used by
 *       the I/O Driver are placed correctly in uncached memories.
 * \endframe
 */

/***********************************************************************************************************************
 * PXROS SM compliance
 **********************************************************************************************************************/

/**
 * \page io_drv_docs_px_cm PXROS Safety Manual compliance
 *
 * The following is a short summary of all requirements from \ref doc_ref "[PXROS-SM]". Please notice that this summary
 * only serves as reference and to provide additional explanations during development. For a complete list of all safety
 * requirements always refer to \ref doc_ref "[FAM-SM]".
 *
 * - - -
 *
 * **GNR-HW-SUP - TriCore hardware support.**
 * _No action required._
 *
 * The exact PXROS version including the TriCore derivate is specified in
 * \ref io_drv_docs_os_version "PXROS version and TriCore hardware platform" and checked during initialization by the
 * call to the I/O Driver function #IoDrvTasksInit.
 *
 * - - -
 *
 * **GNR-SW-CMPL - Compiler use.**
 * _Action required._
 *
 * The compiler toolchain and version as specified in \ref io_drv_docs_compiler "Compiler use" must be used for
 * generating all software artifacts of the application software.
 *
 * - - -
 *
 * **GNR-HW-TST, GNR-HW-TST - Aurix safety mechanisms, safe state and graceful degradation.**
 * _Action required._
 *
 * The I/O Driver implements all required safety mechanisms of the TriCore and the ECU. The system integrator must
 * evaluate whether the ECU's safety functions and safety measures are suitable for the application. See
 * \ref io_drv_docs_safety "Safe state and safety mechanisms"
 *
 * - - -
 *
 * **GNR-SW-HNDL - Error, trap, and interrupt handling.**
 * _Action required._
 *
 * This requirement is only partly fulfilled by the I/O Driver:
 * - The I/O Driver implements the required trap handler and the function _PxAbort_ to handle PXROS runtime errors.
 * - Interrupts cannot be used by the application software.
 * - The interrupts implemented by the I/O Driver fulfill the given requirement.
 *
 * To fulfill the requirement the application software must implement the trap handling as specified in
 * \ref io_drv_docs_trap_hdl "I/O Driver trap handler". A demo application *DemoTrap* is available outlining the
 * required function calls to retrieve the trap information.
 *
 * - - -
 *
 * **GNR-LD-CONF - PXROS linker scripts and symbols.**
 * _Action required, template available._
 *
 * Linker scripts, the initialization task, the system configuration and the system protection configuration are part of
 * the application software. The I/O Driver provides reference implementations which fulfill the given requirement, but
 * these files must be adapted to the application's needs and therefore also need to be thoroughly reviewed and tested.
 *
 * All requirements related to the PXROS linker scripts and symbols are documented in \ref io_drv_docs_setup_link
 * "Linking and symbols".
 *
 * - - -
 *
 * **GNR-MPU-CONF - PXROS kernel MPU configuration.**
 * _Action required, template available._
 *
 * Analog to _GNR-LD-CONF_ the system protection configuration and system protection configuration provided with the I/O
 * Driver are reference implementations only and are subject to the requirements of the application's life cycle.
 *
 * The system integrator must ensure that the files implement the required configuration from
 * \ref io_drv_docs_setup_sysprot_mpu "System and kernel MPU configuration".
 *
 * - - -
 *
 * **GNR-KRN-START - Startup sequence.**
 * _Action required, template available._
 *
 * The Board Support Package (BSP) provided with the I/O Driver implements most of the steps required by
 * _GNR-KRN-START_. This BSP calls the main function _MainCore[n]_ that must be implemented by the application software
 * (and is available as reference implementation).
 *
 * The remaining required actions to be performed by the application software are documented in
 * \ref io_drv_docs_setup_main "Core specific main functions and startup".
 *
 * - - -
 *
 * **API-CALL-TEST - PXROS API call test methods.**
 * _Action required._
 *
 * PXROS imposes strict requirements for the use of all of its API functions. Since the application software calls PXROS
 * functions directly, the requirement _API-CALL-TEST_ must be considered by the application software.
 * \ref io_drv_docs_px_fun "Use of safety-related PXROS functions" repeats the principles from
 * \ref doc_ref "[PXROS-SM]".
 *
 * - - -
 *
 * **API-RT-ERR - PXROS runtime error handling.**
 * _Action required, template available._
 *
 * As mentioned for _GNR-SW-HNDL_ the I/O Driver implements the runtime error handling functions for PXROS. The system
 * integrator must ensure that the error handling routine is set up in the initialization task as documented in
 * \ref io_drv_docs_pxros_err "Message handling routine".
 *
 * - - -
 *
 * **API-CALL-TH - System calls in tasks and handlers.**
 * _No action required._
 *
 * This requirement specifies that the correct PXROS functions must be called: Tasks must only call functions without
 * the *_Hnd* suffix whereas handlers must only use PXROS functions with the *_Hnd* suffix.
 *
 * According to \ref doc_ref "[PXROS-SM]" any violation of this calling convention is detected by PXROS and leads to the
 * invocation of the PXROS error function. As documented for _API-RT-ERR_ and in
 * \ref io_drv_docs_pxros_err "Message handling routine", this function is implemented by the I/O Driver and thus any
 * invalid PXROS function call will lead
 * to an error.
 *
 * The application developer should not use functions with the *_Hnd* suffix, but calling such a function is not
 * problematic since the call will lead to the safe state via the error handling implemented by the I/O Driver.
 *
 * - - -
 *
 * **API-ABT-EV, API-ABT-REL, API-ABT-MSG - Abort mechanism.**
 * _Action required._
 *
 * The listed requirements are fulfilled by ensuring that the PXROS abort mechanism is **not** used. See
 * \ref io_drv_docs_pxros_srv "PXROS services".
 *
 * - - -
 *
 * **API-BLK-CALL - Blocking API calls.**
 * _Action required._
 *
 * The requirement _API-BLK-CALL_ provides details about PXROS API function that may block the execution of a task
 * indefinitely. Therefore, additional measures must be implemented by the application software to detect blocked tasks.
 *
 * Since the I/O Driver implements communication sequences between user tasks and the I/O Driver tasks, functions of the
 * I/O Driver library are also affected. \ref io_drv_docs_api_block "Blocking API function calls" provides a detailed
 * description of all required actions that need to be considered by the system integrator.
 *
 * - - -
 *
 * **API-TIME-OBJ - Time objects.**
 * _Action required._
 *
 * The I/O Driver sets up the time base used by PXROS in the call to #IoDrvOsTimebaseInit. The application software must
 * in turn make sure that this initialization function is called by implementing the initialization task as documented
 * in \ref io_drv_docs_setup_inittask "Sequence for initialization tasks".
 *
 * In addition, the application is **not** allowed to delay jobs. See \ref io_drv_docs_pxros_srv "PXROS services".
 *
 * - - -
 *
 * **API-TIME-SLS - Task time slices.**
 * _Action required._
 *
 * This requirement must be fulfilled as specified in \ref doc_ref "[PXROS-SM]". See
 * \ref io_drv_docs_pxros_add "Additional requirements for PXROS".
 *
 * - - -
 *
 * **API-INT-HNDL, API-INT-FAST - Interrupt handling.**
 * _No action required._
 *
 * The application is not allowed to use interrupts and thus both requirements are fulfilled by
 * \ref io_drv_docs_access_none "Forbidden access rights for application tasks".
 *
 * - - -
 *
 * **API-TRAP-HNDL - Trap handling.**
 * _No action required._
 *
 * This requirement is implicitly fulfilled since _PxAbort_ is implemented by the I/O Driver.
 *
 * - - -
 *
 * **API-MSG-TM - Inter-core message exchange.**
 * _Action required._
 *
 * This requirement must be fulfilled as specified in \ref doc_ref "[PXROS-SM]". See
 * \ref io_drv_docs_pxros_add "Additional requirements for PXROS".
 *
 * - - -
 *
 * **API-COM-NLSC - Non-lockstep core communication.**
 * _Action required._
 *
 * To ensure a safe inter-core communication the requirements outlined in
 * \ref io_drv_cos_intercore "Safe inter-core communication with PXROS" must be fulfilled.
 */

/***********************************************************************************************************************
 * Assumptions of use for LFS
 **********************************************************************************************************************/

/**
 * \page io_drv_docs_lfs Assumptions of use for LFS
 * \tableofcontents{HTML:1}
 *
 * This page serves as a summary of measures defined in \ref doc_ref "[FAM-SM]" relevant for the LFS integration.
 * Any information in \ref doc_ref "[FAM-SM]" superseeds the content of this page.
 *
 * \frame
 * Several ECU variants support the LFS file system. The following must be considered when using the LFS integration
 * and when calling file system functions:
 *
 * - The LFS integration provided by TTControl must be considered \b unsafe since it is only developed according to
 *   TTControl \b quality standards but does not fully satisfy the development process of any safety standard.
 * - The LFS file system implementation must also be considered \b unsafe since it does not satisfy the development
 *   process of any safety standard.
 *
 * Therefore, any application task calling LFS functions or functions from the provided LFS integration must be
 * considered \b unsafe and must be run in isolation from any safety-related parts of the application, i.e., the task
 * cannot be used to execute any safety-related functionality and is not allowed to have write access to any memory
 * areas that contain safety-related data.
 *
 * \note The LFS integration by TTControl is provided "as is". It correctly implements the block device drivers required
 *       for LFS on top of the \e IoSam subsystem. The application must determine whether or not the provided
 *       implementation fits its needs, e.g., the implemented error handling, and needs to adapt the integration
 *       accordingly.
 *
 * \endframe
 *
 * Its configuration and implementation are still subject to the rules defined in \ref io_drv_docs_os.
 */

/***********************************************************************************************************************
 * Error handling
 **********************************************************************************************************************/

/**
 * \page io_drv_docs_err Error handling
 * \tableofcontents{HTML:1}
 *
 * As mentioned for the \ref io_drv_docs_trap "trap handling", whenever feasible the I/O Driver implements a
 * \e defensive error handling strategy and propagates all errors to the application via return codes.
 *
 * This page serves as a summary of measures defined in \ref doc_ref "[FAM-SM]" for the error handling implemented by
 * the I/O Driver and the assumptions of use for the application software. Any information in \ref doc_ref "[FAM-SM]"
 * superseeds the content of this page.
 *
 * \frame
 * The error handling for values of the type #TtErrorType implemented by the application software must be
 * \b non-exhaustive. This means that any expression or statement used to match #TtErrorType values cannot rely on the
 * documented error codes of the function, but must always include a default match, e.g., an \e else clause for \e if
 * statements or the \e default case in a \e switch/case statement.
 *
 * \note Non-exhaustive matches prevent that the application unintentionally ignores error codes that are added in
 *       new releases of the I/O Driver and also serves as a safeguard in case of systematic errors in the I/O Driver,
 *       e.g., undocumented error codes.
 * \endframe
 *
 * I/O Driver error handling
 * =========================
 *
 * The following sections describe the error handling implemented by the I/O Driver and the possible impact on the
 * application software.
 *
 *
 * Defensive error codes
 * ---------------------
 *
 * Internally, the I/O Driver uses the error code #TT_E_NOT_OK for defensive error handling: In case an internal error
 * is detected in a call to an I/O Driver function, e.g., an invalid configuration table or other systematic errors
 * such as a violated assumption in the call sequence, the I/O Driver propagates the error code #TT_E_NOT_OK to the
 * caller.
 *
 * The value #TT_E_NOT_OK is intentionally not documented for API functions of the \e Io and \e Bsp layer. However, any
 * function may return the error code #TT_E_NOT_OK to indicate a systematic error.
 *
 * \note Due to the undocumented value #TT_E_NOT_OK it is important that the application software implements non-
 *       exhaustive matches for values of the type #TtErrorType, as required in \ref io_drv_docs_err.
 *
 * OS error handling
 * -----------------
 *
 * The \e Io layer of the I/O Driver is an abstraction layer on the operating system level. The application software
 * calls \e Io layer functions which are thus partially executed in the context of the application. This abstraction
 * layer implements certain messaging or event sequences to and from the I/O Driver tasks. Thus, whenever code executes
 * correctly, I/O Driver tasks expect messages with well-defined content, and in turn reply with the corresponding
 * payload, which is unpacked in the \e Io layer functions and provided to the application software.
 *
 * It is, however, unavoidable that I/O Driver tasks may receive unexpected messages and/or events: E.g., the mailbox
 * IDs of the driver tasks are not exposed to the application software, but a bug in the application software may still
 * unintentionally send messages to the I/O Driver tasks by overwriting the mailbox ID with a valid I/O Driver mailbox
 * ID.
 *
 * If unexpected behavior is detected by the I/O Driver, the I/O Driver drops any invalid or unexpected object and
 * activates the safe state with the status value #TT_S_ECU_FATAL_OS_CORRUPTION.
 *
 * \note Notice that no "end-to-end protection" is implemented by the I/O Driver: Messages do not include a checksum or
 *       hash since such a mechanism might still fail in a very unlikely scenario.
 */
#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_DOCS_H_FILE */