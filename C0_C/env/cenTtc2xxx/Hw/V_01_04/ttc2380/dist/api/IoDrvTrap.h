/**
 * \file IoDrvTrap.h
 *
 * \brief General I/O Driver subsystem, trap handling.
 *
 * Trap handling
 * =============
 *
 * This subsystem provides the trap handler routine #IoDrvTrapHandler that must be installed in the initialization task
 * of each core and for each available trap class.
 *
 * See also, \ref io_drv_docs_trap_hdl "System and I/O Driver initialization". This routine is invoked by the operating
 * system each time a trap occurs.
 *
 * \trace{11029170, Specification}
 * All traps are considered to be systematic, unrecoverable errors. The I/O Driver does therefore not return from a
 * trap. Instead, the I/O Driver stores relevant debug information in a trap record and to a RAM area that is not
 * cleared on a software reset. After storing the debug information:
 *
 * - On lockstep (safe) cores, the trap handler routine enters an infinite loop and thereby prevents the I/O Driver
 *   from servicing the CPU internal watchdogs, ultimately leading to an ECU reset.
 * - On non-lockstep (nonsafe) cores, the trap handler enters an infinite loop, but the I/O Driver tasks keep executing.
 *
 * Thus, on lockstep cores any trap always leads to an ECU reset, whereas a trap on a non-lockstep core \b blocks the
 * executing core until an ECU reset is initiated by the application _or_ the ECU is powered down.
 *
 * \note Since all non-lockstep cores are completely isolated from the lockstep cores, the lockstep cores continue
 *       executing even if there is a trap on any non-lockstep cores. If an ECU has multiple non-lockstep cores, only
 *       the non-lockstep core causing the trap will be blocked, any other core continues executing.
 * \endtrace
 *
 * PXROS default trap handler
 * ==========================
 *
 * For detailed information please refer to the \ref doc_ref "[FAM-SM]" and the dedicated
 * \ref io_drv_docs_pxros "page on trap- and PXROS handlers".
 *
 * This subsystem also provides an implementation for \e PxTrapAbort. It calls the required installed trap handler
 * #IoDrvTrapHandler. The \e PxTrapAbort handler is called for any trap for which the #IoDrvTrapHandler has not been
 * installed: This must not be possible since it is mandatory to install the #IoDrvTrapHandler for all traps and on all
 * cores. If the \e PxTrapAbort handler is triggered nonetheless, the ID of the executing task is \b not available and
 * thus set to an \b invalid value.
 *
 * \note Since the implementations of \e PxTrapAbort, \e PxAbort and \e PxMessageFunDefault are already part of the I/O
 *       Driver, it is not possible to provide different implementations as part of the application software. The use of
 *       this subsystem and thus the trap handler #IoDrvTrapHandler is mandatory.
 *
 *
 * Monitoring non-lockstep cores
 * =============================
 *
 * Non-lockstep cores are not supervised by the I/O Driver and as mentioned in the previous section, a trap on a non-
 * lockstep core only blocks the executing core, but won't stop the execution of a lockstep core. Therefore, if a
 * non-lockstep core is used, it is the responsibility of the application to monitor the execution status of the non-
 * lockstep cores.
 *
 * The I/O Driver only provides the means to evaluate whether or not \e any of the non-lockstep cores has triggered a
 * trap; the function #IoDrvTrapNonsafeGet can be used for that purpose. The I/O Driver does \b not, however, provide
 * any means to monitor each non-lockstep core \e individually. If necessary, this can be implemented by the
 * application, e.g., by monitoring an interaction counter of a task running on the corresponding core or by requiring
 * a message from a task on each used non-lockstep core within given time intervals.
 *
 *
 * Trap records and evaluation
 * ===========================
 * \anchor io_drv_trap_eval
 *
 * The application can read and reset the trap record using the following sequence:
 *
 *  - Using the #IoDrvTrapGet, the application software checks if a trap record is present.
 *  - If trap record is present, the application may use the \e Get functions to further analyze the trap.
 *  - Once all information has been read, the #IoDrvTrapInfoClear function is used to clear the stored trap record.
 *
 * This sequence is typically executed by a safe application task on boot since any trap on a lockstep core leads to an
 * ECU reset. The trap information remains cleared until a new trap is triggered; in a typical application life cycle
 * the function #IoDrvTrapGet reports that no trap record is available.
 *
 * \trace{11029172, Specification}
 * Since traps on lockstep cores lead to an ECU reset, the I/O Driver only stores a single trap record for all lockstep
 * cores. This has the effect that only the first trap is written to the trap record. Subsequent traps, or traps that
 * have been triggered on a different core at the same time, are not stored until the trap record is cleared.
 *
 * The same applies for non-lockstep cores: Only one record is available for all non-lockstep cores. Thus, in
 * total, the I/O Driver manages \e two trap records:
 *
 * - one trap record for the lockstep cores
 * - and one for the non-lockstep cores.
 *
 * The #IoDrvTrapGet function \b prioritizes the trap information of the \b lockstep cores, i.e., if a trap record is
 * present for both, a lockstep core and a non-lockstep core, the function - and subsequently all \e Get functions -
 * only provide the trap information for the lockstep core (refer to the documentation of #IoDrvTrapGet).
 * \endtrace
 *
 * \note In case the application software needs to be able to provide trap records for both, lockstep and non-lockstep
 *       cores, the evaluation of traps on \e non-lockstep cores must be performed during runtime after
 *       #IoDrvTrapNonsafeGet indicates that a trap has been detected on a non-lockstep core. The evaluation of the
 *       \e lockstep cores should always be performed on boot, since any trap on a lockstep core always leads to an
 *       ECU reset. Notice that #IoDrvTrapInfoClear can also be used during runtime and thus - unless traps happen on
 *       lockstep cores at the same time - the application software can handle traps on all non-lockstep cores.
 *
 * If the trap record is not cleared, the I/O Driver does \b not overwrite the previous record. The application must
 * check and clear the trap record in each driving cycle, e.g,. at least on boot.
 *
 * \attention All \e Get functions marked as re-entrant in this sub-subsystem are only re-entrant until the first call
 *            to #IoDrvTrapInfoClear. Re-entrancy is \b not guaranteed \e during the execution of #IoDrvTrapInfoClear.
 *
 *
 * Trap memory area
 * ================
 *
 * The trap record is stored by the I/O Driver in a dedicated memory area that can be relocated by the application
 * software using the \e IoDrvTrap.ld and \e IoDrvTrapNonsafe.h linker scripts. Please refer to the linker script
 * documentation.
 *
 *
 * Traps triggered by the Floating Point Unit (FPU)
 * ================================================
 * \anchor io_drv_trap_fpu
 *
 * As documented in #BspCpuFpuTrapCfgSet, it is possible to configure traps for exceptions triggered by the FPU. Refer
 * to the documentation of #TtBspFpuExcType for details about which exceptions are available.
 *
 * FPU exceptions are indicated via the trap type #E_TT_TRAP_C4_T4_CAE: In case #IoDrvTrapInfoGet indicates the trap
 * type #E_TT_TRAP_C4_T4_CAE, the function #IoDrvTrapFpuInfoGet can be used to check if the trap was indeed triggered
 * by the FPU.
 *
 * It is important to keep in mind that the program counter stored by a core dump or the Context Save Areas (CSAs) is
 * inexact in case of FPU exceptions. The dedicated \e pc in the #TtTrapFpuInfoType read in the call to
 * #IoDrvTrapFpuInfoGet must be used instead.
 *
 *
 * Debugging trap handling during development
 * ==========================================
 * \anchor io_drv_trap_dbg_dev
 *
 * During development, e.g., with a debugger attached, it is typically desirable to halt the execution of the current
 * core on a trap and immediately analyze the trap once it occurs. This #IoDrvTrapHandler supports such a workflow by
 * executing a \e debug instruction after all available information has been stored:
 *
 * The \e debug instruction causes a "Debug Event" in case a debugger is attached or the debug mode is enabled, i.e.,
 * _DBGSR.DE == 1_. On such a debug event the execution halts at the \e debug instruction. This \e debug instruction
 * is executed \e after the #IoDrvTrapHandler has filled its trap record. If no debugger is attached, the
 * instruction executes a no-operation \e NOP; this instruction therefore has no effect in the production software
 * (where no debugger is attached).
 *
 * Thus, by default and if a debugger is attached, the #IoDrvTrapHandler halts the execution using a \e debug
 * instruction. The functions and data defined in \ref IoDrvTrapRecord.h can be used to \b visually, but \b not
 * programmatically, inspect the trap, e.g., using a debugger.
 *
 *
 * Debugging the trap handling flow
 * ================================
 * \anchor io_drv_trap_dbg_flow
 *
 * As mentioned in the previous sections, on lockstep cores the #IoDrvTrapHandler collects all relevant information into
 * a trap record and then waits for a watchdog reset; the application in turn must read, evaluate and clear the trap
 * information on each boot.
 *
 * By default and as described in the \ref io_drv_trap_dbg_dev "previous section", the I/O Driver executes a \e debug
 * instruction after writing the trap record. Without additional measures, this would prevent debugging the entire
 * trap handling sequence with a debugger attached, e.g., triggering a trap, waiting for a reset and then reading
 * the information in the application.
 *
 * To be able to debug this flow, the execution of the \e debug instruction can be disabled: The I/O Driver can be
 * prevented from executing the \e debug instruction by setting the \e dbg.noDebugOnTrap parameter in the call to
 * #IoDrvInit to #TT_TRUE. In such a configuration, the #IoDrvTrapHandler enters an infinite loop after processing
 * the trap, waiting for a watchdog reset.
 *
 * \note When configuring \e dbg.noDebugOnTrap to #TT_TRUE it is also necessary to ensure that the debugger does not
 *       disable or service the CPU watchdogs and that execution is continuing on a reset. E.g., for a Lauterbach
 *       debugger it is necessary to configure following settings:
 *       - Enable the TriCore watchdog timers using the setting _SYStem.Option.WDTSUS ON_
 *       - Configure the reset behavior to continue executing on a reset using _SYStem.Option.RESetBehavior RestoreGo_
 *
 *
 * Restrictions for HW debuggers
 * =============================
 *
 * When attaching a HW debugger, e.g., Lauterbach, the CPU internal watchdogs may not be restarted after a watchdog
 * reset, even when following the steps from the \ref io_drv_trap_dbg_flow "previous section". E.g., if a trap occurs
 * on a lockstep core and the ECU triggers a reset due to the CPU internal watchdogs no longer being serviced, then
 * the \e restore-and-go feature of the HW debugger can prevent the CPU watchdogs from running. Only after a breakpoint
 * is set or if the CPU is stopped and restarted, the CPU watchdogs continue running.
 *
 * Therefore, when debugging the trap handling, only the first trap is registered. If another trap occurs while a
 * debugger is attached, it can happen that only the core where the trap occurred is blocked, but no ECU reset is
 * performed.
 *
 * This only affects the behavior of the CPU while debugging and does \e not happen if no debugger is attached.
 *
 *
 * \e IoDrv is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DRV_TRAP_H_FILE
#define IO_DRV_TRAP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtTrap.h"
#include "pxdef.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10847677, Comment}
 * \brief Maximum number of CSAs that can be stored by the I/O Driver for a trap.
 */
#define IO_DRV_TRAP_CSA_MAX 8U

/***********************************************************************************************************************
 * Trap handler functions.
 **********************************************************************************************************************/

/**
 * \tracehead{10847679, Specification} \sis
 * \brief I/O Driver trap handler.
 *
 * This trap handler must be installed by the initialization task on each core and for all trap classes, using
 * \e PxTrapInstallHandler. The custom argument \e arg of \e PxTrapInstallHandler must be set to the core \b index
 * of the executing core.
 *
 * \param [in] trap          Trap information (CLASS and TIN).
 * \param [in] coreIdx       Index of the core where the trap has occurred.
 * \param [in] taskId        ID of the executing task.
 * \param [in] dstr          Content of the Data Synchronous Error Trap Register (DSTR), see #TtTrapDstrType.
 * \param [in] addrOfAccess  Content of the Data Error Address Register (DEADD), i.e., error address.
 * \param [in] csa           Content of the Context Save Area (CSA) when the trap occurred.
 *
 * \return PxBool_t  This function does not return from a trap. The return type exists for compatibility reasons.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Installing a trap handler with \e PxTrapInstallHandler has the effect that this handler runs in the MPU
 *       context, which is the combination of the kernel context and the installing task's context. Thus, inside this
 *       handler any kernel data and any data that is accessible by the installing task (e.g., initialization task)
 *       can be accessed. This trap handler requires write access to the trap memory, see \e IoDrvTrap.ld and
 *       \e IoDrvTrapNonsafe.ld.
 */
// parasoft-begin-suppress METRICS-15-3 "Function has more parameters than typically allowed; defined by PXROS."
PxBool_t IoDrvTrapHandler(
    PxTrapTin_t trap, PxUInt_t coreIdx, PxUInt_t taskId, PxUInt_t dstr, PxUInt_t *addrOfAccess, TC_CSA_t *csa);
// parasoft-end-suppress METRICS-15-3

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{10847681, Specification} \sis
 * \brief Checks if a trap record is present and provides the source information of the recorded trap.
 *
 * This function indicates whether the I/O Driver was able to store any trap information to its trap records, and
 * provides the ID of the task that has triggered the trap, as well as the index of the executing core. Depending on
 * the trap type only a subset of the information is available and can thus be retrieved using the \e Get functions.
 * Optional parts are indicated using additional output parameters in the corresponding \e Get function.
 *
 * If a trap record is present for both, the non-lockstep and the lockstep cores, only the trap data of the \b lockstep
 * core is provided. Subsequently, the functions \e IoDrvTrap[data]Get functions always only provide the data of the
 * resolved trap record. It is therefore not possible to retrieve further information in case traps have been recorded
 * on both, the lockstep and non-lockstep cores.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism is used.
 *
 * \param [out] taskId   ID of the task that has caused the trap (only set if \e present is #TT_TRUE).
 * \param [out] coreIdx  Index of the executing core when the trap has occurred (only set if \e present is #TT_TRUE).
 * \param [out] present  Indicates whether or not any trap data could be read:
 *                         - #TT_TRUE:  The trap record could be read.
 *                         - #TT_FALSE: No trap information has been stored.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK            Everything OK.
 * \retval #TT_E_NULL_POINTER  Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note To explicitly check the presence of a trap on a non-lockstep core, use #IoDrvTrapNonsafeGet.
 */
TtErrorType IoDrvTrapGet(uint32 *const taskId, uint32 *const coreIdx, boolean *const present);

/**
 * \tracehead{10847683, Specification} \sis
 * \brief Checks if a trap record is present for a \b non-lockstep core.
 *
 * Refer to the documentation of #IoDrvTrapGet. This function explicitly reads the trap memory of the non-lockstep cores
 * and thus allows the application software to monitor the non-lockstep cores. If any of the non-lockstep cores has
 * triggered a trap, this function provides the \e taskId and \e coreIdx of the non-lockstep core that is now blocked
 * in the trap handler.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism is used.
 *
 * \param [out] taskId   ID of the task that has caused the trap (only set if \e present is #TT_TRUE). [optional]
 * \param [out] coreIdx  Index of the executing core when the trap has occurred.
 *                       Only set if \e present is #TT_TRUE. [optional]
 * \param [out] present  Indicates whether or not any trap data could be read:
 *                         - #TT_TRUE:  The trap record could be read.
 *                         - #TT_FALSE: No trap information has been stored.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK            Everything OK.
 * \retval #TT_E_NULL_POINTER  Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref io_drv_trap_eval "introduction on trap handling" for more information.
 */
TtErrorType IoDrvTrapNonsafeGet(uint32 *const taskId, uint32 *const coreIdx, boolean *const present);

/**
 * \tracehead{10847685, Specification} \sis
 * \brief Reads the trap information of the recorded trap.
 *
 * It may happen that a trap has occurred and thus been recorded, but no additional trap information could be stored by
 * the I/O Driver. This is indicated by the output parameter \e present.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism is used.
 *
 * \param [out] trapInfo  Output buffer.
 * \param [out] present   Presence of \e trapInfo:
 *                         - #TT_TRUE:  The trap information from the trap record has been written to \e trapInfo.
 *                         - #TT_FALSE: The trap record does not contain trap information, \e trapInfo was not written.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR  No trap record present (see #IoDrvTrapGet).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDrvTrapInfoGet(TtTrapInfoType *const trapInfo, boolean *const present);

/**
 * \tracehead{10847687, Specification} \sis
 * \brief Reads the core dump of the recorded trap.
 *
 * It may happen that a trap has occurred and thus been recorded, but no core dump could be stored by the I/O Driver.
 * This is indicated by the output parameter \e present.*
 *
 * \par OS mechanism
 *      To avoid unnecessarily large copy operations, the parameter \e coreDump is set to point directly to the
 *      I/O Driver memory area containing the core dump. Since user tasks must not have the permission to write to
 *      the I/O Driver memory areas, any write access to the provided location will result in a trap.
 *
 * \param [out] coreDump  Address of the pointer that is set to the memory location of the core dump.
 * \param [out] present   Presence of \e coreDump:
 *                         - #TT_TRUE:  A core dump is present, \e coreDump has been set to point to its location.
 *                         - #TT_FALSE: The trap record does not contain a core dump, \e coreDump was not written.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR  No trap record present (see #IoDrvTrapGet).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDrvTrapCoreDumpGet(TtTrapCpuCoreDumpType **coreDump, boolean *const present);

/**
 * \tracehead{10847689, Specification} \sis
 * \brief Reads the Context Save Areas (CSAs) of the recorded trap.
 *
 * No CSAs are stored for the trap #E_TT_TRAP_C3_T4_FCU. For any other trap, the driver attempts to store up to
 * #IO_DRV_TRAP_CSA_MAX CSAs in the trap record.
 *
 * \par OS mechanism
 *      To avoid unnecessarily large copy operations, the parameter \e csa is set to point directly to the
 *      I/O Driver memory area containing the recorded CSAs. Since user tasks must not have the permission to write to
 *      the I/O Driver memory areas, any write access to the provided location will result in a trap.
 *
 * \param [out] csa       Address of the pointer that is set to the memory location of the stored CSAs.
 * \param [out] csaCount  Number of CSAs stored by the driver. [0 .. #IO_DRV_TRAP_CSA_MAX]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR  No trap record present (see #IoDrvTrapGet).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDrvTrapCsaGet(TtTrapExtCsaType **csa, uint8 *const csaCount);

/**
 * \tracehead{10847691, Specification} \sis
 * \brief Reads the Floating Point Unit (FPU) exception information of the recorded trap.
 *
 * The FPU exception information is only available for the trap #E_TT_TRAP_C4_T4_CAE. For any other trap, the driver
 * does not attempt to read the FPU exception information.
 *
 * It may happen that a #E_TT_TRAP_C4_T4_CAE trap has occurred but no FPU information could be stored by the I/O Driver.
 * This is indicated by the output parameter \e present.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism is used.
 *
 * \param [out] fpuInfo  Output buffer.
 * \param [out] present  Presence of \e fpuInfo:
 *                        - #TT_TRUE:  FPU information present, \e fpuInfo contains the retrieved data.
 *                        - #TT_FALSE: The trap record does not contain any FPU exception information and \e fpuInfo
 *                                     was not written.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR  No trap record present (see #IoDrvTrapGet).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The trap #E_TT_TRAP_C4_T4_CAE can also be triggered by other coprocessors. Only if the corresponding bits in
 *       \e fpuInfo are set the trap has been caused by the FPU.
 */
TtErrorType IoDrvTrapFpuInfoGet(TtTrapFpuInfoType *const fpuInfo, boolean *const present);

/**
 * \tracehead{10847693, Specification} \sis
 * \brief Clears the trap record.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  The function #IoDrvTasksInit has not been called yet.
 * \retval #TT_E_SEQUENCE_ERROR   No trap record present (see #IoDrvTrapGet).
 * \retval #TT_E_NOT_SUPPORTED    The function was called on a non-lockstep core.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note After the trap record has been cleared, no \e Get function can be used anymore; any \e Get function will
 *       return #TT_E_SEQUENCE_ERROR.
 */
TtErrorType IoDrvTrapInfoClear(void);

#ifdef __cplusplus
}
#endif

#endif /* IO_DRV_TRAP_H_FILE */
