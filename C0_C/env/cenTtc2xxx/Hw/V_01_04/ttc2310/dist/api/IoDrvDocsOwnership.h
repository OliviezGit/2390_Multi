/**
 * \file IoDrvDocsOwnership.h
 *
 * \brief General I/O Driver subsystem, documentation of the ownership mechanism.
 *
 * This header file is used for documentation purposes only. It contains the following pages:
 *
 * - \ref io_drv_docs_owner
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_DOCS_OWNERSHIP_H_FILE
#define IO_DRV_DOCS_OWNERSHIP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Docs
 **********************************************************************************************************************/

/**
 * \page io_drv_docs_owner Ownership
 * \tableofcontents{HTML:1}
 *
 * This page serves as a summary of measures defined in \ref doc_ref "[FAM-SM]" for the implemented ownership mechanism.
 * Any information in \ref doc_ref "[FAM-SM]" superseeds the content of this page.
 *
 * The I/O Driver does not distinguish between safe or unsafe user tasks. This means that all tasks are able to call
 * all I/O Driver API functions (restrictions apply for functions that must be called from the _InitTask_).
 *
 * \e Ownership is an additional mechanism implemented by the I/O Driver that reserves resources for the owning task no
 * matter if it is safety-related or not:
 *
 * - By initializing a resource, e.g., calling #IoPwmInit for a PWM output, the application task claims ownership.
 * - Ownership of the resource is released with a call to the deinitialization function, e.g., #IoPwmDeInit.
 * - In between the calls to the initialization and deinitialization function only the  \b owning task is allowed to
 *   modify the resource, e.g., call #IoPwmDutyCycleSet for PWMs.
 *
 * In case any other task attempts to claim ownership using the initialization function or attempts to modify a
 * resource that is owned by a different task, the I/O Driver returns #TT_E_NOT_THE_OWNER (or a trap is triggered for
 * implicit ownership, see the following sections). Thus, calls to all I/O Driver API functions are still possible at
 * any time and from any application task but are rejected by the I/O Driver in case the resource is owned by a
 * different task already.
 *
 * \note All tasks are still allowed to \e read information about an owned resource at any time since this does not
 *       interfere with the usage of the resource. E.g., calling #IoPwmStatusGet is possible from any task, even if
 *       the task does not own the resource.
 *
 * Whether or not resources of a subsystem are protected using this ownership mechanism is documented for each subsystem
 * individually and is typically indicated by the return code #TT_E_NOT_THE_OWNER.
 *
 *
 * Implicit and explicit ownership
 * ===============================
 *
 * Ownership is implemented either _explicitly_ or _implicitly_ within the I/O Driver:
 *
 * Implicit ownership using UCMs
 * -----------------------------
 *
 * \e Implicit ownership is implemented for all subsystems that use _Userspace Communication Mechanisms (UCMs)_ to
 * modify a resource, e.g., \ref IoPwm.h uses the FIFO UCM subsystem to pass the required duty cycle to the I/O Driver
 * task. This ownership mechanism is \e implicit since the UCM is allocated in a memory area that is owned by the
 * user task:
 *
 * \frame
 * Access to the memory area used by UCMs must be restricted by the application using the MPU. UCMs must be placed
 * in a memory region that is only writeable by the owning user task.
 *
 * \endframe
 *
 * Any other task attempting to modify the UCM, e.g., writing a new duty cycle value using #IoPwmDutyCycleSet, will
 * therefore trigger a _Memory Protection Write_ trap #E_TT_TRAP_C1_T3_MPW. Thus, for calls of functions using UCMs, an
 * \e explicit ownership check is not required.
 *
 * \note Only functions modifying the UCM will lead to a trap in case a different task attempts to modify the
 *       resource. Notice that this only happens if the task calls the function \e and passes the UCM variable of the
 *       owning task as parameter, which is a severe systematic error. The initialization and deinitialization
 *       functions, e.g., #IoPwmInit and #IoPwmDeInit will still return the error code #TT_E_NOT_THE_OWNER for any task
 *       that is not the owner of the resource.
 *
 * Subsystems implementing implicit ownership still also implement explicit ownership checks for the resource
 * initialization and deinitialization: In the call to the initialization function, e.g., #IoPwmInit, ownership is
 * checked explicitly (see below) before associating the UCM with the given resource; the deinitialization function,
 * e.g., #IoPwmDeInit, also checks ownership explicitly before dissociating the UCM.
 *
 * Explicit ownership
 * ------------------
 *
 * For some subsystems the usage of a UCM is not appropriate, e.g., \ref IoSsp.h. For such subsystems, the I/O Driver
 * explicitly tracks the owner of the resource. The owner is registered by a call to the corresponding \e Init function,
 * and removed in the call to \e DeInit.
 *
 * For a subsystem that protects its resources using \e explicit ownership, the I/O Driver explicitly checks the
 * ownership for each call to functions that modify a resource. Any such calls lead to the return code
 * #TT_E_NOT_THE_OWNER in case the resource is already owned by a different task.
 *
 *
 * Assumptions of use
 * ==================
 *
 * Since the I/O Driver task does not distinguish between safe or unsafe user tasks, the execution order of safe and
 * unsafe task must be controlled by the application software:
 *
 * \frame
 * All safe user tasks must initialize all safety-related resources and thereby claim ownership of safety-related
 * resources before the execution of unsafe tasks.
 *
 * \note An unsafe user task may immediately attempt to claim ownership of a resource that is used for safety-related
 *       functions. Therefore, the unsafe task can only start its execution after all safe tasks have claimed ownership
 *       of safety-related resources.
 * \endframe
 */

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_DOCS_OWNERSHIP_H_FILE */