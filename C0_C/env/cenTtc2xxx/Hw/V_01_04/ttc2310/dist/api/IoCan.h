// parasoft-begin-suppress MISRAC2012-DIR_4_4-a-4 "Using commented code to provide examples"
/**
 * \file IoCan.h
 *
 * \brief I/O Controller Area Network (CAN) subsystem.
 *
 * The I/O subsystem CAN handles the reception and transmission of classical CAN and CAN FD messages.
 *
 * Bus-Off Recovery
 * ================
 * \trace{9546667, Comment}
 * The status of a CAN interface must be monitored by the application software by calling #IoCanStatusGet. In case of a
 * bus-off condition, the application may trigger the recovery sequence by calling #IoCanBusOffRecovery.
 * \endtrace
 *
 * Configuration
 * =============
 * \trace{9546669, Comment}
 * Any configuration function, e.g., #IoCanOpModeSet or #IoCanRxFifoModeSet, forwards the required configuration to the
 * driver task even if the parameters did not change since the last call, i.e., even if the required function is already
 * set. This has the effect that the interface is reconfigured on each call with valid parameters.
 *
 * \note The configuration functions are not intended to be called periodically.
 *
 * \note Even though RX buffers can be configured as part of the node configuration via the function #IoCanInit, the RX
 *       buffer functions are currently \b not available via the I/O layer of the CAN subsystem.
 * \endtrace
 *
 * Handling message sizes using #TtCanMsgType
 * ==========================================
 * \trace{9546671, Comment}
 * The data field size of CAN messages is configured for each FIFO and the CAN message buffers during runtime using the
 * \e nodeCfg parameter of #IoCanInit. The actual size of CAN messages is thus unknown to the driver during compile
 * time. In order to support a single set of functions for CAN message operations using different sizes, the
 * #TtCanMsgType has been introduced for the following functions:
 * - #IoCanTxFifoWrite,
 * - #IoCanRxFifoRead, and
 * - #IoCanRxFifoReadOffset.
 *
 * To detect possible systematic errors during runtime, a dedicated parameter for the element size is required for
 * all functions using #TtCanMsgType: The actual message type passed for the parameter using #TtCanMsgType (e.g.,
 * #TtCanMsg64Type) must match the node configuration provided with #IoCanInit.
 *
 * E.g., if the FIFO is configured for a CAN data field size of 64 bytes, then the \e buffer used for the function
 * #IoCanRxFifoRead must actually be of type #TtCanMsg64Type (but is cast to #TtCanMsgType); the parameter
 * \e bufferElementSize must be set to \e sizeof(TtCanMsg64Type).
 *
 * This parameter is required to avoid unaligned access to application buffers. The driver internally checks whether the
 * provided message size matches the node configuration and returns #TT_E_INVALID_PARAMETER in case of errors.
 *
 * \note It is not allowed to actually allocate variables of type #TtCanMsgType, i.e., variables for CAN messages must
 *       use one of the "explicit" message types _TtCanMsg[size]Type_.
 * \endtrace
 *
 * Using the #IoCanRxFifoReadOffset function
 * =========================================
 * \trace{9546673, Comment}
 * The argument \e buffer of the function #IoCanRxFifoRead always must be aligned to the MPU boundary
 * #TT_MPU_DATA_ALIGN. Since the individual elements of a (one-dimensional) user buffer, e.g., _&userBuffer[4]_,
 * are not necessarily aligned to the MPU boundary (the CAN message datatypes do not contain padding bytes for the
 * required alignment since this would unnecessarily increase the memory consumption), for the function #IoCanRxFifoRead
 * it is always necessary to pass the start address of the user buffer, i.e., _&userBuffer[0]_ for the
 * parameter \e buffer.
 *
 * Applications may not process the entire user buffer before the next call to function #IoCanRxFifoRead. For such a
 * scenario the function #IoCanRxFifoReadOffset is used: The application still needs to provide the start address of the
 * user buffer to the driver, but it can specify the offset within the user buffer, starting from which the driver is
 * allowed to write new messages.
 * \endtrace
 *
 *
 * Load balancing
 * ==============
 * \trace{10972003, Comment}
 * \anchor io_can_load_balancing
 *
 * Dedicated I/O Driver tasks for handling the CAN interfaces must be initialized on each CPU core using the function
 * #IoCanTasksInit. Only if #IoCanTasksInit has been called on the executing core, a user task may call #IoCanInit to
 * initialize a CAN interface.
 *
 * Calling #IoCanInit assigns the given CAN interface to the I/O Driver tasks on the \b executing core, i.e., the
 * CAN communication of the given interface will be handled by the I/O Driver on the executing core. This helps to
 * distribute the load across the available CPU cores.
 *
 * In case it is not known which user tasks will initialize CAN interfaces, or if it is not known on which CPU core a
 * user task will be executed, then the function #IoCanTasksInit should be called on all available lockstep cores. This
 * allows to initialize a CAN interface on any core.
 *
 * \note The I/O Driver tasks for CAN operate in a synchronous manner, i.e., on request by the user task. Therefore,
 *       there is no performance penalty if an I/O Driver task for CAN exists on a core where no CAN interface is
 *       initialized. Only the required RAM areas (stack, etc.) of the CAN tasks are reserved.
 * \endtrace
 *
 *
 * Ownership
 * =========
 *
 * \trace{10281830, Specification} \sis
 * The I/O Controller Area Network (CAN) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 *
 * \note Ownership is not implemented since safe communication via CAN must be implemented on protocol level.
 * \endtrace
 *
 *
 * \trace{7955870, Specification} \process
 * \e IoCan is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */
// parasoft-end-suppress MISRAC2012-DIR_4_4-a-4

#ifndef IO_CAN_H_FILE
#define IO_CAN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtCan.h"
#include "TtError.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10972262, Comment}
 * \brief Macro for creating a CAN message buffer with the required byte alignment.
 *
 * For the CAN read operations, the message buffers must always must be aligned to the MPU boundary #TT_MPU_DATA_ALIGN.
 * Otherwise, the operation returns an error. This is a helper macro to simplify declaration of message buffers.
 *
 * \note Since the CAN message datatypes do not contain any padding bytes to ensure the required alignment, the
 *       individual messages of a message buffer, e.g., \e &msgBuffer[4], are not necessarily aligned to the MPU
 *       boundary. Thus, it is always necessary to pass the start address of the message buffer, e.g., \e &msgBuffer[0]
 *       for the parameter \e buffer of the CAN read functions.
 */
#define IO_CAN_DECLARE_BUFFER(name, basetype, size) basetype name[(size)] __attribute__((aligned(TT_MPU_DATA_ALIGN)))

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5766607, Specification} \sis
 * \brief Sets up the CAN driver tasks on the corresponding core with the given task priority.
 *
 * This function creates and initializes the CAN driver tasks on the executing core and hence must be called in the
 * context of the initialization task.
 *
 * \param [in] prioSync  Priority of the synchronous CAN driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  CAN driver tasks have been initialized already on the executing core.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 * \retval #TT_E_NOT_SUPPORTED        The function was called on a non-lockstep core.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the passed task priority is invalid, i.e., outside of the range
 * [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX].
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention This function must be called in the context of the initialization task. Calling this function outside of
 *            any task is not allowed, doing so will always lead to a trap.
 */
TtErrorType IoCanTasksInit(uint32 prioSync);

/**
 * \tracehead{5766619, Specification} \sis
 * \brief Configures memory and baud rates for the given CAN interface.
 *
 * This function initializes the given CAN interface and assigns it to the CAN driver tasks on the executing core.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the synchronous CAN task.
 *
 * \param [in] ifc         Interface, one of \ref tt_can_interfaces
 * \param [in] nodeCfg     Memory configuration, see #TtCanNodeCfgType.
 * \param [in] baudrate    Predefined or custom bit timing parameters for classical CAN and the CAN FD arbitration
 *                         phase, see #TtCanBaudrateType.
 * \param [in] baudrateFd  Predefined or custom bit timing parameters for the CAN FD data phase, see #TtCanBaudrateType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Interface has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      The driver has not been initialized yet.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_NOT_INITIALIZED if the CAN driver tasks have not been initialized on the executing core.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function #IoCanTasksInit must be called on the executing core prior to a call to this function. Refer to
 *       \ref io_can_load_balancing "load balancing" for more details.
 *
 * \note For CAN FD, the bit timings for the arbitration phase \b and the data phase must be configured. Please read
 *       the \ref tt_can_fd_hints "additional recommendations for CAN FD".
 */
TtErrorType IoCanInit(
    TtCanIfcType ifc,
    TtCanNodeCfgType const *const nodeCfg,
    TtCanBaudrateType const *const baudrate,
    TtCanBaudrateType const *const baudrateFd);

/**
 * \tracehead{5766609, Specification} \sis
 * \brief Sets the baud rate of the given CAN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc         Interface, one of \ref tt_can_interfaces
 * \param [in] baudrate    Predefined or custom bit timing parameters for classical CAN and the CAN FD arbitration
 *                         phase, see #TtCanBaudrateType.
 * \param [in] baudrateFd  Predefined or custom bit timing parameters for the CAN FD data phase, see #TtCanBaudrateType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For CAN FD, the bit timings for the arbitration phase \b and the data phase must be configured. Please read
 *       the \ref tt_can_fd_hints "additional recommendations for CAN FD".
 */
TtErrorType IoCanBaudrateSet(
    TtCanIfcType ifc, TtCanBaudrateType const *const baudrate, TtCanBaudrateType const *const baudrateFd);

/**
 * \tracehead{6497954, Specification} \sis
 * \brief Sets the operation mode of the given CAN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc   Interface, one of \ref tt_can_interfaces
 * \param [in] mode  Operation mode, see #TtCanOpModeType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanOpModeSet(TtCanIfcType ifc, TtCanOpModeType mode);

/**
 * \tracehead{6497956, Specification} \sis
 * \brief Sets the operation mode of the given \b receive FIFO for the given CAN interface.
 *
 * This function sets the RX FIFO mode to control the behavior of the receive FIFO upon the reception of new messages
 * when the FIFO is full.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc     Interface, one of \ref tt_can_interfaces
 * \param [in] fifoId  RX FIFO ID, one of \ref tt_can_rx_fifo_ids
 * \param [in] mode    RX FIFO mode, see #TtCanRxFifoModeType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanRxFifoModeSet(TtCanIfcType ifc, uint8 fifoId, TtCanRxFifoModeType mode);

/**
 * \tracehead{6497959, Specification} \sis
 * \brief Sets the operation mode of the \b transmit FIFO for the given CAN interface.
 *
 * This function sets the TX FIFO mode to control the order in which CAN messages are sent in case the TX FIFO holds
 * multiple CAN messages.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc   Interface, one of \ref tt_can_interfaces
 * \param [in] mode  TX FIFO mode, see #TtCanTxFifoModeType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanTxFifoModeSet(TtCanIfcType ifc, TtCanTxFifoModeType mode);

/**
 * \tracehead{6497961, Specification} \sis
 * \brief Configures a FIFO filter with \b standard CAN IDs for the given CAN interface.
 *
 * This function sets up and activates the standard CAN ID filter with ID \e filterCfg.filterId for the given CAN
 * interface \e ifc. Accepted CAN messages are stored in the receive FIFO given by \e filterCfg.fifoId. However, this
 * function does not check whether the given filter \e filterCfg.filterId has already been configured previously. Any
 * existing filter configuration gets overwritten with the new filter configuration.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc        Interface, one of \ref tt_can_interfaces
 * \param [in] filterCfg  Filter configuration, see #TtCanFifoFilterCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note In order to deactivate a standard CAN ID filter, use the function #IoCanFilterStdDisable.
 */
TtErrorType IoCanFilterStdRxFifoCfg(TtCanIfcType ifc, TtCanFifoFilterCfgType const *const filterCfg);

/**
 * \tracehead{6497963, Specification} \sis
 * \brief Configures a FIFO filter with \b extended CAN IDs for the given CAN interface.
 *
 * This function sets up and activates the extended CAN ID filter with ID \e filterCfg.filterId for the given CAN
 * interface \e ifc. Accepted CAN messages are stored in the receive FIFO given by \e filterCfg.fifoId. However, this
 * function does not check whether the given filter \e filterCfg.filterId has already been configured previously. Any
 * existing filter configuration gets overwritten with the new filter configuration.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc        Interface, one of \ref tt_can_interfaces
 * \param [in] filterCfg  Filter configuration, see #TtCanFifoFilterCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note In order to deactivate an extended CAN ID filter, use the function #IoCanFilterExtDisable.
 */
TtErrorType IoCanFilterExtRxFifoCfg(TtCanIfcType ifc, TtCanFifoFilterCfgType const *const filterCfg);

/**
 * \tracehead{6497965, Specification} \sis
 * \brief Deactivates the given filter with \b standard CAN IDs.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc       Interface, one of \ref tt_can_interfaces
 * \param [in] filterId  Filter ID in the range [0, MAX - 1], where MAX depends on the memory configuration
 *                       in #TtCanNodeCfgType passed to #IoCanInit. _MAX <=_ #TT_CAN_FILTER_STD_MAX always holds.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function also returns #TT_E_OK if the given filter \e filterId has not been activated.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanFilterStdDisable(TtCanIfcType ifc, uint8 filterId);

/**
 * \tracehead{6497967, Specification} \sis
 * \brief Deactivates the given filter with \b extended CAN IDs.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc       Interface, one of \ref tt_can_interfaces
 * \param [in] filterId  Filter ID in the range [0, MAX - 1], where MAX depends on the memory configuration
 *                       in #TtCanNodeCfgType passed to #IoCanInit. _MAX <=_ #TT_CAN_FILTER_EXT_MAX always holds.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function also returns #TT_E_OK if the given filter \e filterId has not been activated.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanFilterExtDisable(TtCanIfcType ifc, uint8 filterId);

/**
 * \tracehead{5766615, Specification} \sis
 * \brief Reads CAN messages from the given receive FIFO of the given CAN interface.
 *
 * This function reads up to \e bufferElementCount messages from the receive FIFO \e fifoId into the provided \e buffer.
 * The actual number of messages that has been written to the buffer is provided by the parameter \e bufferFillLevel.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in]  ifc                 Interface, one of \ref tt_can_interfaces
 * \param [in]  fifoId              RX FIFO ID, one of \ref tt_can_rx_fifo_ids
 * \param [out] buffer              Pointer to the \b aligned message \e buffer.
 * \param [in]  bufferElementCount  Maximum number of CAN messages to read.
 * \param [in]  bufferElementSize   Size of a single CAN message in the message \e buffer.
 * \param [out] bufferFillLevel     Number of CAN messages that have been read from the RX FIFO.
 * \param [out] msgLost             #TT_TRUE in case messages have been lost, otherwise #TT_FALSE. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * For performance reasons, the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e bufferElementCount is _0_. No operation will be requested for an element count of _0_.
 *
 * This function also returns #TT_E_INVALID_PARAMETER if the message size \e bufferElementSize does not match the node
 * configuration passed to #IoCanInit.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For correct message buffer alignment, see #IO_CAN_DECLARE_BUFFER.
 *
 * \note Applications may not process the entire message buffer before the next call to this function. In this case,
 *       the function #IoCanRxFifoReadOffset can be used.
 *
 * \note A CAN message is considered lost if the RX FIFO has been full upon message reception and a message has been
 *       dropped. The \e msgLost flag is interpreted according to the configured RX FIFO mode (see #IoCanRxFifoModeSet):
 *       - In RX FIFO mode #E_TT_CAN_RX_FIFO_MODE_BLOCKING, any new message is immediately dropped if the RX FIFO is
 *         full when the message arrives. The flag is set to #TT_TRUE upon the first dropped message since the last call
 *         to this function. Thus, \e msgLost indicates that *most recently* received messages have been dropped.
 *       - In RX FIFO mode #E_TT_CAN_RX_FIFO_MODE_OVERWRITE, the oldest message of the RX FIFO is overwritten if the
 *         RX FIFO is full when a new message arrives. Thus, \e msgLost means that since the last call to this function
 *         \b old messages have been overwritten and are thus lost. The most recent messages are still available in the
 *         RX FIFO.
 *
 * \attention An incoming CAN message is only stored in an RX FIFO if the message's CAN ID matches at least one active
 *            CAN ID filter. Thus, at least one filter must be active for each CAN interface. Refer to the functions
 *            #IoCanFilterStdRxFifoCfg and #IoCanFilterExtRxFifoCfg for activating CAN ID filters.
 */
// parasoft-begin-suppress METRICS-15-3 "FifoRead has more parameters than usually allowed"
TtErrorType IoCanRxFifoRead(
    TtCanIfcType ifc,
    uint8 fifoId,
    TtCanMsgType *const buffer,
    uint8 bufferElementCount,
    uint8 bufferElementSize,
    uint8 *const bufferFillLevel,
    boolean *const msgLost);
// parasoft-end-suppress METRICS-15-3

/**
 * \tracehead{7955872, Specification} \sis
 * \brief Reads the CAN messages from the given receive FIFO of the given CAN interface to the \e offset of the provided
 *        message buffer.
 *
 * This function performs the same actions as #IoCanRxFifoRead, but writes received CAN messages to the provided message
 * \e buffer starting with the specified \e offset. The number of free CAN messages in the message \e buffer is
 * calculated based on the \e offset and the size of the message \e buffer, i.e., the total number of CAN messages
 * \e bufferElementCount that can be stored in the message \e buffer.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in]  ifc                 Interface, one of \ref tt_can_interfaces
 * \param [in]  fifoId              RX FIFO ID, one of \ref tt_can_rx_fifo_ids
 * \param [out] buffer              Pointer to the \b aligned message \e buffer.
 * \param [in]  offset              Offset in number of CAN messages at which \e buffer is written.
 * \param [in]  bufferElementCount  Size of the message \e buffer.
 * \param [in]  bufferElementSize   Size of a single CAN message in the message \e buffer.
 * \param [out] bufferFillLevel     Number of CAN messages that have been read from the RX FIFO.
 * \param [out] msgLost             #TT_TRUE in case messages have been lost, otherwise #TT_FALSE.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * For performance reasons, the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e bufferElementCount is _0_. No operation will be requested for an element count of _0_.
 *
 * This function also returns #TT_E_INVALID_PARAMETER if the message size \e bufferElementSize does not match the node
 * configuration passed to #IoCanInit.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention In contrast to function #IoCanRxFifoRead, the parameter \e bufferElementCount must be set to the size of
 *            the provided message \e buffer as passed to #IO_CAN_DECLARE_BUFFER. It must \b not be set to the number of
 *            \e free messages after the specified \e offset.
 */
// parasoft-begin-suppress METRICS-15-3 "FifoRead has more parameters than usually allowed"
TtErrorType IoCanRxFifoReadOffset(
    TtCanIfcType ifc,
    uint8 fifoId,
    TtCanMsgType *const buffer,
    uint8 offset,
    uint8 bufferElementCount,
    uint8 bufferElementSize,
    uint8 *const bufferFillLevel,
    boolean *const msgLost);
// parasoft-end-suppress METRICS-15-3

/**
 * \tracehead{6497970, Specification} \sis
 * \brief Flushes the given receive FIFO of the given CAN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc     Interface, one of \ref tt_can_interfaces
 * \param [in] fifoId  RX FIFO ID, one of \ref tt_can_rx_fifo_ids
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function also returns #TT_E_OK if the given receive FIFO \e fifoId is not used.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanRxFifoFlush(TtCanIfcType ifc, uint8 fifoId);

/**
 * \tracehead{5766617, Specification} \sis
 * \brief Writes CAN messages to the transmit FIFO of the given CAN interface.
 *
 * Starting with index _0_, this function writes at most \e bufferElementCount messages from the given message \e buffer
 * to the TX FIFO of the given CAN interface \e ifc. Parameter \e elementsAdded indicates the actual number of messages
 * that have been written to the TX FIFO. If \e elementsAdded is less than \e bufferElementCount, the messages starting
 * at index \e elementsAdded of the message \e buffer have \b not been written to the TX FIFO.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in]  ifc                 Interface, one of \ref tt_can_interfaces
 * \param [in]  buffer              Array of CAN messages to be written, the address must be \b aligned.
 * \param [in]  bufferElementCount  Number of CAN messages to be written.
 * \param [in]  bufferElementSize   Size of a single element in \e buffer.
 * \param [out] elementsAdded       Number of CAN messages written to the TX FIFO.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function also returns #TT_E_OK if the given CAN interface is either in operation mode
 * #E_TT_CAN_OP_MODE_RESTRICTED or #E_TT_CAN_OP_MODE_LISTEN_ONLY. However, the CAN messages won't be sent until the
 * CAN interface's operation mode is set to #E_TT_CAN_OP_MODE_NORMAL.
 *
 * If the message size \e bufferElementSize does not match the node configuration passed to #IoCanInit,
 * this function returns #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanTxFifoWrite(
    TtCanIfcType ifc,
    TtCanMsgType const *const buffer,
    uint8 bufferElementCount,
    uint8 bufferElementSize,
    uint8 *const elementsAdded);

/**
 * \tracehead{6497972, Specification} \sis
 * \brief Flushes the transmit FIFO of the given CAN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_can_interfaces
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanTxFifoFlush(TtCanIfcType ifc);

/**
 * \tracehead{6497975, Specification} \sis
 * \brief Reads the status of the transmit FIFO of the given CAN interface.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK
 *            TX FIFO is empty, all messages have been sent and acknowledged on the CAN bus.
 *      - #TT_S_CAN_BUSY
 *            TX FIFO holds messages that have not been sent yet.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in]  ifc        Interface, one of \ref tt_can_interfaces
 * \param [out] freeLevel  Number of free elements in the TX FIFO.
 * \param [out] status     TX FIFO status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanTxFifoStatusGet(TtCanIfcType ifc, uint8 *const freeLevel, TtStatusType *const status);

/**
 * \tracehead{6497977, Specification} \sis
 * \brief Reads the status of the given CAN interface.
 *
 * This function retrieves the status information of the given CAN interface directly from the peripheral. Hence, this
 * function uses OS mechanisms in contrast to status functions of other subsystems.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK
 *            Everything OK, the CAN interface is in error active state.
 *      - #TT_S_CAN_ERROR_WARNING
 *            The CAN interface is in error active state, at least one error counter has reached 96.
 *      - #TT_S_CAN_ERROR_PASSIVE
 *            The CAN interface is in error passive state.
 *      - #TT_S_CAN_BUS_OFF
 *            The CAN interface is in bus-off state, bus-off recovery may be requested (see #IoCanBusOffRecovery).
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in]  ifc           Interface, one of \ref tt_can_interfaces
 * \param [out] rxErrCounter  Receive error counter.
 * \param [out] txErrCounter  Transmit error counter.
 * \param [out] status        CAN status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoCanStatusGet(
    TtCanIfcType ifc, uint8 *const rxErrCounter, uint8 *const txErrCounter, TtStatusType *const status);

/**
 * \tracehead{6497979, Specification} \sis
 * \brief Initiates the bus-off recovery sequence for the given CAN interface.
 *
 * This function retrieves the state of the CAN interface from the synchronous CAN task and only triggers the bus-off
 * recovery if the interface is in bus-off state.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous CAN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_can_interfaces
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes, for different values of _ifc_]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Since this function uses OS mechanisms to retrieve the state of the CAN interface from the synchronous CAN
 *       driver task, it is recommended to only call this function if the status of the CAN interface is
 *       #TT_S_CAN_BUS_OFF.
 */
TtErrorType IoCanBusOffRecovery(TtCanIfcType ifc);

#ifdef __cplusplus
}
#endif

#endif /* IO_CAN_H_FILE */
