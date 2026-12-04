/**
 * \file IoDrvDocsSetup.h
 *
 * \brief General I/O Driver subsystem, documentation of the application setup.
 *
 * This header file is used for documentation purposes only. It contains the following pages:
 *
 * - \ref io_drv_docs_setup
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_DOCS_SETUP_H_FILE
#define IO_DRV_DOCS_SETUP_H_FILE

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
 * \page io_drv_docs_setup Application setup
 * \tableofcontents{HTML:1}
 *
 * This page provides additional information and requirements for the application setup provided as part of the I/O
 * Driver release, including a summary of the relevant measures defined in \ref doc_ref "[FAM-SM]". Any information in
 * \ref doc_ref "[FAM-SM]" superseeds the content of this page.
 *
 * In contrast to other pages containing assumptions of use or required implementations by the application software,
 * the requirements listed in this page are covered by the reference implementation by the I/O Driver. However,
 * TTControl does not guarantee that all requirements listed in this page are fulfilled, all provided reference files
 * must be carefully reviewed by the system integrator.
 *
 * \attention Unless explicitly stated otherwise, files provided for the application setup are \b not part of the
 *            certification scope of the I/O Driver. Files may be adapted according to the needs of the application
 *            software. It is therefore within the responsibility of the system integrator to ensure that \b all
 *            files fulfill the application's safety requirements and the requirements in \ref doc_ref "[FAM-SM]".
 *
 * Additional information and requirements are documented in the page \ref io_drv_docs_os.
 *
 *
 * Linking and symbols
 * ==============================
 * \anchor io_drv_docs_setup_link
 *
 * The following requirements fulfill _GNR-LD-CONF_ in \ref doc_ref "[PXROS-SM]" (only the kernel memory areas are
 * defined in the \ref io_drv_docs_setup_sysprot_kernel "system protection configuration").
 *
 *
 * PXROS linker scripts and CPU mapping
 * ------------------------------------
 *
 * \frame
 * The memory configuration for PXROS must be configured using the following linker scripts provided with the PXROS
 * installation:
 *
 * - \e pxros-image.ld must be included once in the linking process and is independent of the specified core.
 * - \e pxros-core.ld must be included for each CPU core (after setting _CORE_ID = CPUn_).
 *
 * \note The linker script \e pxros-core.ld defines memory areas used by PXROS. The system protection configuration
 *       must be set up to provide read and write access to these memory areas to the PXROS kernel. Refer to the
 *       \ref io_drv_docs_setup_sysprot "requirements for the system configuration" for details.
 * \endframe
 *
 * The linker script \e pxros.ld provided with PXROS includes the above mentioned linker scripts and is therefore a
 * template file that could be adapted by the application. Instead of using \e pxros.ld directly, the application setup
 * provided with the I/O Driver instead uses the \e Mapping.ld and \e Application.ld linker scripts.
 *
 * The \e Mapping.ld and \e Application.ld linker scripts must be adapted or replaced according to the application's
 * needs but is not allowed to remove the includes of the above mentioned linker scripts \e pxros-image.ld and
 * \e pxros-core.ld.
 *
 *
 * PXROS memory regions
 * --------------------
 *
 * \frame
 * The following memory regions are used by the PXROS linker scripts and must therefore be defined and placed
 * accordingly in the application linker scripts:
 *
 * - For all CPUs, the memory regions named \e PXDATA_CPUn_, where _n_ is the corresponding CPU number.
 *   This region contains kernel data and must be mapped to RAM.
 * - A single memory region \e RODATA_MEM, which is used by PXROS to define the read-only sections \e .copy_sec and
 *   \e .clear_sec.
 *
 * The linker script \e BspMemoryAliases.ld provided with the I/O Driver defines the corresponding \e REGION_ALIASes for
 * all required memory regions. The system integrator must ensure that all memory aliases are correct and match the
 * application's needs. No modifications within \e BspMemoryAliases.ld _should_ be necessary.
 * \endframe
 *
 *
 * Application linker scripts
 * --------------------------
 *
 * \frame
 * The following linker scripts provided by the I/O Driver must be included by the main application linker script.
 * These files also define the clear and copy tables such that \e .copy_sec and \e .clear_sec, which are also used by
 * \e pxros-core.ld, are correctly initialized by the startup code of the I/O Driver Board Support Package (BSP):
 *
 * - \e BspStart.ld must be included to declare the correct entry point and architecture.
 * - \e BspSections.ld must be included to declare all sections used by the BSP.
 * - \e BspTablesBegin.ld must be included before any memory regions are added to either \e .copy_sec or \e .clear_sec.
 *   This file defines the start addresses of the clear and copy tables.
 * - \e BspTablesEnd.ld must be included after all memory regions have defined to "close" the clear and copy tables
 *    with the correct alignment.
 * - \e BspTablesFinalize.ld is must be included earliest after \e BspTablesEnd.ld. It defines the configuration
 *   table used by the startup code.
 *
 * None of the above mentioned files are intended to be modified by the system integrator. However, these linker
 * scripts - especially \e BspTablesFinalize.ld - contain references to symbols that must be declared by the application
 * linker script.
 *
 * The system integrator must ensure that the linker scripts match and that they fit the application's needs.
 * \endtrace
 *
 * The I/O Driver application setup includes the linker script \e Application.ld, which already contains the
 * required includes of the above mentioned linker scripts and the required symbols. This file should be used as
 * template for the application linker script.
 *
 * \frame
 * Except for \e IoDrvTrap.ld and \e IoDrvTrapNonsafe.ld, none of the linker scripts with the \e Io prefix, e.g.
 * \e IoDrv.ld and \e IoDrvShared.ld must be modified by the application. All linker scripts with the \e Io prefix
 * must be used according to the instructions given below:
 *
 * - \e IoDrvLocal.ld and \e IoDrvCanLocal.ld must be included immediately after \e BspTablesBegin.ld.
 * - \e IoSam.ld and \e IoDrvQm.ld must be included on the core with ID _1_.
 * - \e IoDrvTrap.ld must be included once on a lockstep core.
 * - \e IoDrvTrapNonsafe.ld must be included once on a non-lockstep core. In case the ECU does not have an MCU with a
 *   non-lockstep core it must be included on the same (lockstep) core as \e IoDrvTrap.ld.
 *
 * \note \e IoDrvTrap.ld and \e IoDrvTrapNonsafe.ld can be modified according to the selected memory. It is recommended
 *       to avoid modifications unless necessary.
 *
 * The following linker scripts must be included once and in the following order on the master core:
 * - \e IoDrv.ld
 * - \e IoFee.ld
 * - \e IoDrvShared.ld
 *
 * The following linker scripts can be included on any lockstep core but should be included on the core where the
 * corresponding tasks are initialized by the application software:
 * - \e IoCan.ld
 * - \e IoLin.ld
 * - \e IoUart.ld
 *
 * \note Even though \e IoCan driver tasks can be initialized on multiple cores there is only a single linker script
 *       handling all cores. The linker script should be included on the core that handles the most traffic.
 * \endframe
 *
 *
 * System configuration and linker symbols
 * ---------------------------------------
 *
 * The I/O Driver application setup implements the system configuration in the files \e SystemCfg.c and \e SystemCfg.h.
 * These file can be used as template by the system integrator; the values must be adapted according to the
 * application's needs.
 *
 *
 * ### PXROS linker symbols and InitSpec ###
 *
 * \frame
 * For each core, the application software must provide the following symbols used by \e pxros-core.ld. The value of
 * the symbol must have the same value as the field specified in the column "PxInitSpec_T field" in the \e InitSpec
 * of the kernel instance and the corresponding core:
 *
 * | Symbol                           | Description                              | \e PxInitSpec_T field   |
 * | :------------------------------- | :--------------------------------------- | :---------------------- |
 * | \e __NUM_OF_PXOBJS__CPUn_        | Number of PXROS objects.                 | \e is_obj_number        |
 * | \e __NUM_OF_GLOBAL_PXOBJS__CPUn_ | Number of globally usable PXROS objects. | \e is_global_obj_number |
 * | \e __PXROS_NAMESIZE___CPUn_      | Maximal length of object names.          | \e is_obj_namelength    |
 * \endframe
 *
 * The I/O Driver application setup defines the above symbols in the system configuration files \e SystemCfg.h and
 * \e SystemCfg.c and also assigns the given values to the \e InitSpec in the corresponding kernel instance.
 *
 *
 * ### User system stack size ###
 *
 * \frame
 * For each core, the application software must provide the symbol \e USER_SYSTEM_STACK_SIZE_CPUn_ to define the system
 * stack size. The system stack size on each core must be set to a value larger than or equal to _512_ (bytes).
 *
 * \note As mentioned in the \ref io_drv_docs_access_none "requirements for application task's access rights", user
 *       tasks are not allowed to install handlers and therefore cannot use interrupts. The I/O Driver, however, uses
 *       handlers and therefore requires a minimal system stack size.
 * \endframe
 *
 * The I/O Driver application setup defines the above symbol in the system configuration files \e SystemCfg.h and
 * \e SystemCfg.c
 *
 *
 * System protection configuration
 * =================================
 * \anchor io_drv_docs_setup_sysprot
 *
 * The I/O Driver application setup implements the system protection configuration in the files
 * \e SystemProtectionCfg.c and \e SystemProtectionCfg.h. These file can be used as template by the system integrator;
 * the values must be adapted according to the application's needs.
 *
 *
 * PXROS kernel memory areas
 * ----------------------------------------
 * \anchor io_drv_docs_setup_sysprot_kernel
 *
 * \frame
 * As mentioned in the \ref io_drv_docs_setup_link "requirements for PXROS linking" the linker script \e pxros-core.ld
 * must be included on each core. For each core, \e pxros-core.ld defines the following symbols used by PXROS.
 *
 * | Symbol                              | Description                                       |
 * | :---------------------------------- | :------------------------------------------------ |
 * | \e PxTricSystemDataLowerBound_CPUn_ | Start address of the PXROS memory area            |
 * | \e PxTricSystemDataUpperBound_CPUn_ | End address of the PXROS memory area              |
 * | \e PxGlobalMem_begin_CPUn_          | Start address of the PXROS objects                |
 * | \e PxGlobalMem_end_CPUn_            | End address of the PXROS objects                  |
 * | \e PXROS_SYSTEM_STACK_BEGIN_CPUn_   | Start address of the system stack                 |
 * | \e PXROS_SYSTEM_STACK_CPUn_         | Initial address of the system stack (end address) |
 *
 * These symbols are pairs of start and end addresses that specify memory areas used by the PXROS kernel. The system
 * protection configuration must be set up to provide read and write access to the memory areas to the PXROS kernel,
 * if used:
 *
 * | Start address                       | End address                         |
 * | :---------------------------------- | :---------------------------------- |
 * | \e PxTricSystemDataLowerBound_CPUn_ | \e PxTricSystemDataUpperBound_CPUn_ |
 * | \e PxGlobalMem_begin_CPUn_          | \e PxGlobalMem_end_CPUn_            |
 * | \e PXROS_SYSTEM_STACK_BEGIN_CPUn_   | \e PXROS_SYSTEM_STACK_CPUn_         |
 * \endframe
 *
 * The system protection configuration in the application setup provided with the I/O Driver is set up to fulfill the
 * above requirement by adding all of the above memory regions \b except \e PxGlobalMem to the system data protection
 * regions. See also, the requirement for the \ref io_drv_docs_setup_sysprot_mpu "system and kernel MPU configuration".
 *
 * \note The global memory \e PxGlobalMem is \b not part of the default system protection configuration provided with
 *       the I/O Driver since this is a global shared memory that is currently not used. If this global memory is used
 *       by the application, then the system integrator must change the data protection regions accordingly.
 *
 * \attention The default system protection configuration provided with the I/O Driver currently uses all data
 *            protection regions. The system integrator must rearrange the regions, e.g., by combining overlapping
 *            regions, in case a different configuration is necessary. The kernel, system and user permissions must
 *            be adapted accordingly as documented in the \ref io_drv_docs_setup_sysprot_mpu "below section".
 *
 *
 *
 * System and kernel MPU configuration
 * -------------------------------------
 * \anchor io_drv_docs_setup_sysprot_mpu
 *
 * The following requirements fulfill _GNR-MPU-CONF_ in \ref doc_ref "[PXROS-SM]". The system protection configuration
 * and linker scripts in the application setup provided with the I/O Driver are set up to fulfill the below
 * requirements.
 *
 *
 * ## Data protection regions ##
 *
 * \frame
 * The data protection regions for each available core must be configured according to the following table using the
 * \e PxInitSpec_T.is_sys_data structure of the \e InitSpec. The columns "System" and "Kernel" reflect the system
 * protection sets _0_ and _1_:
 *
 * - The \e System column uses set _0_ and is enabled in fast fandlers as well as in interrupt handlers that are not
 *   installed via the PXROS interrupt interface.
 * - The \e Kernel column uses set _1_ and is the kernel protection set and is active in the PXROS kernel and in the
 *   PXROS trace function.
 *
 * |  DPR  | Description           | Range                                                           | Kernel | System |
 * | :---: | :-------------------- | :-------------------------------------------------------------- | :----: | :----: |
 * |   0   | Read-only data        | 0x0 - 0xFFFFFFFF                                                |   R    |   R    |
 * |   1   | CSA area of CPUn      | CPUn CSA start - end address                                    |  R+W   |   -    |
 * |   2   | PXROS kernel data     | \e PxTricSystemData_  \e LowerBound_CPUn_ - \e UpperBound_CPUn_ |  R+W   |   -    |
 * |   3   | Peripheral area       | Start address - end address of the peripheral area              |  R+W   |  R+W   |
 * |   4   | PXROS system stack    | \e PXROS_SYSTEM_STACK_ \e BEGIN_CPUn_ - \e CPUn_                |  R+W   |  R+W   |
 * |   5   | RAM                   | RAM area start address - end address                            |   -    |  R+W   |
 * |   6   | Locally addressed RAM | Locally addressed RAM area start address - end address          |   -    |  R+W   |
 * |   7   | Trap memory           | Trap memory area start address - end address                    |  R+W   |   -    |
 *
 * \note As documented in the \ref io_drv_docs_access_none "requirements for application task's access rights" the
 *       application software is not allowed to use interrupts or install handlers. Therefore, the \e System protection
 *       set _0_ is only used by the handlers installed by the I/O Driver and thus represents the interrupt context of
 *       the I/O Driver.
 * \endframe
 *
 * The DPRs for the RAM area and the locally addressed RAM unlock the entire RAM for the interrupt handlers of the
 * I/O Driver. Locally addressed areas must be listed explicitly since different addresses are used to access areas
 * that are within the RAM area.
 *
 * The trap memory is reserved by the \e IoDrvTrap sub-subsystem and can be located by the application software using
 * the corresponding linker script. Access to this memory area is required by the trap handler to store the
 * corresponding trap record.
 *
 *
 * ## Code protection regions ##
 *
 * \frame
 * The code protection regions are configured using \e PxInitSpec_T.is_sys_code and \e PxInitSpec_T.is_task_code in the
 * \e InitSpec and typically use symbols for the address ranges provided by the corresponding linker scripts.
 *
 * Access to at least the following code regions must be granted for the system \e PxInitSpec_T.is_sys_code and tasks
 * \e PxInitSpec_T.is_task_code:
 *
 * | Description            | System | Task  |
 * | :--------------------- | :----: | :---: |
 * | PXROS trap table       |   x    |       |
 * | PXROS interrupt table  |   x    |       |
 * | Locally addressed PSPR |   x    |   x   |
 *
 * Additional permissions must be granted for each memory area containing the mapped code areas of user tasks and
 * I/O Driver tasks.
 * \endframe
 *
 * By default, the I/O Driver uses the locally addressed PSPR for code sections that are mapped to a specific core,
 * whereas the default \e .text section for all other code.
 *
 *
 * System and I/O Driver initialization
 * ====================================
 *
 * As mentioned for the \ref io_drv_docs_startup "startup code and the initialization task" and the
 * \ref io_drv_docs_inittask "initialization task context", the application software must provide a valid
 * implementation for the main functions and initialization tasks of all cores.
 *
 *
 * Core specific main functions and startup
 * ----------------------------------------
 * \anchor io_drv_docs_setup_main
 *
 * Except for the PXROS initialization, the Board Support Package (BSP) provided with the I/O Driver executes all steps
 * required by _GNR-KRN-START_ in \ref doc_ref "[PXROS-SM]".
 *
 * \frame
 * Only the Board Support Package (BSP) provided with the I/O Driver must be used as primary startup code. The system
 * integrator is not allowed to link any startup code that is executed \e prior to the provided startup code.
 *
 * \note This requirement can be fulfilled by linking the BSP provided with the I/O Driver.
 * \endframe
 * \frame
 * For each core _n_, the application software must implement the following call sequence for the core specific main
 * function \e MainCore[n]:
 *
 * - On the master core the function #IoDrvInit must be called to initialize the I/O Driver.
 * - Optionally, after executing #IoDrvInit, the application may call additional I/O Driver initialization functions
 *   that must be called in the \e main context, e.g., write the FPU trap configuration using #BspCpuFpuTrapCfgSet.
 * - After all I/O Driver initialization functions have been executed successfully, the operating system must be
 *   started by calling \e PxInitializeBeforePxInit, followed by a call to \e PxInit.
 *
 * In case any of the previously mentioned functions fail to execute successfully, the execution must stop, e.g.,
 * by entering an infinite loop. In case of a successful execution the call to the function \e PxInit does not return,
 * the operating system starts the initialization task.
 *
 * \note The function \e MainCore[n] is called by the Board Support Package (BSP) of the I/O Driver for each core.
 * \endframe
 *
 * The application setup provided with the I/O Driver provides \e MainShared and \e MainCore[n] files that implement
 * the above requirement.
 *
 *
 * Sequence and setup for the initialization tasks
 * -----------------------------------------------
 * \anchor io_drv_docs_setup_inittask
 *
 * ## Initialization task sequence ##
 *
 * \frame
 * The following call sequence must be implemented for each initialization task:
 *
 * - First, the I/O Driver trap handler must be installed for each class by calling \e PxTrapInstallHandler with
 *   the function #IoDrvTrapHandler as parameter. See also, \ref io_drv_docs_trap_hdl "I/O Driver trap handler".
 * - Then, the I/O Driver message handling routine for PXROS must be installed by calling \e PxSetMessageFun with
 *   the function #IoDrvPxMsgHdl as parameter.
 * - Only then the PXROS timebase is initialized by calling #IoDrvOsTimebaseInit.
 *
 * At this point the operating system is running with the correct tick configuration and the I/O Driver tasks can
 * be initialized:
 *
 * - Optionally, the application can initialize the CPU load measurement by calling #IoDrvCpuLoadInit.
 * - The I/O Driver tasks must be initialized by calling #IoDrvTasksInit.
 * - After calling #IoDrvTasksInit, the application can initialize optional I/O Driver tasks by calling the
 *   corresponding initialization functions, e.g., #IoCanTasksInit.
 * - Once all I/O Driver task initialization functions have been called, the #IoDrvTasksInitComplete function must
 *   be called to conclude the task initialization and start the I/O Driver tasks.
 * - Only once all I/O Driver tasks have been initialized and started, the application is allowed to initialize its
 *   own tasks.
 *
 * In case any of the previously mentioned functions fail to execute successfully, the execution must stop, e.g.,
 * by entering an infinite loop.
 *
 * At the end of the initialization, the initialization task should decrease its priority to the minimum priority
 * supported by the system in order to run as idle task. In case #IoDrvCpuLoadInit has been called during the
 * initialization sequence, only #IoDrvCpuLoadRun must be called in the task loop.
 *
 * \attention Notice that application specific functions must not be executed in the context of the initialization task,
 *            see \ref io_drv_docs_inittask "Initialization task context".
 * \endframe
 *
 * ## Advanced protection regions ##
 *
 * All initialization tasks must unlock access to the defined APRs in #IO_DRV_INITTASK_APRS. This macro contains a list
 * of regions of type \e PxProtectRegion_T and can therefore be included at the end of the APR list of the corresponding
 * initialization task.
 *
 * Notice that #IO_DRV_INITTASK_APRS terminates the APR list and must therefore be placed at the end of the lise since,
 * otherwise, all regions following the macro will be ignored. E.g., if the application's initialization task needs
 * access to a memory region [APP_MEM_START, APP_MEM_END], then the APR list used by the initialization task could be
 * defined as following:
 *
 * \code{.c}
 * static const PxProtectRegion_T initTaskAPRsCoreN[] = {
 *     {(unsigned int) APP_MEM_START, (unsigned int) APP_MEM_END, WRProtection},
 *     IO_DRV_INITTASK_APRS(n),
 * };
 * \endcode
 *
 * ## Task configuration and context ##
 *
 * The following settings must be used for the task specification of the initialization task:
 * - \e .ts_mc           = #IO_DRV_INITTASK_MC,
 * - \e .ts_opool        = #IO_DRV_INITTASK_OPOOL,
 * - \e .ts_privileges   = #IO_DRV_INITTASK_PRIVILEGE,
 * - \e .ts_accessrights = #IO_DRV_INITTASK_ACCESS_RIGHTS.
 *
 * The read-only data area in the task's context must be configured to allow read access to the entire address space,
 * e.g., using the definitions #IO_DRV_INITTASK_RO_RGN_START and #IO_DRV_INITTASK_RO_RGN_END as lower and upper bounds
 * respectively.
 *
 * ## Task stacks ##
 *
 * The initialization task uses both, a task stack and an interrupt stack. The interrupt stack size is fixed and cannot
 * be chosen freely by the application. For the task stack a minimum size is required by the I/O Driver since certain
 * I/O Driver functions are executed in the initialization task's context. The following macros must be used
 * to define the stack sizes of the initialization task:
 *
 * - #IO_DRV_INITTASK_INT_STACKSIZE is the fixed interrupt stack size.
 * - #IO_DRV_INITTASK_TASK_STACKSIZE is a macro that allows to pass additional bytes for the task's stack size.
 *
 * E.g., an application may call additional setup functions in the initialization task and may therefore a larger
 * task stack size. The additional size can be passed to the macro #IO_DRV_INITTASK_TASK_STACKSIZE.
 *
 *
 * Additional measures
 * ===================
 *
 * Additional requirements for the use of PXROS are documented \ref io_drv_docs_os.
 */

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_DOCS_SETUP_H_FILE */