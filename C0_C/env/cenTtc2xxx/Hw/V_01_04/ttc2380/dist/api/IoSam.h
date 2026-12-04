/**
 * \file IoSam.h
 *
 * \brief I/O Serial Attached Memory (SAM) subsystem.
 *
 * The I/O subsystem SAM handles access to all serial attached, external memories.
 *
 * The effects of function parameters depend on the accessed memory type. E.g., alignment requirements for the address
 * and length parameters for operations. For requirements - if applicable - refer to the respective
 * \ref tt_sam_memories "memory configuration". For an example of such requirements, see #IoSamErase and
 * #IoSamEraseWait.
 *
 *
 * Mode of operation
 * =================
 *
 * Depending on the \ref tt_sam_memories "memory configuration", the I/O SAM subsystem can be used to write to and read
 * from multiple external memories. This subsystem, however, only operates using two OS tasks: The synchronous SAM task
 * is responsible for accepting new operation requests while the asynchronous SAM task executes the requested operation.
 *
 * \note All memory operations are executed \b synchronously: While performing a memory operation the asynchronous SAM
 *       task does not yield and therefore blocks the execution until the operation is complete. All user and I/O driver
 *       tasks with a lower priority than the asynchronous SAM task that are running on the same core are therefore
 *       \b blocked until the operation is complete. The execution time depends on the memory operation, data or erase
 *       length and the actual memory.
 *
 * Thus, all operations are executed sequentially. For devices with \e multiple, external memories, e.g., an FRAM and
 * a NOR flash device, this also means that operations to different devices cannot be executed in parallel. The status
 * of the I/O SAM subsystem is therefore a global status and not one status per interface, see #IoSamStatusGet.
 *
 *
 * Using the ReadOffset functions
 * ==============================
 *
 * The argument \e data of the SAM read functions (e.g., #IoSamRead) must always be aligned to the MPU boundary
 * #TT_MPU_DATA_ALIGN. Therefore, the application must always pass the start address of the user buffer for \e data,
 * i.e., _&userBuffer[0]_, or an offset that is a multiple of #TT_MPU_DATA_ALIGN, e.g.,
 * _&userBuffer[i * TT_MPU_DATA_ALIGN]_.
 *
 * Applications may not process the entire user buffer before the next call to the read function and therefore need to
 * be able to pass an arbitrary offset within this buffer (which is not necessarily a multiple of #TT_MPU_DATA_ALIGN)
 * to the SAM read function. For such a scenario the \e ReadOffset functions, e.g., #IoSamReadOffset is used: The
 * application still needs to provide the start address of the user buffer, but it can specify the offset within the
 * user buffer. The I/O Driver only writes new data to the user buffer starting from the provided offset.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10545948, Specification} \sis
 * The I/O Serial Attached Memory (SAM) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 *
 * \note This subsystem does not store data redundantly and does not implement additional consistency checks. It is
 *       therefore the responsibility of the application software to implement protection mechanisms.
 * \endtrace
 *
 *
 * \trace{7955924, Specification} \process
 * \e IoSam is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_SAM_H_FILE
#define IO_SAM_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtSam.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5878559, Comment}
 * \brief Macro for creating a SAM buffer with required byte alignment.
 *
 * For the SAM read/write operations the data buffers must have correct alignment. Otherwise, the operation returns an
 * error. This is a helper macro to simplify this declaration.
 */
#define IO_SAM_DECLARE_BUFFER(name, size) uint8 name[(size)] __attribute__((aligned(TT_MPU_DATA_ALIGN)))

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5878563, Specification} \sis
 * \brief Initializes the SAM subsystem.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the initialization to the SAM asynchronous task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_ALREADY_INITIALIZED  Subsystem has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function or #IoSamInitWait must be called before any other function of this subsystem.
 */
TtErrorType IoSamInit(void);

/**
 * \tracehead{6105272, Specification} \sis
 * \brief Initializes the SAM subsystem and waits until its completion.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the SAM asynchronous task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_ALREADY_INITIALIZED  Subsystem has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function or #IoSamInit must be called before any other function of this subsystem.
 *
 * \note This function may block the calling task for an extended amount of time depending on the priority of the SAM
 *       asynchronous task.
 */
TtErrorType IoSamInitWait(void);

/**
 * \tracehead{5878565, Specification} \sis
 * \brief Requests a memory read operation.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the SAM asynchronous task.
 *
 * \param [in]  ifc      \ref tt_sam_interfaces
 * \param [in]  address  Absolute address within the memory.
 * \param [out] data     Pointer to the \b aligned data buffer.
 * \param [in]  dataLen  Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note For correct data alignment, see #IO_SAM_DECLARE_BUFFER.
 *
 * \note In case this function returns #TT_E_OK the subsystem won't be ready to receive new requests until the operation
 *       is complete. To check the success of the operation, call #IoSamStatusGet.
 */
TtErrorType IoSamRead(TtSamIfcType ifc, uint32 address, uint8 *const data, uint32 dataLen);

/**
 * \tracehead{7955926, Specification} \sis
 * \brief Requests a memory read operation to the given \e offset of the provided buffer.
 *
 * Refer to #IoSamRead for more information. This function performs the same actions as #IoSamRead, but writes the
 * received data to the provided buffer \e data starting with the specified \e offset.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the SAM asynchronous task.
 *
 * \param [in]  ifc      \ref tt_sam_interfaces
 * \param [in]  address  Absolute address within the memory.
 * \param [out] data     Pointer to the \b aligned data buffer.
 * \param [in]  offset   Offset in bytes starting from which the buffer \e data is filled.
 * \param [in]  dataLen  Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note The parameter \e data must always be set to the start address of the \b aligned user buffer. It is not
 *       allowed to pass an offset of the user buffer, e.g., _&userBuffer[4]_ for the parameter \e data.
 *
 * \note The parameter \e dataLen specifies the number of bytes that are read. The buffer \e data must therefore
 *       be at least of size _dataLen + offset_ since the I/O Driver writes the read data starting at _data[offset]_.
 */
TtErrorType IoSamReadOffset(TtSamIfcType ifc, uint32 address, uint8 *const data, uint32 offset, uint32 dataLen);

/**
 * \tracehead{5878567, Specification} \sis
 * \brief Requests a memory read operation and waits for its completion.
 *
 * Refer to #IoSamRead for more information. This function performs the same actions as #IoSamRead but waits until
 * the operation has been completed.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the SAM asynchronous task.
 *
 * \param [in]  ifc      \ref tt_sam_interfaces
 * \param [in]  address  Absolute address within the memory.
 * \param [out] data     Pointer to the \b aligned data buffer.
 * \param [in]  dataLen  Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSamReadWait(TtSamIfcType ifc, uint32 address, uint8 *const data, uint32 dataLen);

/**
 * \tracehead{7955928, Specification} \sis
 * \brief Requests a memory read operation to the given \e offset of the provided buffer and waits for its completion.
 *
 * Refer to #IoSamReadOffset for more information. This function performs the same actions as #IoSamReadOffset but waits
 * until the operation has been completed.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the SAM asynchronous task.
 *
 * \param [in]  ifc      \ref tt_sam_interfaces
 * \param [in]  address  Absolute address within the memory.
 * \param [in]  offset   Offset in bytes starting from which the buffer \e data is filled.
 * \param [out] data     Pointer to the \b aligned data buffer.
 * \param [in]  dataLen  Number of bytes to read.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons the number of parameter checks is limited to alignment checks and checks for #TT_NULL
 * pointers in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSamReadOffsetWait(TtSamIfcType ifc, uint32 address, uint8 *const data, uint32 offset, uint32 dataLen);

/**
 * \tracehead{5878569, Specification} \sis
 * \brief Requests a memory write operation.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the SAM asynchronous task.
 *
 * \param [in] ifc      \ref tt_sam_interfaces
 * \param [in] address  Absolute address within the memory.
 * \param [in] data     Pointer to the \b aligned data buffer.
 * \param [in] dataLen  Number of bytes to write.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons this function does not check the subsystem's initialization status and the availability of
 * PXROS objects in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note Depending on type of memory it may be necessary to erase the sector before writing, see #IoSamErase.
 *       For memories that require erasing a memory area prior to writing, the execution of this function does \b not
 *       fail. The operation is executed normally, but the data in memory may not match the provided \e data depending
 *       on the prior state of the memory.
 *
 * \note In case this function returns #TT_E_OK the subsystem won't be ready to receive new requests until the operation
 *       is complete. To check the success of the operation, call #IoSamStatusGet.
 *
 * \note For performance reasons the number of parameter checks is limited in case \e dataLen is _0_
 *       (no operation will be requested in such a scenario).
 */
TtErrorType IoSamWrite(TtSamIfcType ifc, uint32 address, uint8 const *const data, uint32 dataLen);

/**
 * \tracehead{5878571, Specification} \sis
 * \brief Requests a memory write operation and waits for its completion.
 *
 * Refer to #IoSamWrite for more information. This function performs the same actions as #IoSamWrite but waits until the
 * operation has been completed.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the SAM asynchronous task.
 *
 * \param [in] ifc      \ref tt_sam_interfaces
 * \param [in] address  Absolute address within the memory.
 * \param [in] data     Pointer to the \b aligned data buffer.
 * \param [in] dataLen  Number of bytes to write.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * For performance reasons this function does not check the subsystem's initialization status and the availability of
 * PXROS objects in case \e dataLen is _0_. No operation will be requested for a data length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSamWriteWait(TtSamIfcType ifc, uint32 address, uint8 const *const data, uint32 dataLen);

/**
 * \tracehead{5878573, Specification} \sis
 * \brief Requests a memory erase operation.
 *
 * This function only accepts parameters that match the alignment and size requirements of the corresponding
 * memory device. Please check the \ref tt_sam_memories "memory configuration" of the corresponding device for details
 * about the memory boundaries and the content of the memory after an erase operation.
 *
 * \par OS mechanism
 *      The function call is \e asynchronous: The function delegates the operation to the SAM asynchronous task.
 *
 * \param [in] ifc      \ref tt_sam_interfaces
 * \param [in] address  Absolute address within the memory.
 * \param [in] len      Number of bytes to erase.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * In case the \e address parameter is not aligned with the erase boundary of the device or the \e len parameter
 * is not be a multiple of the boundary this function returns #TT_E_INVALID_PARAMETER.
 *
 * For performance reasons this function does not check the subsystem's initialization status and the availability of
 * PXROS objects in case \e len is _0_. No operation will be requested for a length of _0_.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Refer to the \ref doc_ref "[FAM-SWM]" for more information about asynchronous calls.
 *
 * \note In case this function returns #TT_E_OK the subsystem won't be ready to receive new requests until the operation
 *       is complete. To check the success of the operation, call #IoSamStatusGet.
 *
 * \attention For memory devices which do not implement erase operations, e.g., FRAM devices, this function simulates
 *            an erase operation by writing a predefined erase pattern to the memory. To perform this write operation,
 *            the I/O Driver creates a write buffer on the stack, resulting in a higher stack size requirement for
 *            memory devices without an erase operation. Refer to the \ref tt_sam_memories "memory configuration" for
 *            the additional stack size requirement. The function #IoSamWrite can be used to implement the same
 *            behavior if the additional stack size is problematic.
 */
TtErrorType IoSamErase(TtSamIfcType ifc, uint32 address, uint32 len);

/**
 * \tracehead{5878575, Specification} \sis
 * \brief Requests a memory erase operation and waits for its completion.
 *
 * Refer to #IoSamErase for more information. This function performs the same actions as #IoSamErase but waits until the
 * operation has been completed.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      operation has been completed by the SAM asynchronous task.
 *
 * \param [in] ifc      \ref tt_sam_interfaces
 * \param [in] address  Absolute address within the memory.
 * \param [in] len      Number of bytes to erase.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Subsystem has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     Subsystem is busy, see #IoSamStatusGet.
 *
 * In case the \e address parameter is not aligned with the erase boundary of the device or the \e len parameter
 * is not be a multiple of the boundary this function returns #TT_E_INVALID_PARAMETER.
 *
 * For performance reasons this function does not check the subsystem's initialization status and the availability of
 * PXROS objects in case \e len is _0_. No operation will be requested for a length of _0_.
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSamEraseWait(TtSamIfcType ifc, uint32 address, uint32 len);

/**
 * \tracehead{5878577, Specification} \sis
 * \brief Retrieves the status of the SAM subsystem.
 *
 * The status information is regularly updated by the SAM asynchronous task. This function reads the current status and
 * returns immediately. It does not trigger any requests or operations.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_SAM_BUSY:
 *            The I/O Driver is busy processing a request.
 *      - #TT_S_SAM_OPERATION_FAILED:
 *            The previous operation failed.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] status  SAM status.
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
 *       tasks including the SAM asynchronous task. To wait for completion of an SAM operation, consider synchronous
 *       function calls (e.g. #IoSamReadWait).
 */
TtErrorType IoSamStatusGet(TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_SAM_H_FILE */
