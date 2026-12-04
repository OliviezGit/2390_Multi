/**
 * \file IoUart.h
 *
 * \brief I/O Universal Asynchronous Receive Transmit (UART) subsystem.
 *
 * The I/O subsystem UART handles the reception and transmission of data transferred via the UART interface.
 *
 *
 * Using the #IoUartReadOffset function
 * ====================================
 *
 * Applications may not process the entire user buffer before the next call to #IoUartRead and therefore need to be
 * able to pass an arbitrary offset (i.e., not a multiple of #TT_MPU_DATA_ALIGN) within this buffer to the UART read
 * function. For such a scenario the function #IoUartReadOffset is used: The application still needs to provide the
 * start address of the user buffer, but it can specify the offset within the user buffer. The driver only writes
 * new data to the user buffer starting from the provided offset.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10654713, Specification} \sis
 * The I/O Universal Asynchronous Receive Transmit (UART) subsystem does \b not implement
 * \ref io_drv_docs_owner "ownership" checks.
 *
 * \note Ownership is not implemented since safe communication via UART must be implemented on protocol level.
 *       Also, the UART interface is only available on the debugging interface and cannot be used in production.
 * \endtrace
 *
 *
 * \trace{7955961, Specification} \process
 * \e IoUart is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_UART_H_FILE
#define IO_UART_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtStatus.h"
#include "TtUart.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5937809, Comment}
 * \brief Macro for creating a UART buffer type with the required byte alignment.
 *
 * For function calls that have a buffer parameter the caller must only use variables that have been declared using
 * this macro to ensure correct alignment. For buffers that do not have the correct alignment the corresponding
 * function returns #TT_E_INVALID_PARAMETER.
 */
#define IO_UART_DECLARE_BUFFER(name, size) uint8 name[(size)] __attribute__((aligned(TT_MPU_DATA_ALIGN)))

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5213571, Specification} \sis
 * \brief Sets up the UART driver task with given priority.
 *
 * The function creates and activates the UART driver synchronous task, thus it must be called before any other
 * function of this subsystem.
 *
 * \param [in] prio  Priority of the UART driver task in range
 *                   [#IO_DRV_APP_TASKS_PRIO_MIN, #IO_DRV_APP_TASKS_PRIO_MAX].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Driver tasks have already been initialized.
 * \retval #TT_E_SEQUENCE_ERROR       Calling task is not the initialization task.
 * \retval #TT_E_NOT_SUPPORTED        The function was called on a non-lockstep core.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention This function must be called in the context of the initialization task. Calling this function outside of
 *            any task is not allowed, doing so will always lead to a trap.
 */
TtErrorType IoUartTasksInit(uint32 prio);

/**
 * \tracehead{5213573, Specification} \sis
 * \brief Initializes the UART interface with the given baudrate.
 *
 * The function also configures the UART driver with the mandatory configurations in \ref tt_uart_configuration.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the UART synchronous task.
 *
 * \param [in] baudrate  \ref tt_uart_baudrates or custom bit timing parameters.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_ALREADY_INITIALIZED  Subsystem has already been been initialized.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function must be called after #IoUartTasksInit but before any other function of this subsystem.
 *
 * \note The UART interface does not have its own transceiver, a connector cable (e.g., FTDI) is used. Therefore this
 *       software unit only checks the limits of the individual baudrate structure members.
 */
TtErrorType IoUartInit(TtUartBaudrateType const *const baudrate);

/**
 * \tracehead{7100524, Specification} \sis
 * \brief Deinitializes the UART interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the UART synchronous task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NOT_INITIALIZED  Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Pending transfers cannot be cancelled and should therefore be completed before calling this function.
 */
TtErrorType IoUartDeInit(void);

/**
 * \tracehead{5212625, Specification} \sis
 * \brief Reads data from the UART interface.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the UART synchronous task.
 *
 * \param [out] data   \b Aligned buffer to store the received data.
 * \param [in]  len    Size in bytes of \e data.
 * \param [out] rxLen  Number of bytes that have been read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * The return value #TT_E_INVALID_PARAMETER is returned for misaligned data pointers. The caller must ensure the
 * correct alignment, e.g., using the #IO_UART_DECLARE_BUFFER macro.
 *
 * For performance reasons, this function does not perform any parameter checks if \e len is _0_, but it returns
 * #TT_E_OK and _0_ for \e rxLen.
 * (no operation will be requested in such a scenario).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e data must always be set to the start address of the \b aligned user buffer. It is not
 *       allowed to pass an offset of the user buffer, e.g., _&userBuffer[4]_ for the parameter \e data.
 */
TtErrorType IoUartRead(uint8 *const data, uint16 len, uint16 *const rxLen);

/**
 * \tracehead{7955965, Specification} \sis
 * \brief Reads from the UART interface to the given \e offset of the provided buffer \e data.
 *
 * For more information, refer to #IoUartRead. This function performs the same actions as #IoUartRead, but writes the
 * received data to the provided buffer \e data starting with the specified \e offset.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the UART synchronous task.
 *
 * \param [out] data    \b Aligned buffer to store the received data.
 * \param [in]  offset  Offset in bytes starting from which the buffer \e data is filled.
 * \param [in]  len     Total size in bytes of \e data.
 * \param [out] rxLen   Number of bytes that have been read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * The return value #TT_E_INVALID_PARAMETER is also returned for misaligned data pointers. The caller must
 * ensure the correct alignment, e.g., using the #IO_UART_DECLARE_BUFFER macro.
 *
 * For performance reasons, this function does not perform any parameter checks if \e len is _0_, but it returns
 * #TT_E_OK and _0_ for \e rxLen.
 * (no operation will be requested in such a scenario).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e len must be set to the \b total number of bytes supported by the provided buffer \e data.
 *       It must \b not be set to the number of \e free bytes after the specified \e offset. The driver calculates the
 *       available space in \e data based on the \e offset and the total size of \e data.
 *
 * \note The parameter \e data must always be set to the start address of the \b aligned user buffer. It is not
 *       allowed to pass an offset of the user buffer, e.g., _&userBuffer[4]_ for the parameter \e data.
 */
TtErrorType IoUartReadOffset(uint8 *const data, uint16 offset, uint16 len, uint16 *const rxLen);

/**
 * \tracehead{5213575, Specification} \sis
 * \brief Retrieves the receive status of the UART interface.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_UART_OVERFLOW:
 *            The receive buffer has overflowed (data has been lost).
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the UART synchronous task.
 *
 * \param [out] rxLen   Number of bytes available in the RX FIFO.
 * \param [out] status  Receive status of the UART interface.
 *
 * The parameter \e rxLen is also written if the \e status is #TT_S_UART_OVERFLOW.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoUartRxStatusGet(uint16 *const rxLen, TtStatusType *const status);

/**
 * \tracehead{5213577, Specification} \sis
 * \brief Writes date to the UART interface.
 *
 * The request to transfer data to the UART interface in order to send it is only accepted in case there are no
 * pending elements to be transferred. Verify the status using the function #IoUartTxStatusGet before.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the DMA.
 *
 * \param [in]  data   Buffer containing the data to write
 * \param [in]  len    Number of bytes to transmit (up to #TT_UART_TX_BYTES_MAX).
 * \param [out] txLen  Number of bytes from \e data that have been transferred to the TX buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR     UART is busy (see #IoUartTxStatusGet).
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * For performance reasons, the number of parameter checks is limited in case \e len is _0_. The function returns
 * either #TT_E_OK or #TT_E_NULL_POINTER if there is an invalid pointer passed.
 * (no operation will be requested in such a scenario).
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoUartWrite(uint8 const *const data, uint16 len, uint16 *const txLen);

/**
 * \tracehead{5213579, Specification} \sis
 * \brief Retrieves the Transmit status of the UART interface.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_UART_BUSY:
 *            The driver is busy processing a transmission.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the UART synchronous task.
 *
 * \param [out] txLen   Number of pending bytes to be processed by the driver.
 * \param [out] status  Transmit status of the UART interface.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver tasks or subsystem have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoUartTxStatusGet(uint16 *const txLen, TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_UART_H_FILE */
