/**
 * \file IoRtc.h
 *
 * \brief I/O RTC (Real Time Clock) subsystem
 *
 * The I/O subsystem RTC handles the get and set for date and time.
 *
 * This I/O subsystem covers the following I/O functions:
 * - RTC
 *
 * \warning This is a prototype implementation and the API is subject to change!
 * \note No sophisticated error and status checking is implemented.
 *
 * \trace{NEW_IN_DOC, Specification} \process
 * \e IoEcu is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_RTC_H_FILE
#define IO_RTC_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtRtc.h"
#include "TtStatus.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{NEW_IN_DOC, Specification} \sis
 * \brief Sets the date and time of the RTC.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to the I/O Driver asynchronous task.
 *
 * \param [in] dateTime Date and time to set the RTC to.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     RTC write currently in progress
 *
 * \note The parameter weekday of dateTime is calculated automatically and will not be set by this function.
 * \note Calling this function again within 20ms of the previous call will cause the RTC to have a clock integrity fail.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoRtcDateTimeSet(TtRtcDateTimeType const *const dateTime);

/**
 * \tracehead{NEW_IN_DOC, Specification} \sis
 * \brief Reads the date and time of the RTC.
 *
 * \param [out] dateTime  Date and time to read out of the RTC.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 * \retval #TT_E_SEQUENCE_ERROR  Clock integrity check failed. Set the date and time.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoRtcDateTimeGet(TtRtcDateTimeType *const dateTime);

/**
 * \tracehead{NEW_IN_DOC, Specification} \sis
 * \brief Gets the status of the RTC.
 *
 * \param [out] status Current status of the RTC and the communication to it.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_RTC_UNKNOWN:
 *            Status of the RTC could not be determined.
 *      - #TT_S_RTC_BUSY:
 *            A write command to the RTC was issued and is still in progress.
 *      - #TT_S_RTC_CLOCK_INTEGRITY:
 *            Clock integrity check failed. Set the date and time.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK              Everything OK.
 * \retval #TT_E_NULL_POINTER    Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoRtcStatusGet(TtStatusType *const status);

#ifdef __cplusplus
}
#endif

#endif /* IO_RTC_H_FILE */
