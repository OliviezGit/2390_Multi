/**
 * \file IoDdi.h
 *
 * \brief I/O Device Data Interface (DDI) subsystem.
 *
 * The device data is loaded into RAM during the initialization of the non-safety (QM) I/O Driver task.
 *
 * Please refer to the APDB documentation for a description of all fields that can be set by the application software.
 *
 * Ownership
 * =========
 *
 * \trace{10473280, Specification} \sis
 * The I/O Device Data Interface (DDI) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 *
 * \note The device data cannot be used to store any safety-related parameters and therefore also unintended
 *       modifications are never unsafe.
 * \endtrace
 *
 *
 * \trace{7842736, Specification} \process
 * \e IoDdi is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DDI_H_FILE
#define IO_DDI_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtDdi.h"
#include "TtError.h"
#include "TtVersion.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10473282, Comment}
 * \brief Macro for creating a DDI buffer with required byte alignment and aligned size.
 *
 * For DDI read/write operations using buffers, both, the buffer and the buffer length must be aligned to the MPU
 * boundary for data. Otherwise the operation returns an error. This is a helper macro to simplify the declaration.
 *
 * In case \e size is not a multiple of the MPU alignment boundary for data, this macro rounds the size to the next
 * MPU boundary. The size of the declared buffer can thus be passed to the DDI function using \e sizeof.
 *
 * \note When using #IO_DDI_DECLARE_BUFFER it is not possible to pass the given \e size as buffer size to the
 *       corresponding DDI read function, since the size is adjusted by this macro. Always use \e sizeof to determine
 *       the size of the buffer that is passed to the DDI function. Notice that this means that the
 *       \ref tt_ddi_limits "maximum size for device data elements" cannot be passed directly to DDI read functions.
 */
#define IO_DDI_DECLARE_BUFFER(name, size) \
    uint8 name[(TT_ALIGN((size), ((TT_MPU_DATA_ALIGN) - (1U))))] __attribute__((aligned(TT_MPU_DATA_ALIGN)))

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{7842738, Specification} \sis
 * \brief Retrieves the production code.
 *
 * This function copies up to \e bufferLength - 1 characters from the production code into \e buffer. If no
 * production code is available, an empty string is written to \e buffer. The returned string is always
 * null-terminated. In order to read the full production code, \e buffer must have the size of
 * #TT_DDI_PRODUCTION_CODE_MAX characters \b aligned to the MPU boundary #TT_MPU_DATA_ALIGN.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the production code.
 *
 * \param [out] buffer        Destination buffer (string).
 * \param [in]  bufferLength  Maximum number of bytes that can be written to \e buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the \e bufferLength is _0_.
 *
 * The parameters \e buffer and \e bufferLength must both be MPU aligned or the function returns
 * #TT_E_INVALID_PARAMETER. See also, \ref io_drv_docs_os_env "Handling of message envelopes by I/O Driver tasks"
 * and #IO_DDI_DECLARE_BUFFER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The required size and address alignment of \e buffer is fulfilled if it is declared using
 *       #IO_DDI_DECLARE_BUFFER and if \e sizeof(buffer) is passed for \e bufferLength.
 */
TtErrorType IoDdiProductionCodeGet(char *const buffer, uint32 bufferLength);

/**
 * \tracehead{7842740, Specification} \sis
 * \brief Retrieves the device serial number.
 *
 * This function copies up to \e bufferLength - 1 characters from the device serial number into \e buffer. If no
 * device serial number is available, an empty string is written to \e buffer. The returned string is always
 * null-terminated. In order to read the full device serial number, \e buffer must have a size of
 * #TT_DDI_DEVICE_SERIAL_MAX characters \b aligned to the MPU boundary #TT_MPU_DATA_ALIGN.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the device serial number.
 *
 * \param [out] buffer        Destination buffer (string).
 * \param [in]  bufferLength  Maximum number of bytes that can be written to \e buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the \e bufferLength is _0_.
 *
 * The parameters \e buffer and \e bufferLength must both be MPU aligned or the function returns
 * #TT_E_INVALID_PARAMETER. See also, \ref io_drv_docs_os_env "Handling of message envelopes by I/O Driver tasks"
 * and #IO_DDI_DECLARE_BUFFER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The required size and address alignment of \e buffer is fulfilled if it is declared using
 *       #IO_DDI_DECLARE_BUFFER and if \e sizeof(buffer) is passed for \e bufferLength.
 */
TtErrorType IoDdiDeviceSerialGet(char *const buffer, uint32 bufferLength);

/**
 * \tracehead{7842742, Specification} \sis
 * \brief Retrieves the MAC address.
 *
 * This function copies up to \e bufferLength - 1 characters from the MAC address with format _FF:FF:FF:FF:FF:FF_ into
 * \e buffer. If no MAC address is available, an empty string is written to \e buffer. The returned string is
 * always null-terminated. In order to read the full MAC address, \e buffer must have a size of #TT_DDI_MAC_ADDRESS_MAX
 * characters \b aligned to the MPU boundary #TT_MPU_DATA_ALIGN.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the MAC address.
 *
 * \param [out] buffer        Destination buffer (string).
 * \param [in]  bufferLength  Maximum number of bytes that can be written to \e buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the \e bufferLength is _0_.
 *
 * The parameters \e buffer and \e bufferLength must both be MPU aligned or the function returns
 * #TT_E_INVALID_PARAMETER. See also, \ref io_drv_docs_os_env "Handling of message envelopes by I/O Driver tasks"
 * and #IO_DDI_DECLARE_BUFFER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The required size and address alignment of \e buffer is fulfilled if it is declared using
 *       #IO_DDI_DECLARE_BUFFER and if \e sizeof(buffer) is passed for \e bufferLength.
 */
TtErrorType IoDdiMacAddressGet(char *const buffer, uint32 bufferLength);

/**
 * \tracehead{7904084, Specification} \sis
 * \brief Retrieves the bootloader version.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the bootloader version.
 *
 * \param [out] version  Bootloader version information.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDdiBlVersionGet(TtVersionType *const version);

/**
 * \tracehead{10473284, Specification} \sis
 * \brief Retrieves the hardware type of the ECU.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the ECU's hardware type.
 *
 * \param [out] hwType  ECU hardware type.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDdiHwTypeGet(uint32 *const hwType);

/**
 * \tracehead{10473286, Specification} \sis
 * \brief Retrieves the manufacturer identifier from the APDB.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the manufacturer identifier.
 *
 * \param [out] id  Manufacturer identifier.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDdiAppManufacturerIdGet(uint32 *const id);

/**
 * \tracehead{10473288, Specification} \sis
 * \brief Retrieves the application identifier from the APDB.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the application identifier.
 *
 * \param [out] id  Application identifier.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDdiAppIdGet(uint32 *const id);

/**
 * \tracehead{10473530, Specification} \sis
 * \brief Retrieves the application version from the APDB.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the application version.
 *
 * \param [out] version  Application version information.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDdiAppVersionGet(TtVersionType *const version);

/**
 * \tracehead{10473290, Specification} \sis
 * \brief Retrieves the custom string from the APDB.
 *
 * This function copies up to \e bufferLength - 1 characters from the custom string into \e buffer. If no custom string
 * is available, an empty string is written to \e buffer. The returned string is always null-terminated. In order
 * to read the full custom string, \e buffer must have a size of #TT_DDI_CUST_STR_SIZE_MAX characters \b aligned to the
 * MPU boundary #TT_MPU_DATA_ALIGN.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to read the custom string.
 *
 * \param [out] buffer       Destination buffer (string).
 * \param [in]  bufferLength Maximum number of bytes that can be written to \e buffer.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver task has not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * This function returns #TT_E_INVALID_PARAMETER if the \e bufferLength is _0_.
 *
 * The parameters \e buffer and \e bufferLength must both be MPU aligned or the function returns
 * #TT_E_INVALID_PARAMETER. See also, \ref io_drv_docs_os_env "Handling of message envelopes by I/O Driver tasks"
 * and #IO_DDI_DECLARE_BUFFER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The required size and address alignment of \e buffer is fulfilled if it is declared using
 *       #IO_DDI_DECLARE_BUFFER and if \e sizeof(buffer) is passed for \e bufferLength.
 */
TtErrorType IoDdiAppCustStrGet(char *const buffer, uint32 bufferLength);

#ifdef __cplusplus
}
#endif

#endif /* IO_DDI_H_FILE */
