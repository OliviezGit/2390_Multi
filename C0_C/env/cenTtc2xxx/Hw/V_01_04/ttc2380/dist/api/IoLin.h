/**
 * \file IoLin.h
 *
 * \brief I/O Local Interconnect Network (LIN) subsystem.
 *
 * \trace{9828378, Comment}
 * The I/O LIN subsystem provides LIN master functionality in compliance with LIN Specification Package Revision 2.2A.
 *
 * The LIN interfaces are handled by a single set of driver tasks:
 * - The synchronous task is responsible for accepting or rejecting new operations.
 * - The asynchronous task is executing any accepted operation.
 *
 * It is therefore not possible to process the data of two separate LIN interfaces concurrently. Refer to
 * #IoLinStatusGet for additional remarks regarding concurrency.
 * \endtrace
 *
 * Using the \e ReadOffset functions
 * =================================
 *
 * The functions #IoLinHeaderWriteResponseRead and #IoLinResponseRead (and their corresponding \e Wait functions) only
 * accept variables for their parameter \e msg which are aligned to the MPU boundary #TT_MPU_DATA_ALIGN.
 *
 * For applications that store LIN messages in a one-dimensional buffer of type #TtLinMsgType, dedicated \e ReadOffset
 * functions are available, e.g., #IoLinResponseReadOffset: Since the elements of a (one-dimensional) user buffer are
 * not necessarily aligned to the MPU boundary, passing the reference to an element within such a buffer, e.g.,
 * _&userBuffer[4]_, is not allowed (the #TtLinMsgType does not contain padding bytes for the required alignment since
 * this would unnecessarily increase the memory consumption).
 *
 * For such a scenario, the \e ReadOffset functions must be used: The application still needs to provide the aligned
 * start address of the user buffer to the driver, but it can specify the offset within the user buffer, starting from
 * which the driver is allowed to write a new message.
 *
 * \note For the sake of simplicity, the \e ReadOffset functions are not mentioned separately in the documentation of
 *       other functions. The \e ReadOffset functions can be used just like their corresponding \e normal counterpart.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10318927, Specification} \sis
 * The I/O Local Interconnect Network (LIN) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 *
 * \note Ownership is not implemented since safe communication via LIN must be implemented on protocol level.
 * \endtrace
 *
 *
 * \trace{7955913, Specification} \process
 * \e IoLin is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_LIN_H_FILE
#define IO_LIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtLin.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5215207, Specification} \sis
 * \brief Sets up the LIN driver tasks with the given task priorities.
 *
 * This function creates and initializes the LIN driver tasks and hence must be called in the context of the
 * initialization task.
 *
 * \param [in] prioSync   Priority of the synchronous LIN driver task.
 * \param [in] prioAsync  Priority of the asynchronous LIN driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  LIN driver tasks have been initialized already.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 * \retval #TT_E_NOT_SUPPORTED        The function was called on a non-lockstep core.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if at least one of the passed task priorities is invalid, i.e., outside
 * of the range [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX].
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention This function must be called in the context of the initialization task. Calling this function outside of
 *            any task is not allowed, doing so will always lead to a trap.
 */
TtErrorType IoLinTasksInit(uint32 prioSync, uint32 prioAsync);

/**
 * \tracehead{7173151, Specification} \sis
 * \brief Initializes the given LIN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the synchronous LIN task.
 *
 * \param [in] ifc       Interface, one of \ref tt_lin_interfaces
 * \param [in] baudrate  Predefined or custom bit timing parameters up to #TT_LIN_TRCV_MAX_SPEED, see
 *                       \ref tt_lin_baudrates
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Interface has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      The driver has not been initialized yet.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR       The driver is busy processing a request for \e ifc.
 *
 * \remark Re-entrant: [yes, for different values of _ifc_]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLinInit(TtLinIfcType ifc, TtLinBaudrateType const *const baudrate);

/**
 * \tracehead{6476790, Specification} \sis
 * \brief Deinitializes the given LIN interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      deinitialization has been completed by the synchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing a request for \e ifc.
 *
 * \remark Re-entrant: [yes, for different values of _ifc_]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLinDeInit(TtLinIfcType ifc);

/**
 * \tracehead{5329732, Specification} \sis
 * \brief Sets the baudrate for the given interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous LIN task.
 *
 * \param [in] ifc       Interface, one of \ref tt_lin_interfaces
 * \param [in] baudrate  Predefined or custom bit timing parameters up to #TT_LIN_TRCV_MAX_SPEED, see
 *                       \ref tt_lin_baudrates
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing a request for \e ifc.
 *
 * \remark Re-entrant: [yes, for different values of _ifc_]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLinBaudrateSet(TtLinIfcType ifc, TtLinBaudrateType const *const baudrate);

/**
 * \tracehead{5215209, Specification} \sis
 * \brief Sends a LIN wakeup signal.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces

 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLinWakeupWrite(TtLinIfcType ifc);

/**
 * \tracehead{6476794, Specification} \sis
 * \brief Sends a LIN wakeup signal and waits until the transmission is complete.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces

 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Even though this function waits for the completion of the operation its return value does **not** provide any
 *       information about the result of the execution. The function #IoLinStatusGet must be used to determine the
 *       result of the operation.
 */
TtErrorType IoLinWakeupWriteWait(TtLinIfcType ifc);

/**
 * \tracehead{5215211, Specification} \sis
 * \brief Sends a LIN header.
 *
 * This function only sends a LIN header with the provided LIN header ID without initiating a response-wait sequence. In
 * case a response is expected by a different LIN node, either function #IoLinHeaderWriteResponseRead or
 * #IoLinHeaderWriteResponseReadWait must be used.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces
 * \param [in] id   LIN header ID [0, #TT_LIN_ID_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 */
TtErrorType IoLinHeaderWrite(TtLinIfcType ifc, uint8 id);

/**
 * \tracehead{6476796, Specification} \sis
 * \brief Sends a LIN header and waits until the transmission is complete.
 *
 * This is the synchronous implementation of the function #IoLinHeaderWrite, refer to the documentation of the function
 * #IoLinHeaderWrite for details.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the asynchronous LIN task.
 *
 * \param [in] ifc   Interface, one of \ref tt_lin_interfaces
 * \param [in] id    LIN header ID [0, #TT_LIN_ID_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Even though this function waits for the completion of the operation its return value does **not** provide any
 *       information about the result of the result. The function #IoLinStatusGet must be used to determine the
 *       result of the operation.
 */
TtErrorType IoLinHeaderWriteWait(TtLinIfcType ifc, uint8 id);

/**
 * \tracehead{5215213, Specification} \sis
 * \brief Sends a LIN header and response.
 *
 * This function sends a complete LIN frame consisting of a LIN header *and a response*. This function can therefore be
 * used to send data to LIN nodes, no response is expected by any other LIN node.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces
 * \param [in] msg  Message parameters.
 *                  - \e id:       LIN header ID [0, #TT_LIN_ID_MAX].
 *                  - \e data:     Data to be sent.
 *                  - \e dataLen:  Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                  - \e checksum: Checksum type, #E_TT_LIN_CHECKSUM_CLASSIC or #E_TT_LIN_CHECKSUM_ENHANCED.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 */
TtErrorType IoLinHeaderAndResponseWrite(TtLinIfcType ifc, TtLinMsgType const *const msg);

/**
 * \tracehead{6476798, Specification} \sis
 * \brief Sends a LIN header and response and waits until the transmission is complete.
 *
 * This is the synchronous implementation of the function #IoLinHeaderAndResponseWrite, refer to the documentation of
 * the function #IoLinHeaderAndResponseWrite for details.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces
 * \param [in] msg  Message parameters.
 *                  - \e id:       LIN header ID [0, #TT_LIN_ID_MAX].
 *                  - \e data:     Data to be sent.
 *                  - \e dataLen:  Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                  - \e checksum: Checksum type, #E_TT_LIN_CHECKSUM_CLASSIC or #E_TT_LIN_CHECKSUM_ENHANCED.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Even though this function waits for the completion of the operation its return value does **not** provide any
 *       information about the result of the result. The function #IoLinStatusGet must be used to determine the
 *       result of the operation.
 */
TtErrorType IoLinHeaderAndResponseWriteWait(TtLinIfcType ifc, TtLinMsgType const *const msg);

/**
 * \tracehead{5215215, Specification} \sis
 * \brief Sends a LIN header requesting a response.
 *
 * This function sends a LIN header and initiates the response wait sequence. Once the LIN status is
 * #TT_S_LIN_RESPONSE_READY the response data can be retrieved via the function #IoLinResponseRead.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the asynchronous LIN task.
 *
 * \param [in] ifc  Interface, one of \ref tt_lin_interfaces
 * \param [in] msg  Message parameters.
 *                  - \e id:       LIN header ID [0, #TT_LIN_ID_MAX].
 *                  - \e rxLen:    Length of response in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                  - \e checksum: Checksum type, #E_TT_LIN_CHECKSUM_CLASSIC or #E_TT_LIN_CHECKSUM_ENHANCED.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 */
TtErrorType IoLinHeaderWriteResponseRead(TtLinIfcType ifc, TtLinMsgType const *const msg);

/**
 * \tracehead{5215217, Specification} \sis
 * \brief Reads the LIN response.
 *
 * If the LIN status is #TT_S_LIN_RESPONSE_READY, this function reads the response data of the received LIN response.
 * The LIN response must be requested via the function #IoLinHeaderWriteResponseRead.
 *
 * The parameter \e msg.dataLen indicates the number of bytes that can be written to \e msg.data. If the received LIN
 * response's data length exceeds the size of the provided data buffer, i.e., \e msg.rxLen > \e msg.dataLen, then at
 * most \e msg.dataLen bytes are written to \e msg.data.
 *
 * The provided LIN header ID \e msg.id is compared to the LIN header ID that has been read from the bus. In case of a
 * mismatch, the LIN status is set to #TT_S_LIN_OPERATION_FAILED. It is therefore recommended to call the function
 * #IoLinStatusGet after a call to the function #IoLinResponseRead. Note that this also occurs on systematic errors,
 * e.g., if the wrong header ID is provided to this function.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous LIN task.
 *
 * \param [in]    ifc  Interface, one of \ref tt_lin_interfaces
 * \param [inout] msg  Message parameters, the address must be \b aligned.
 *                     Fields used as \b input parameters:
 *                     - \e id:      LIN header ID [0, #TT_LIN_ID_MAX].
 *                     - \e dataLen: Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                     Fields used as \b output parameters:
 *                     - \e data:    Reception data buffer.
 *                     - \e rxLen:   Length of response in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     No response available or the driver is busy processing another request.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case the passed \e msg pointer is not aligned.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLinResponseRead(TtLinIfcType ifc, TtLinMsgType *const msg);

/**
 * \tracehead{7955915, Specification} \sis
 * \brief Reads the LIN response and stores it at the given \e offset of the provided buffer.
 *
 * Refer to the function #IoLinResponseRead for detailled information. This function performs the same actions as the
 * function #IoLinResponseRead, but writes the received response to the specified \e offset within the provided \e msg.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the synchronous LIN task.
 *
 * \param [in] ifc     Interface, one of \ref tt_lin_interfaces
 * \param [inout] msg  Message parameters, the address must be \b aligned.
 *                     The following message parameters must be stored at the given \e offset, i.e., _msg[offset]_.
 *                     Fields used as \b input parameters:
 *                     - \e id:      LIN header ID [0, #TT_LIN_ID_MAX].
 *                     - \e dataLen: Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                     Fields used as \b output parameters:
 *                     - \e data:    Reception data buffer.
 *                     - \e rxLen:   Length of response in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 * \param [in] offset  Offset in number of LIN messages at which \e msg is accessed.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     No response available or the driver is busy processing another request.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case the passed \e msg pointer is not aligned.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e msg must always be set to the start address of the \b aligned user buffer. It is not
 *       allowed to pass an offset of the user buffer, e.g., _&userBuffer[4]_ for the parameter \e msg.
 *
 * \attention The driver does not check the validity of the parameter \e offset since the total size of the provided
 *            \e msg buffer is not known to the driver. At most a single message is written to \e msg at the
 *            provided offset, i.e., _msg[offset]_.
 */
TtErrorType IoLinResponseReadOffset(TtLinIfcType ifc, TtLinMsgType *const msg, uint8 offset);

/* parasoft-begin-suppress MISRAC2012-RULE_1_1-b-2 It's more descriptive with the current name */
/**
 * \tracehead{6476800, Specification} \sis
 * \brief Sends a LIN header, requests a response and waits until the operation is complete.
 *
 * This function sends a LIN header and initiates the response wait sequence. Once the LIN response has been
 * received or an error was detected, the response is written to the provided parameters. In contrast to the
 * asynchronous function #IoLinHeaderWriteResponseRead the function #IoLinResponseRead does not need to be called
 * for this synchronous function: In case of success the received data is provided directly via the output parameters.
 *
 * The parameter \e msg.dataLen indicates the number of bytes that can be written to \e msg.data. If the received LIN
 * response's data length exceeds the size of the provided data buffer, i.e., \e msg.rxLen > \e msg.dataLen, then at
 * most \e msg.dataLen bytes are written to \e msg.data.
 *
 * The provided LIN header ID \e msg.id is compared to the LIN header ID that has been read from the bus. In case of a
 * mismatch, the LIN status is set to #TT_S_LIN_OPERATION_FAILED. It is therefore recommended to call the function
 * #IoLinStatusGet after a call to the function #IoLinHeaderWriteResponseReadWait.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the asynchronous LIN task.
 *
 * \param [in] ifc     Interface, one of \ref tt_lin_interfaces
 * \param [inout] msg  Message parameters, the address must be \b aligned.
 *                     Fields used as \b input parameters:
 *                     - \e id:      LIN header ID [0, #TT_LIN_ID_MAX].
 *                     - \e dataLen: Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                     Fields used as \b output parameters:
 *                     - \e data:    Reception data buffer.
 *                     - \e rxLen:   Length of response in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case the passed \e msg pointer is not aligned.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Even though this function waits for the completion of the operation its return value does **not** provide any
 *       information about the result of the operation. The function #IoLinStatusGet must be used to determine the
 *       result of the operation.
 */
TtErrorType IoLinHeaderWriteResponseReadWait(TtLinIfcType ifc, TtLinMsgType *msg);
/* parasoft-end-suppress MISRAC2012-RULE_1_1-b-2 */

/* parasoft-begin-suppress MISRAC2012-RULE_1_1-b-2 It's more descriptive with the current name */
/**
 * \tracehead{7955917, Specification} \sis
 * \brief Sends a LIN header, requests a response and waits until the operation is complete.
 *
 * Refer to the function #IoLinHeaderWriteResponseReadWait for detailled information. This function performs the same
 * actions as the function #IoLinHeaderWriteResponseReadWait, but writes the received response to the specified
 * \e offset within the provided \e msg.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the asynchronous LIN task.
 *
 * \param [in] ifc     Interface, one of \ref tt_lin_interfaces
 * \param [in] msg     Message parameters, the address must be \b aligned.
 *                     The following message parameters must be stored at the given \e offset, i.e., _msg[offset]_.
 *                     Fields used as \b input parameters:
 *                     - \e id:      LIN header ID [0, #TT_LIN_ID_MAX].
 *                     - \e dataLen: Size of \e data in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 *                     Fields used as \b output parameters:
 *                     - \e data:    Reception data buffer.
 *                     - \e rxLen:   Length of response in bytes [#TT_LIN_DATA_LENGTH_MIN, #TT_LIN_DATA_LENGTH_MAX].
 * \param [in] offset  Offset in number of LIN messages at which \e msg is accessed.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The driver is busy processing another request.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case the passed \e msg pointer is not aligned.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e msg must always be set to the start address of the \b aligned user buffer. It is not
 *       allowed to pass an offset of the user buffer, e.g., _&userBuffer[4]_ for the parameter \e msg.
 *
 * \attention The driver does not check the validity of the parameter \e offset since the total size of the provided
 *            \e msg buffer is not known to the driver. At most a single message is written to \e msg at the
 *            provided offset, i.e., _msg[offset]_.
 */
TtErrorType IoLinHeaderWriteResponseReadOffsetWait(TtLinIfcType ifc, TtLinMsgType *msg, uint8 offset);
/* parasoft-end-suppress MISRAC2012-RULE_1_1-b-2 */

/**
 * \tracehead{5215219, Specification} \sis
 * \brief Reads the LIN transfer status.
 *
 * This function reports the status of the most recently performed LIN operation on the provided LIN interface \e ifc.
 * Note that after the LIN operation has been completed, the status remains unchanged until a new LIN operation is
 * requested.
 *
 * Since LIN interfaces cannot be used concurrently, this function provides status #TT_S_LIN_BUSY if a LIN operation is
 * in progress on \b any LIN interface.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            The LIN driver is ready, the previous LIN operation has succeeded.
 *      - #TT_S_LIN_BUSY:
 *            The LIN driver is busy, the previously requested LIN operation is in progress.
 *      - #TT_S_LIN_OPERATION_FAILED:
 *            The response's LIN header ID does not match the requested LIN header ID.
 *      - #TT_S_LIN_RESPONSE_READY:
 *            The LIN response is ready to be read.
 *      - #TT_S_LIN_PARITY_ERROR:
 *            A parity error occurred.
 *      - #TT_S_LIN_CHECKSUM_ERROR:
 *            A checksum error occurred.
 *      - #TT_S_LIN_COLLISION:
 *            A collision has been detected.
 *      - #TT_S_LIN_FRAMING:
 *            A framing error occurred.
 *      - #TT_S_LIN_TIMEOUT:
 *            A header transmit or response receive timeout occurred.
 *      - #TT_S_LIN_RX_FIFO_OVERFLOW:
 *            A RX FIFO overflow occurred.
 *      - #TT_S_LIN_TX_FIFO_OVERFLOW:
 *            A TX FIFO overflow occurred.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  ifc     Interface, one of \ref tt_lin_interfaces
 * \param [out] status  LIN status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Interface has not been initialized before.
 *
 * \remark Re-entrant: [yes, for different values of _ifc_]
 * \remark Privilege level: [user-0-mode]
 *
 * \note If a LIN interface is concurrently used by multiple application tasks, the status reporting is subject to a
 *       race condition: An application task that requests the status of a LIN interface may get interrupted by another
 *       application task with a higher priority just after the LIN interface's status is written to \e status. In this
 *       case, the interrupted application task may retrieve the error code #TT_E_SEQUENCE_ERROR when trying to request
 *       a LIN operation, although the returned status was #TT_S_OK. Exclusivity has to be implemented by the user.
 */
TtErrorType IoLinStatusGet(TtLinIfcType ifc, TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_LIN_H_FILE */
