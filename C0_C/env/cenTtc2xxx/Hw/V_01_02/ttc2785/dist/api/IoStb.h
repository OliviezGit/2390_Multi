/**
 * \file IoStb.h
 *
 * \brief I/O Standby (STB) subsystem.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10883515, Specification} \sis
 * The I/O Standby (STB) subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks.
 * \endtrace
 *
 *
 * \trace{8213503, Specification} \process
 * \e IoStb is developed as a \b safety-related subsystem.
 * \endtrace
 *
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_STB_H_FILE
#define IO_STB_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtStatus.h"
#include "TtStb.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{10883609, Specification} \sis
 * \brief Gets the state of the selected wakeup source.
 *
 * This function allows to retrieve the state of the selected wakeup source as it was during startup (wakeup reason).
 *
 * - Level-based, digital wakeup sources such as \e T15 change their state throughout the driving cycle. However, this
 *   function returns the state of the wakeup source as it was during startup.
 * - For communication interfaces (CAN, ETH, etc.) and edge-based, digital wakeup sources, the state is only determined
 *   on startup and does \b not change throughout the driving cycle.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  src       Wakeup source, one of \ref tt_stb_wakeup_sources
 * \param [out] isActive  State of the wakeup source during startup:
 *                        - #TT_TRUE the wakeup source was active during startup and thus possibly woke the ECU.
 *                        - #TT_FALSE the wakeup source was not active during the startup and did not wake the ECU.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The parameter \e isActive indicates that the given wakeup source \e may have woken up the ECU. Due to
 *       unavoidable \ref tt_stb_shutdown_race "race conditions" and if multiple wakeup sources are available, however,
 *       it is not possible to guarantee that the specified wakeup source has actually woken up the ECU. E.g., both,
 *       \e T15 and CAN may be reported as active wakeup sources in case the CAN transceiver attempted to wake the ECU
 *       and the digital level of \e T15 was high during the startup sequence.
 *
 * \note To read the current state of level-based, digital wakeup sources such as \e T15, the functions from the
 *       \e IoDin or \e IoAdc subsystem must be used with the matching pin definition of the wakeup source.
 *
 * \note It is possible that the ECU starts but this function reports no active wakeup source. Refer to the
 *       \ref tt_stb_wakeup_reason "description on the wakeup source evaluation" for details.
 */
TtErrorType IoStbWakeupGet(TtStbWakeupSrcType src, boolean *const isActive);

/**
 * \tracehead{10883616, Specification} \sis
 * \brief Gets the state of all wakeup sources as a bitfield.
 *
 * Refer to #IoStbWakeupGet for more information.
 *
 * \par OS mechanism
 *      The values are read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] map  Bitfield containing the state of all wakeup sources during startup.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK            Everything OK.
 * \retval #TT_E_NULL_POINTER  Null pointer has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoStbWakeupMapGet(TtStbWakeupMapType *const map);

/**
 * \tracehead{10883628, Specification} \sis
 * \brief Reads the status of the given wakeup source.
 *
 * If called directly after startup, i.e., before calling any other function from this subsystem, the status indicates
 * whether or not the wakeup source is operating correctly. In such a case, e.g., the status #TT_S_STB_OPERATION_FAILED
 * indicates the status of the wakeup source could not be determined (e.g., communication with the peripheral failed).
 *
 * After configuring a wakeup source, e.g., using #IoStbCanWakeupEnable, this function provides the result of the
 * operation, e.g., #TT_S_STB_OPERATION_FAILED in case the configuration has failed.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_STB_BUSY:
 *            The I/O Driver is busy processing a request.
 *      - #TT_S_STB_OPERATION_FAILED:
 *            The previous operation failed. If called after startup, this means that the state of the wakeup source
 *            could not be determined.
 *      - #TT_S_STB_WAKEUP_INVALID:
 *            The wakeup source has registered an event and therefore woke up the device, but the I/O Driver cannot
 *            determine whether or not this event has been triggered due to error conditions of the wakeup source.
 *            E.g., for a CAN wakeup source that is configured for partial networking, error frames caused by a baud
 *            rate mismatch on the CAN bus may wake up the device even though no matching frame was received.
 *            The application must decide which action to take.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  src     Wakeup source, one of \ref tt_stb_wakeup_sources
 * \param [out] status  Status of the wakeup source.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function needs to be called for each wakeup source prior to using any other function of this subsystem,
 *       since it provides possible error status information about a wakeup source. E.g., whether or not the
 *       communication with a wakeup capable CAN transceiver works correctly.
 *
 * \note The \e status of a wakeup source must not be confused with its \e state: The state of a wakeup source
 *       describes its capability to wake up the ECU, whereas the status is used to indicate potential problems with all
 *       involved peripherals.
 */
TtErrorType IoStbStatusGet(TtStbWakeupSrcType src, TtStatusType *const status);

/**
 * \tracehead{10883634, Specification} \sis
 * \brief Configures the given CAN wakeup source.
 *
 * This function enables wake on CAN for the specified wakeup source:
 * - Passing #TT_NULL for \e cfg enables the _CAN wakeup pattern_ for the provided wakeup source.
 * - Passing a valid configuration \e cfg enables _partial networking_ for the provided wakeup source.
 *
 * This function configures the peripheral via synchronous function calls. Thus, the runtime of this function depends on
 * the speed of the peripheral connection. It sets the internal status of the wakeup source to #TT_S_STB_BUSY before
 * attempting to write the configuration. After the configuration attempt, the corresponding status of the wakeup source
 * is set according to the result of the operation, i.e., either to #TT_S_OK or #TT_S_STB_OPERATION_FAILED.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] src  CAN wakeup source, one of \ref tt_stb_wakeup_sources
 * \param [in] cfg  Partial networking configuration, see #TtStbCanWakeupCfgType. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_SUPPORTED      Wakeup source not supported
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Configurable CAN wakeup sources must be enabled explicitly by this function in each application cycle. If this
 *       function is not called for a wakeup capable CAN transceiver, then the wakeup function of the transceiver
 *       remains disabled.
 */
TtErrorType IoStbCanWakeupEnable(TtStbWakeupSrcType src, TtStbCanWakeupCfgType const *const cfg);

/**
 * \tracehead{NEW_IN_DOC, Specification} \sis
 * \brief Configuration function for RTC wakeup source
 *
 * Configurable RTC wakeup sources must be enabled explicitly by this function.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \remark
 *      \e dateTime parameter is only validated if the corresponding enable bit is set.
 *      E.g.: If day is set to 0 and the enable bit is set this function will return TT_E_INVALID_PARAMETER.
 *      Is the enable bit not set this function will return TT_E_OK
 *
 * \param [in] dateTime Date and time to set the alarm of the RTC.
 * \param [in] alarm  Alarm to enable.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NOT_OK             SPI communication failed, try sending again.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     RTC write currently in progress
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Enabling multipe alarms means that the device will wake-up at every match and not at the combination of the
 * alarms
 *
 * \attention When shutting down the wakeup interrupt will be cleared, therefore only the next comparison match will
 * trigger a wakeup
 */
TtErrorType IoStbRtcWakeupEnable(TtStbRtcWakeupType const *const dateTime, TtStbRtcWakeupEnableType const *const alarm);

/**
 * \tracehead{10883630, Specification} \sis
 * \brief Performs a controlled shutdown.
 *
 * This function executes all actions that are required for a controlled shutdown that puts the ECU to sleep.
 *
 * Before shutting down, the configuration of all configurable wakeup sources is written. Thus, for all configurable
 * wakeup sources for which the corresponding configuration function was \b not called in the current application cycle,
 * this shutdown function \b disables the wakeup source; the source no longer wakes up the device.
 *
 * In case a wakeup source becomes active during the shutdown sequence - instead of entering its sleep mode - the ECU
 * performs a \b reset. If supported, the parameter \e force allows to force a shutdown by overriding the ECU's wakeup
 * sources, thereby preventing an ECU reset. In case the ECU does not support overriding the state of an input source,
 * the parameter \e force is ignored. Refer to the documentation on the \ref tt_stb_shutdown_race "shutdown procedure"
 * and the \ref tt_stb_shutdown_force "wakeup override mechanism".
 *
 * In case no errors are detected and enough OS resources are available, this function does not return. All configurable
 * wakeup sources for which the corresponding configuration function was \b not called in the current application
 * cycle are disabled (if supported), and thus no longer wake up the device.
 *
 * \par OS mechanism
 *      This function performs the operation by sending an event to the I/O Driver asynchronous task. For any task that
 *      is not running on the same core as the I/O Driver asynchronous task, sending an event requires an object
 *      allocation and can therefore fail.
 *
 * \param [in] force  Force shutdown by activating the \ref tt_stb_shutdown_force "override mechanism":
 *                    - #TT_FALSE perform a normal shutdown sequence without overriding the wakeup sources.
 *                    - #TT_TRUE override wakeup sources on shutdown.
 *                      (any value unequal #TT_FALSE is interpreted as #TT_TRUE).
 *
 * \return #TtErrorType
 * \retval #TT_E_NOT_OK           Software error.
 * \retval #TT_E_NOT_INITIALIZED  Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The shutdown procedure is subject to unavoidable \ref tt_stb_shutdown_race "race conditions".
 *
 * \note In case this function returns #TT_E_NOT_OK the driver has detected a severe problem that does not allow the
 *       ECU to continue operating. In such a scenario, the user application may still use other driver functions to
 *       indicate that the ECU is no longer operational.
 */
TtErrorType IoStbShutdown(boolean force);

/**
 * \tracehead{10883607, Specification} \sis
 * \brief Performs a microcontroller reset.
 *
 * This function executes all actions that are required for a controlled microcontroller reset.
 *
 * In case no errors are detected and enough OS resources are available, this function does not return.
 *
 * \par OS mechanism
 *      This function performs the operation by sending an event to the I/O Driver asynchronous task. For any task that
 *      is not running on the same core as the I/O Driver asynchronous task, sending an event requires an object
 *      allocation and can therefore fail.
 *
 * \return #TtErrorType
 * \retval #TT_E_NOT_OK           Software error.
 * \retval #TT_E_NOT_INITIALIZED  Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT   Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS   The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function performs the reset type "system reset". Only this function must be used by the application to
 *       perform a reset, e.g., directly writing CPU registers is not allowed since additional steps are required for a
 *       clean ECU reset. The behaviour of the ECU for other reset functions is not defined.
 *
 * \note In case this function returns #TT_E_NOT_OK the driver has detected a severe problem that does not allow the
 *       ECU to continue operating. In such a scenario, the user application may still use other driver functions to
 *       indicate that the ECU is no longer operational.
 */
TtErrorType IoStbReset(void);

/**
 * \tracehead{7100344, Specification} \sis
 * \brief Performs a microcontroller reset to the specified boot mode.
 *
 * This function executes all actions that are required for a controlled microcontroller reset.
 * This function communicates the requested boot mode to the TTControl bootloader.
 *
 * In case no errors are detected and enough OS resources are available, this function does not return.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] cfg  Boot mode configuration, refer to #TtStbBootModeCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_NOT_OK             Software error.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 *
 * \note In case this function returns #TT_E_NOT_OK the driver has detected a severe problem that does not allow the
 *       ECU to continue operating. In such a scenario, the user application may still use other driver functions to
 *       indicate that the ECU is no longer operational.
 */
TtErrorType IoStbBootModeReset(TtStbBootModeCfgType const *const cfg);

#ifdef __cplusplus
}
#endif

#endif /* IO_STB_H_FILE */
