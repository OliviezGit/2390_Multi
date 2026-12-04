/**
 * \file IoSent.h
 *
 * \brief I/O SENT (Single Edge Nibble Transmission) subsystem.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10578538, Specification} \sis
 * The I/O SENT (Single Edge Nibble Transmission) subsystem uses \ref io_drv_docs_owner "explicit ownership" to ensure
 * freedom from interference for SENT channels.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - SENT/SPC
 *
 * \trace{8566508, Specification} \process
 * \e IoSent is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_SENT_H_FILE
#define IO_SENT_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtPin.h"
#include "TtSent.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{6004088, Specification} \sis
 * \brief Initializes the given pin as SENT channel.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from the following pin group:
 *                  - \ref tt_tin_sent
 * \param [in] cfg  SENT channel configuration, see #TtSentCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * Diagnostics for SENT channels are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note SPC is not yet supported. Parameter \e cfg.spcEnable must be set to #TT_FALSE. The driver does not prevent
 *       the initialization with \e cfg.spcEnable, but no interface is available for triggering an SPC master pulse.
 */
TtErrorType IoSentInit(TtPinType pin, TtSentCfgType const *const cfg);

/**
 * \tracehead{6004090, Specification} \sis
 * \brief Retrieves the status of the SENT channel for the given pin.
 *
 * The given order for the \e status values also corresponds to the status priority, e.g., the status
 * #TT_S_SENT_FREQUENCY_ERROR is only reported if the error condition leading to #TT_S_SENT_NOT_SYNCHRONIZED is not
 * present.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything ok, the channel is synchronized with the sensor.
 *      - #TT_S_SENT_NOT_SYNCHRONIZED:
 *            No sync pulse received or pulses out of range (frequency range or drift range).
 *      - #TT_S_SENT_FREQUENCY_ERROR:
 *            Frequency deviation in calibration pulse(s).
 *      - #TT_S_SENT_NIBBLE_ERROR:
 *            Number of nibbles incorrect or nibble data out of range or wrong status and communication nibble.
 *      - #TT_S_SENT_CRC_ERROR:
 *            Frame CRC check or serial communication CRC check failed.
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin     ECU connector pin from the following pin group:
 *                      - \ref tt_tin_sent
 * \param [out] status  SENT status.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The cycle time of the diagnostics specified in \ref io_drv_cycle_times also applies to the diagnosis of SENT
 *       channels. To detect sporadic values, the application must call this function within the specified cycle time or
 *       use the status sticky time configuration in #IoSentInit.
 *
 * \note The sticky time for status values configured during initialization (parameter \e cfg.statusStickyTime)
 *       affects the following status values:
 *       - #TT_S_SENT_NOT_SYNCHRONIZED
 *       - #TT_S_SENT_FREQUENCY_ERROR
 *       - #TT_S_SENT_NIBBLE_ERROR
 *       - #TT_S_SENT_CRC_ERROR
 */
TtErrorType IoSentStatusGet(TtPinType pin, TtStatusType *const status);

/**
 * \tracehead{6004096, Specification} \sis
 * \brief Reads the status and communication nibble of the last received SENT frame.
 *
 * The status and communication nibble is the first nibble in a SENT frame. It is used to transmit miscellaneous
 * information (e.g. part numbers or error codes) and/or for transmission of serial data. If the serial protocol is
 * enabled, the serial data can be read using #IoSentSdGet.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin    ECU connector pin from the following pin group:
 *                     - \ref tt_tin_sent
 * \param [out] stCom  Status and communication nibble value.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This nibble is updated every time a new valid frame with a correct CRC is received.
 *
 * \note By including the status and communication nibble in the frame CRC calculation (configuration parameter
 *       \e cfg.stComIncCrc in #IoSentInit), the probability of undetected errors can be decreased.
 */
TtErrorType IoSentStComGet(TtPinType pin, uint8 *const stCom);

/**
 * \tracehead{6004092, Specification} \sis
 * \brief Reads the fast data of the last received SENT frame.
 *
 * This function always returns the fast data of the last frame. The fast data consists of the specified
 * \e cfg.frameLen nibbles configured in the call to #IoSentInit. The data rate of the fast channel is significantly
 * higher than the data rate of the serial data channel.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin        ECU connector pin from the following pin group:
 *                         - \ref tt_tin_sent
 * \param [out] data       Fast data of the last frame.
 * \param [out] timestamp  Timestamp of the last frame. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The fast data is updated every time a new valid frame with a correct CRC is received.
 */
TtErrorType IoSentFdGet(TtPinType pin, uint32 *const data, uint32 *const timestamp);

/**
 * \tracehead{6004094, Specification} \sis
 * \brief Reads the SENT serial data.
 *
 * This function always returns the last serial data. If the serial protocol is disabled, the value _0_ is written to
 * the parameter \e serialData.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin         ECU connector pin from the following pin group:
 *                          - \ref tt_tin_sent
 * \param [out] serialData  Last serial data, see #TtSentSdType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The serial data is updated every time a new valid serial data with a correct CRC is received.
 *
 * \note The serial data is only available for the serial protocol modes  #E_TT_SENT_SERIAL_MODE_SHORT and
 *       #E_TT_SENT_SERIAL_MODE_ENH, configured via the field \e cfg.serialMode in the call to #IoSentInit.
 */
TtErrorType IoSentSdGet(TtPinType pin, TtSentSdType *const serialData);

/**
 * \tracehead{6004098, Specification} \sis
 * \brief Deinitializes the given SENT pin.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from the following pin group:
 *                  - \ref tt_tin_sent
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the pin.
 *                                  See also, \ref io_pin_ownership.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSentDeInit(TtPinType pin);

#ifdef __cplusplus
}
#endif

#endif /* IO_SENT_H_FILE */
