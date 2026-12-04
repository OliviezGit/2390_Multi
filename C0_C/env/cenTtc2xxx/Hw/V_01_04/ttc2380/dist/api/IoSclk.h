/**
 * \file IoSclk.h
 *
 * \brief I/O System Clock (SCLK) subsystem.
 *
 * The I/O subsystem SCLK provides system clock timestamps and evaluates relative time measurements in ticks and
 * microseconds.
 *
 * Ownership
 * =========
 *
 * \trace{10594280, Specification} \sis
 * The I/O System Clock (SCLK) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 * \endtrace
 *
 * The I/O System Clock (SCLK) subsystem can only be initialized once by calling #IoSclkInit. If used by safe user
 * tasks, the function #IoSclkInit must also be called by a safe user task.
 *
 * \note An unsafe task may stress the peripheral bus by calling #IoSclkInit with a higher resolution than required.
 *
 * Functional safety claim
 * =======================
 *
 * This subsystem does not have a \e functional safety claim. It is developed according to the required safety standards
 * and may therefore be called by safety-related parts of the application, but the timestamps provided by this subsystem
 * are not reliable:
 *
 * \frame
 * The values provided by the \e IoSclk subsystem are not subject to diagnostic measures or plausibility checks. It is
 * therefore possible that the timestamps provided by this subsystem are invalid or corrupted by random hardware
 * failures or other unforeseen happenstances. The application must \b not use any timestamp provided by this subsystem
 * for safety-related timings and timeouts, e.g., SCT and SRVT timings in a CANopen safety application.
 *
 * \note For safety-related time measurements the corresponding operating system functions, e.g., \e PxTickGetCount and
 *       \e PxTickGetTimeInMilliSeconds must be used. The time information provided by the I/O Driver for the operating
 *       system is safeguarded and can therefore be used in safety-related applications.
 * \endframe
 *
 *
 * \trace{8145486, Specification} \process
 * \e IoSclk is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_SCLK_H_FILE
#define IO_SCLK_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtSclk.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{6155286, Specification} \sis
 * \brief Initializes the SCLK subsystem.
 *
 * This function sets up the system clock \e resolution.
 *
 * \par OS mechanism
 *      The function call is \e synchronous: The execution of this function pauses the calling task until the
 *      initialization has been completed by the synchronous I/O driver task.
 *
 * \param [in] resolution  System clock resolution. See #TtSclkResolutionType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  The function has been called already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSclkInit(TtSclkResolutionType resolution);

/**
 * \tracehead{6155288, Specification} \sis
 * \brief Retrieves the current timestamp from the system clock.
 *
 * This function retrieves the current timestamp from the system clock. The retrieved timestamp can be used for relative
 * time measurement using the functions #IoSclkTicksDiffGet and #IoSclkDiffGet.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [out] timestamp  Current timestamp read from the system clock. See #TtSclkTimestampType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  #IoSclkInit has not been called.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSclkTicksGet(TtSclkTimestampType *const timestamp);

/**
 * \tracehead{6155290, Specification} \sis
 * \brief Calculates the difference between a bygone timestamp and the system clock's current timestamp in ticks.
 *
 * This function can be used to retrieve the interval spanned by the bygone \e timestamp and the system clock's current
 * timestamp for relative time measurement.
 *
 * \par Overflows
 *      The SCLK subsystem does \b not keep track of overflows of the system clock's tick counter. However, a single
 *      overflow is considered by the calculation if \e timestamp is greater than the current timestamp. Thus, the
 *      maximum measurable interval is (2^32 - 1) ticks.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  timestamp  Bygone timestamp. See #TtSclkTimestampType.
 * \param [out] ticksDiff  Interval spanned by the bygone timestamp and the system clock's current timestamp. See
 *                         #TtSclkIntervalType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  #IoSclkInit has not been called.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function is runtime optimized and does not contain any kind of conversion to physical units. Refer to the
 *       function #IoSclkDiffGet for relative time measurement in microseconds.
 *
 * \note Since the calls to functions of this subsystem can happen at any point in time in-between two consecutive ticks
 *       of the system clock, relative time measurement is subject to a worst case inaccuracy of +/- one tick.
 */
TtErrorType IoSclkTicksDiffGet(TtSclkTimestampType timestamp, TtSclkIntervalType *const ticksDiff);

/**
 * \tracehead{6155292, Specification} \sis
 * \brief Calculates the difference between a bygone timestamp and the system clock's current timestamp in microseconds.
 *
 * This function can be used to retrieve the time difference between the bygone \e timestamp and the system clock's
 * current timestamp in microseconds. Since the system clock resolution is a non-integer number, the result is rounded
 * down to the nearest integer.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  timestamp  Bygone timestamp. See #TtSclkTimestampType.
 * \param [out] timeDiff   Time difference between the bygone timestamp and the system clock's current timestamp in
 *                         microseconds. See #TtSclkTimeDiffType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  #IoSclkInit has not been called.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoSclkDiffGet(TtSclkTimestampType timestamp, TtSclkTimeDiffType *const timeDiff);

#ifdef __cplusplus
}
#endif

#endif /* IO_SCLK_H_FILE */
