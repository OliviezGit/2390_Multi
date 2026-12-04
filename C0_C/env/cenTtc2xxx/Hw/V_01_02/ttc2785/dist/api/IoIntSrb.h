/**
 * \file IoIntSrb.h
 *
 * \brief Service Request Broadcast (SRB) handling.
 *
 *
 * Distribution of events among different cores
 * ============================================
 *
 * Distributing the events is done via handlers (interrupts). The following procedure must be implemented for
 * such events:
 *
 * - For the corresponding event an interrupt must be registered, which uses #IoIntSrbIrqHandleBroadcast as handler.
 * - On each core, activate the \e GPSRxn software interrupts, where \e n is the _core index + 1_.
 *   The \e x in \e GPSRxn stands for the event, each event uses its own General Purpose Group (GPR)
 * - Assign the handler function #IoIntSrbIrqHandle to the corresponding \e GPSRxn.
 *
 * The implementation of this subsystem then produces the following:
 * - The handler function #IoIntSrbIrqHandleBroadcast sets the trigger in the Service Request Broadcast \e SRBx for
 *   all cores which have a registered task.
 * - This in turn triggers the #IoIntSrbIrqHandle on the corresponding core.
 * - Within the #IoIntSrbIrqHandle function, this subsystem uses \e PxTaskSignalEvents_Hnd to notify the
 *   corresponding task.
 *
 * \note For all \e GPSRxn, _n=0_ is reserved by the operating system, which is why _core index + 1_ must be used.
 *
 * \note This scaffolding using Service Request Broadcasts must be used since it is not possible to call the function
 *       \e PxTaskSignalEvents_Hnd for a task that is running on a different core.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10500756, Specification} \sis
 * The Service Request Broadcast (SRB) subsystem is an internal subsystem and does therefore not implement
 * \ref io_drv_docs_owner "ownership" checks.
 * \endtrace
 *
 *
 * \trace{9711986, Specification} \process
 * \e IoIntSrb is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_INT_SRB_H_FILE
#define IO_INT_SRB_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "HalIrq.h"
#include "TtBspCfg.h"

#include "pxdef.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{9711988, Comment}
 * \brief Event type.
 */
typedef uint8 IoIntSrbEvtType;

/**
 * \tracehead{9711990, Comment}
 * \brief Service Request Broadcast (SRB) identifier type.
 */
typedef uint8 IoIntSrbType;

/**
 * \tracehead{9711992, Comment}
 * \name Macros for argument handling of generic distribution handlers.
 *
 * These macros are used to compose the arguments passed to the #IoIntSrbIrqHandleBroadcast handler for the
 * corresponding broadcast group. The macro #IO_INT_SRB_BROADCAST_PACK packs the source event \e _evt and the Service
 * Request Broadcast number \e _srb.
 *
 * The implementation of #IoIntSrbIrqHandleBroadcast unpacks these arguments using the corresponding \e _UNPACK macros.
 * \{ */
#define IO_INT_SRB_BROADCAST_PACK(_evt, _srb) ((((_evt) & (0xFFU)) << 8) | (((_srb) &0xFFU) << 0))
#define IO_INT_SRB_BROADCAST_UNPACK_EVT(_arg) (((_arg) & (0xFF00U)) >> 8)
#define IO_INT_SRB_BROADCAST_UNPACK_SRB(_arg) (((_arg) & (0x00FFU)) >> 0)
/** \} */

/**
 * \tracehead{9711994, Comment}
 * \name Macros for creating SRB trigger values.
 *
 * The SRB register contains trigger lines to 8 GPSRs. Service request 0 is used by PXROS. For distributing the
 * event to all cores, the service requests starting at 1 are used. Thus, the mask for the SRB register is created
 * by enabling the trigger line the corresponding core shifted up by one (for the reserved event).
 *
 *   - #IO_INT_SRB_MASK_CORE_IDX is used to create a mask for a single core with index \e _idx.
 *   - #IO_INT_SRB_MASK_CORE_ALL is used to enable the mask for all available cores.
 *
 * \attention The parameter \e _idx and #TT_BSP_NUMBER_OF_CORES must be greater than _0_.
 *
 * \{ */
#define IO_INT_SRB_MASK_CORE_IDX(_idx) ((1UL << ((_idx) + 1U)) & (HAL_IRQ_INT_SRB_MASK))
#define IO_INT_SRB_MASK_CORE_ALL       ((((1UL << (TT_BSP_NUMBER_OF_CORES)) - 1U) << 1U) & (HAL_IRQ_INT_SRB_MASK))
/** \} */

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{9711996, Specification} \sis
 * \brief Initializes the \e IoIntSrb event subsystem.
 *
 * This function must be called before any other function of this subsystem.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK      Everything OK.
 * \retval #TT_E_NOT_OK  Software error.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoIntSrbInit(void);

/**
 * \tracehead{9711998, Specification} \sis
 * \brief Registers the calling task for the given source event.
 *
 * On each core it is possible to register a \b single task to receive an event notification each time a source
 * event occurs, i.e.:
 *
 * On each core and for each source event \e srcEvt exactly one task can call this function to receive a notification
 * with the configured value \e dstEvt each time the event \e srcEvt occurs.
 *
 * It is only possible to register **one task for each event and CPU core**. It is thus possible to register two
 * different tasks for the same event if they run on different cores.
 *
 * \param [in] taskId   Task to register.
 * \param [in] coreIdx  Core index of \e taskId, range [0 .. #TT_BSP_NUMBER_OF_CORES - 1].
 * \param [in] srcEvt   Source event.
 * \param [in] dstEvt   Event mask to use for the destination event.

 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED      #IoIntSrbInit has not been called yet.
 * \retval #TT_E_ALREADY_INITIALIZED  A task has already been registered for the given \e srcEvt on this core.
 *
 * \remark Re-entrant: [yes, for different values of _srcEvt_]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention The task \e taskId \b must run on the specified core with index \e coreIdx. If the specified task does
 *            not run on the core with index \e coreIdx, the notification is lost.
 */
TtErrorType IoIntSrbRegister(PxTask_t taskId, uint8 coreIdx, IoIntSrbEvtType srcEvt, PxEvents_t dstEvt);

/**
 * \tracehead{9712000, Specification} \sis
 * \brief Triggers an SRB for all cores for which a task has been registered.
 *
 * This function is used if an SRB event is triggered from within a task, whereas the handler
 * #IoIntSrbIrqHandleBroadcast is used for interrupt handlers.
 *
 * This function does \b not verify that the \e srcEvt and \e srb parameters match. The parameter \e srcEvt is used
 * to determine for which core to trigger the given \e srb (based on the tasks that have been registered using
 * the function #IoIntSrbRegister).
 *
 * \param [in] srcEvt  Source event.
 * \param [in] srb     Broadcast event to use for the given \e srcEvt.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED      #IoIntSrbInit has not been called yet.
 * \retval #TT_E_ALREADY_INITIALIZED  A task has already been registered for the given \e srcEvt on this core.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [supervisor-mode]
 *
 * \note This function performs parameter checks for data that is only used internally by the I/O Driver, i.e., none
 *       of the parameters of this function are received from a user task. Separate error codes are used but must
 *       be mapped to #TT_E_NOT_OK for internal use, if evaluated.
 */
TtErrorType IoIntSrbBroadcast(IoIntSrbEvtType srcEvt, IoIntSrbType srb);

/**
 * \tracehead{9712002, Specification} \sis
 * \brief Checks if the given source event is active on the provided core.
 *
 * \param [in]  srcEvt    Source event.
 * \param [in]  coreIdx   Core index of for which to check the \e srcEvt, range [0 .. #TT_BSP_NUMBER_OF_CORES - 1].
 * \param [out] isActive  Set to #TT_TRUE if the event is active on the core, otherwise set to #TT_FALSE.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    #IoIntSrbInit has not been called yet.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoIntSrbActiveGet(IoIntSrbEvtType srcEvt, uint8 coreIdx, boolean *const isActive);

/**
 * \tracehead{9712004, Specification} \sis
 * \brief Activates the source event on the provided core.
 *
 * This function activates the trigger for a source event of the given core \e without a registered task. Thus, if
 * #IoIntSrbBroadcast is called for an event that has been activated using this function, the SRB is triggered even
 * if no task has been registered for the given event.
 *
 * \param [in] srcEvt   Source event.
 * \param [in] coreIdx  Core index of for which to check the \e srcEvt, range [0 .. #TT_BSP_NUMBER_OF_CORES - 1].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    #IoIntSrbInit has not been called yet.
 *
 * \remark Re-entrant: [yes, for different values of _srcEvt_ and _coreIdx_]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoIntSrbActiveSet(IoIntSrbEvtType srcEvt, uint8 coreIdx);

/***********************************************************************************************************************
 * Interrupt handlers
 **********************************************************************************************************************/

/**
 * \tracehead{9712006, Specification} \sis
 * \brief Handler for triggering an SRB.
 *
 * The parameter \e arg expects to use #IO_INT_SRB_BROADCAST_PACK to pack the corresponding SRB and source event,
 * configured in the interrupt router in the configuration part of \e CddEcu.
 *
 * The GPSR is expected to use #IoIntSrbIrqHandle as event handler.
 *
 * The source event and SRB are unpacked from \e arg using #IO_INT_SRB_BROADCAST_UNPACK_EVT and
 * #IO_INT_SRB_BROADCAST_UNPACK_SRB respectively; the function calls #HalIrqSrbSet to trigger the registered SRB.
 *
 * \param [in] arg  Packed SRB + source event, using #IO_INT_SRB_BROADCAST_PACK.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [supervisor-mode]
 *
 * \note This is a generic implementation of a handler function for all source events that have no associated tasks and
 *       thus use SRBs and GPSRs to trigger interrupts on each core, which in turn can use PXROS functions to signal the
 *       events to the tasks.
 */
void IoIntSrbIrqHandleBroadcast(PxArg_t arg);

/**
 * \tracehead{9712008, Specification} \sis
 * \brief Handler for signaling source events using GPSRs.
 *
 * The SRB is unpacked from \e arg using #IO_INT_SRB_BROADCAST_UNPACK_SRB; the event for the registered task on the
 * executing core is then signaled using \e PxTaskSignalEvents_Hnd.
 *
 * \param [in] arg  \ref io_drv_evt
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-1-mode]
 *
 * \note This is a generic implementation of a handler function that needs to be assigned to the GPSR of the correct
 *       group. The argument \e arg is set to the SRB that should be signaled. This function determines the
 *       executing core internally and thus knows which driver tasks to signal.
 */
void IoIntSrbIrqHandle(PxArg_t arg);

#ifdef __cplusplus
}
#endif

#endif /* IO_INT_SRB_H_FILE */