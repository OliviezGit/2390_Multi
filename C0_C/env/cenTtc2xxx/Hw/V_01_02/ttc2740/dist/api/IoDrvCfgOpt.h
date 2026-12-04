/**
 * \file IoDrvCfgOpt.h
 *
 * \brief General I/O Driver subsystem, configuration options.
 *
 * This header file defines global memory areas that are unlocked by I/O Driver tasks and the initialization task using
 * advanced protection regions, as well as the minimum/default configuration of the Initialization Task required for
 * a correct execution of the defined \ref io_drv_docs_setup_inittask "initialization sequence".
 *
 * The listed external symbols define memory ranges to which tasks require write access. All tasks unlock access to the
 * listed memory ranges via their protection regions. The symbols must be \b provided by the integration at link time.
 *
 * \attention All symbols used to declare memory ranges must be aligned to the MPU boundary for data #TT_MPU_DATA_ALIGN.
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_CFG_OPT_H_FILE
#define IO_DRV_CFG_OPT_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "pxdef.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Memory Definitions
 **********************************************************************************************************************/

// parasoft-begin-suppress TTC-CONVENTION-OPT_01-2 TTC-STYLE-NAMING_110-3
// "Style conventions do not apply to link-time symbols."
// parasoft-begin-suppress MISRAC2012-DIR_4_6-b-4 MISRA2004-6_3_b-3 MISRAC2012-RULE_1_1-b-2
// "Link-time symbols use primitive data types and are longer than typically allowed."
// parasoft-begin-suppress MISRAC2012-RULE_8_11-a-4 MISRAC2012-RULE_8_6-a-2
// "Link-time symbols use variable sized array declarations for the sake of simplicity,"

// Extern declarations for linker symbols defining common advanced protection regions.
extern unsigned int PERIPHERAL_MEM_START[];
extern unsigned int PERIPHERAL_MEM_END[];
extern unsigned int LOCAL_MEM_START[];
extern unsigned int LOCAL_MEM_END[];
extern unsigned int IO_DRV_TRAP_SAFE_START[];
extern unsigned int IO_DRV_TRAP_SAFE_END[];
extern unsigned int IO_DRV_TRAP_NONSAFE_START[];
extern unsigned int IO_DRV_TRAP_NONSAFE_END[];
extern unsigned int IO_DRV_TEST_MEM_START[];
extern unsigned int IO_DRV_TEST_MEM_END[];

// parasoft-end-suppress MISRAC2012-RULE_8_11-a-4 MISRAC2012-RULE_8_6-a-2
// parasoft-end-suppress MISRAC2012-DIR_4_6-b-4 MISRA2004-6_3_b-3 MISRAC2012-RULE_1_1-b-2
// parasoft-end-suppress TTC-CONVENTION-OPT_01-2 TTC-STYLE-NAMING_110-3

/**
 * \tracehead{10847633, Comment}
 * \section io_drv_apr_peripherals Memory area of the peripheral registers address range.
 * \name
 *
 * Range [#IO_DRV_APR_PERIPHERAL_MEM_START, #IO_DRV_APR_PERIPHERAL_MEM_END].
 * \{ */
#define IO_DRV_APR_PERIPHERAL_MEM_START &(PERIPHERAL_MEM_START)
#define IO_DRV_APR_PERIPHERAL_MEM_END   &(PERIPHERAL_MEM_END)
/** \} */

/**
 * \tracehead{10847635, Comment}
 * \section io_drv_apr_dspr_local Local DSPR memory view.
 * \name
 *
 * Range [#IO_DRV_APR_LOCAL_MEM_START, #IO_DRV_APR_LOCAL_MEM_END].
 * \{ */
#define IO_DRV_APR_LOCAL_MEM_START &(LOCAL_MEM_START)
#define IO_DRV_APR_LOCAL_MEM_END   &(LOCAL_MEM_END)
/** \} */

/**
 * \tracehead{10847637, Comment}
 * \section io_drv_apr_trap_safe Trap memory for lockstep cores.
 * \name
 *
 * Range [#IO_DRV_APR_TRAP_SAFE_MEM_START, #IO_DRV_APR_TRAP_SAFE_MEM_END].
 * \{ */
#define IO_DRV_APR_TRAP_SAFE_MEM_START &(IO_DRV_TRAP_SAFE_START)
#define IO_DRV_APR_TRAP_SAFE_MEM_END   &(IO_DRV_TRAP_SAFE_END)
/** \} */

/**
 * \tracehead{10847639, Comment}
 * \section io_drv_apr_trap_nonsafe Trap memory for non-lockstep cores.
 * \name
 *
 * Range [#IO_DRV_APR_TRAP_NONSAFE_MEM_START, #IO_DRV_APR_TRAP_NONSAFE_MEM_END].
 * \{ */
#define IO_DRV_APR_TRAP_NONSAFE_MEM_START &(IO_DRV_TRAP_NONSAFE_START)
#define IO_DRV_APR_TRAP_NONSAFE_MEM_END   &(IO_DRV_TRAP_NONSAFE_END)
/** \} */

/**
 * \tracehead{10847641, Comment}
 * \section io_drv_apr_drv_test General shared memory for testing.
 * \name
 *
 * Range [#IO_DRV_APR_TEST_MEM_START, #IO_DRV_APR_TEST_MEM_END]
 *
 * \note This memory is used for testing purposes only and both external symbols resolve to _0_ in production.
 *       Therefore, this memory must be placed as the last valid entry in the protection regions since an entry of
 *       both zeroes marks the end of the protection region list.
 *
 * \{ */
#define IO_DRV_APR_TEST_MEM_START &(IO_DRV_TEST_MEM_START)
#define IO_DRV_APR_TEST_MEM_END   &(IO_DRV_TEST_MEM_END)
/** \} */

/**
 * \tracehead{10847643, Comment}
 * \name Helper macros to determine the correct trap memory based on the core index.
 *
 * \{ */
// clang-format off
#define IO_DRV_TRAP_START(_coreIdx) ((TT_BSP_CPU_IDX_IS_LOCKSTEP_CORE(_coreIdx)) ? \
    (&(IO_DRV_TRAP_SAFE_START)) : (&(IO_DRV_TRAP_NONSAFE_START)))
#define IO_DRV_TRAP_END(_coreIdx) ((TT_BSP_CPU_IDX_IS_LOCKSTEP_CORE(_coreIdx)) ? \
    (&(IO_DRV_TRAP_SAFE_END)) : (&(IO_DRV_TRAP_NONSAFE_END)))
// clang-format on
/** \} */

/***********************************************************************************************************************
 * Definitions for the Initialization Task
 **********************************************************************************************************************/

/**
 * \tracehead{10847645, Comment}
 * \name Required default object pool and memory class for the initialization task.
 *
 * \{ */
#define IO_DRV_INITTASK_MC    PXMcTaskdefaultInit      /**< Default memory class. */
#define IO_DRV_INITTASK_OPOOL PXOpoolSystemdefaultInit /**< Default object pool. */
/** \} **/

/**
 * \tracehead{10847647, Comment}
 * \brief Required access rights for the initialization task.
 *
 * The required \ref io_drv_docs_setup_inittask "sequence for the initialization task" executes functions from
 * \ref IoDrv.h in the context of the initialization task. At least the access rights provided by this definition must
 * be granted to the initialization task for a correct execution.
 */
// clang-format off
#define IO_DRV_INITTASK_ACCESS_RIGHTS 0x0UL \
    | PXACCESS_HANDLERS                     \
    | PXACCESS_INSTALL_HANDLERS             \
    | PXACCESS_INSTALL_SERVICES             \
    | PXACCESS_REGISTERS                    \
    | PXACCESS_SYSTEMDEFAULT                \
    | PXACCESS_RESOURCES                    \
    | PXACCESS_NEW_RESOURCES                \
    | PXACCESS_SYSTEM_CONTROL               \
    | PXACCESS_MODEBITS                     \
    | PXACCESS_TASK_CREATE                  \
    | PXACCESS_TASK_CREATE_HIGHER_PRIO      \
    | PXACCESS_TASK_SET_HIGHER_PRIO         \
    | PXACCESS_CHANGE_PRIO                  \
    | PXACCESS_TASK_RESTORE_ACCESS_RIGHTS   \
    | PXACCESS_TASK_CREATE_HIGHER_ACCESS    \
    | PXACCESS_GLOBAL_OBJECTS
// clang-format on

/**
 * \tracehead{10847649, Comment}
 * \brief Required privilege level for the initialization task.
 *
 * Executing the \ref io_drv_docs_setup_inittask "sequence for the initialization task" requires access to the MCU
 * peripherals. Therefore, the initialization task uses the privilege level _Usermode1_.
 */
#define IO_DRV_INITTASK_PRIVILEGE (PXUser1Privilege)

/**
 * \tracehead{10862809, Comment}
 * \brief Required advanced protection regions for the initialization task.
 *
 * This list must be included at the \b end of the list of advanced protection regions of the initialization task: This
 * list terminates the APRs, any region that is included after this definition is ignored.
 */
// clang-format off
#define IO_DRV_INITTASK_APRS(_coreIdx) \
    {(unsigned int) IO_DRV_APR_PERIPHERAL_MEM_START, (unsigned int) IO_DRV_APR_PERIPHERAL_MEM_END, WRProtection}, \
    {(unsigned int) IO_DRV_APR_LOCAL_MEM_START,      (unsigned int) IO_DRV_APR_LOCAL_MEM_END,      WRProtection}, \
    {(unsigned int) IO_DRV_APR_TEST_MEM_START,       (unsigned int) IO_DRV_APR_TEST_MEM_END,       WRProtection}, \
    {0U, 0U, NoAccessProtection}
// clang-format on

/**
 * \tracehead{10847651, Comment}
 * \name Required read-only region for the initialization task context.
 *
 * The read-only region of the initialization task must be set up to be able to read the entire address space.
 *
 * \{ */
#define IO_DRV_INITTASK_RO_RGN_START 8UL          /**< Read-only region start. */
#define IO_DRV_INITTASK_RO_RGN_END   0xFFFFFFF8UL /**< Read-only region end. */
/** \} **/

/**
 * \tracehead{10847653, Comment}
 * \name Required stack sizes for the initialization task.
 *
 * - The interrupt stack size #IO_DRV_INITTASK_INT_STACKSIZE is fixed and cannot be chosen freely by the application.
 * - The task stack size is defined using the macro #IO_DRV_INITTASK_TASK_STACKSIZE.
 *
 * The macro #IO_DRV_INITTASK_TASK_STACKSIZE defines the expected minimum stack size required for executing the
 * \ref io_drv_docs_setup_inittask "defined sequence for the initialization task". In case the application software
 * requires additional space on the stack, it is extended using the provided parameter.
 *
 * \{ */
#define IO_DRV_INITTASK_TASK_STACKSIZE(_plusBytes) (512U + (_plusBytes)) /**< Task stack size in bytes. */
#define IO_DRV_INITTASK_INT_STACKSIZE              128U                  /**< Interrupt stack size in bytes. */
/** \} **/

/**
 * \tracehead{10847655, Comment}
 * \brief Helper macro used to align the stack size to the nearest boundary.
 */
#define IO_DRV_INITTASK_ADJUSTED_STACKSIZE(_size) (PXSTACK_ADJUST(_size) / sizeof(PxStackAligned_t))

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_CFG_OPT_H_FILE */
