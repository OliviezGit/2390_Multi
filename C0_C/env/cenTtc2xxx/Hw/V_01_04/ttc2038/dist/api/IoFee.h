/**
 * \file IoFee.h
 *
 * \brief I/O Flash EEPROM Emulation (FEE) subsystem
 *
 * The I/O subsystem FEE handles the read and write operations for the flash-emulated EEPROM.
 *
 * Shared usage with IoDdiBrbl.h
 * -----------------------------
 *
 * The Flash EEPROM Emulation is sharing its space with the branding block (BRBL) in \e IoDdi: 8 KiB at the end of the
 * the DFlash are reserved for the BRBL and are not available for the FEE.
 *
 * \attention The BRBL update function #IoDdiBrblUpdate uses the same tasks as this FEE subsystem for accessing the
 *            DFlash. These subsystems should therefore not be used concurrently, since a call to #IoDdiBrblUpdate
 *            may cause any read or write function of this subsystem to fail with the error code #TT_E_SEQUENCE_ERROR.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10731494, Specification} \sis
 * The I/O Flash EEPROM Emulation (FEE) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 *
 * \note The FEE does not store data redundantly and does not implement additional consistency checks. It is therefore
 *       the responsibility of the application software to implement protection mechanisms.
 * \endtrace
 *
 *
 * \trace{8213497, Specification} \process
 * \e IoFee is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_FEE_H_FILE
#define IO_FEE_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtFee.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5224056, Comment}
 * \brief Macro for creating a FEE buffer with required byte alignment.
 *
 * For the FEE operations, the data buffers must have correct alignment. Otherwise the operation returns an error.
 * No alignment is required for write operations since the provided buffer is not modified by the driver.
 *
 * This is a helper macro to simplify this declaration.
 */
#define IO_FEE_DECLARE_BUFFER(name, size) uint8 name[(size)] __attribute__((aligned(TT_MPU_DATA_ALIGN)))

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5224060, Specification} \sis
 * \brief Initializes the MCAL FEE and Flash modules with the provided block configuration.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the initialization to the FEE asynchronous task.
 *
 * \param [in] feeBlockCfg  Array of block configurations.
 * \param [in] blockCount   Number of block configurations. [1 .. #TT_FEE_BLOCK_COUNT]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note The \e blockNumber of all blocks must be strictly sequential and must start with \e blockNumber 1.
 *
 * \note The parameter \e blockCount has to match the actual size of the \e feeBlockCfg array provided, otherwise
 *       a proper initialization and functionality cannot be assured. The maximum number of configurable blocks is
 *       limited by #TT_FEE_BLOCK_COUNT.
 *
 * \note The function #IoFeeStatusGet will report #TT_S_FEE_BUSY as long as the driver is not ready. To check the
 *       success of the operation, call #IoFeeStatusGet.
 *
 * \attention The parameter \e feeBlockCfg must point to a static variable or read-only data: The I/O Driver stores
 *            a reference to this memory area for its operation, the configuration is not copied. Therefore, e.g.,
 *            stack variables cannot be used for the parameter \e feeBlockCfg. The user application must \b not modify
 *            the memory contents of the configuration after the call to #IoFeeInit.
 *            The I/O Driver does \b not implement any checks for the memory location of \e feeBlockCfg. If this
 *            parameter points to memory that is not static or constant, or if the user application modifies the
 *            configuration after the call to #IoFeeInit, the behaviour of the FEE is undefined.
 */
TtErrorType IoFeeInit(TtFeeBlockType const *const feeBlockCfg, uint16 blockCount);

/**
 * \tracehead{5224066, Specification} \sis
 * \brief Initializes the MCAL FEE and Flash modules with the provided configuration and waits until its completion.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the FEE asynchronous task.
 *
 * \param [in] feeBlockCfg  Array of block configurations.
 * \param [in] blockCount   Number of block configurations.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has already been called.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e blockCount must match the number of elements in the \e feeBlockCfg array, otherwise
 *       a correct initialization and functionality is not assured.
 *
 * \note To check the success of the operation, call #IoFeeStatusGet.
 */
TtErrorType IoFeeInitWait(TtFeeBlockType const *const feeBlockCfg, uint16 blockCount);

/**
 * \tracehead{5224068, Specification} \sis
 * \brief Reads data from the FEE.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the FEE asynchronous task.
 *
 * \param [in]  blockNumber  Number of the logical block.
 * \param [in]  offset       Read offset inside the block.
 * \param [out] data         Pointer to \b aligned data buffer.
 * \param [in]  length       Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *                                  exceeds the configured block size for \e blockNumber.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     FEE is busy (see #IoFeeStatusGet).
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note For correct data alignment, see #IO_FEE_DECLARE_BUFFER.
 *
 * \note If the driver is busy when this function is called then the function will return #TT_E_SEQUENCE_ERROR. If this
 *       function returns #TT_E_OK then the driver will not be ready to receive new requests until the operation is
 *       complete (see #IoFeeStatusGet).
 *
 * \note To check the success of the operation, call #IoFeeStatusGet.
 *
 * \note For performance reasons the number of parameter checks will be limited in case \e length is zero
 *       (no operation will be requested in such a scenario).
 */
TtErrorType IoFeeRead(uint16 blockNumber, uint16 offset, uint8 *const data, uint16 length);

/**
 * \tracehead{5224070, Specification} \sis
 * \brief Reads data from the FEE and waits until its completion.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the FEE asynchronous task.
 *
 * \param [in]  blockNumber  Number of the logical block.
 * \param [in]  offset       Read offset inside the block.
 * \param [out] data         Pointer to \b aligned data buffer.
 * \param [in]  length       Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *                                  exceeds the configured block size for \e blockNumber.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     FEE is busy (see #IoFeeStatusGet).
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For correct data alignment, see #IO_FEE_DECLARE_BUFFER.
 *
 * \note To check the success of the operation, call #IoFeeStatusGet.
 *
 * \note For performance reasons the number of parameter checks will be limited in case \e length is zero
 *       (no operation will be requested in such a scenario).
 */
TtErrorType IoFeeReadWait(uint16 blockNumber, uint16 offset, uint8 *const data, uint16 length);

/**
 * \tracehead{5224072, Specification} \sis
 * \brief Writes data to the FEE.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the FEE asynchronous task.
 *
 * \param [in] blockNumber  Number of the logical block.
 * \param [in] data         Pointer to the source data buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     FEE is busy (see #IoFeeStatusGet).
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note No alignment is required for the \e data parameter.
 *
 * \note If the driver is busy when this function is called then the function will return #TT_E_SEQUENCE_ERROR. If this
 *       function returns #TT_E_OK then the driver will not be ready to receive new requests until the operation is
 *       complete (see #IoFeeStatusGet).
 *
 * \note To check the success of the operation, call #IoFeeStatusGet.
 *
 * \note The number of written bytes is the size of the given \e blockNumber configuration in bytes.
 */
TtErrorType IoFeeWrite(uint16 blockNumber, uint8 const *const data);

/**
 * \tracehead{5224074, Specification} \sis
 * \brief Writes data to the FEE and waits until its completion.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the FEE asynchronous task.
 *
 * \param [in] blockNumber  Number of the logical block.
 * \param [in] data         Pointer to the source data buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     FEE is busy (see #IoFeeStatusGet).
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note No alignment is required for the \e data parameter.
 *
 * \note To check the success of the operation, call #IoFeeStatusGet.
 *
 * \note The number of written bytes is the size of the given \e blockNumber configuration in bytes.
 */
TtErrorType IoFeeWriteWait(uint16 blockNumber, uint8 const *const data);

/**
 * \tracehead{5224076, Specification} \sis
 * \brief Reads the status of the FEE driver.
 *
 * The status information is regularly updated in the FEE asynchronous task.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] status  Status of the FEE operation:
 *                      - #TT_S_OK                      Everything OK.
 *                      - #TT_S_FEE_BUSY                Driver is busy processing a request.
 *                      - #TT_S_FEE_OPERATION_FAILED    Last request failed.
 *                      - #TT_S_FEE_BLOCK_INCONSISTENT  Requested block is corrupt or has not yet been written.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Subsystem has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Busy waiting to check on a status is not advised. Depending on the priorities of tasks, this can block other
 *       tasks, including the FEE asynchronous task. To wait for completion of an FEE operation, consider
 *       asynchronous function calls (e.g. #IoFeeReadWait).
 */
TtErrorType IoFeeStatusGet(TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_FEE_H_FILE */
