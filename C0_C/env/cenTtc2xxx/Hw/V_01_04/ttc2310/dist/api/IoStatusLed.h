/**
 * \file IoStatusLed.h
 *
 * \brief I/O Status LED subsystem.
 *
 *
 * ECU initialization
 * ==================
 *
 * Status LEDs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to
 * initialize and use a status LED independent of the ECU state.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10300269, Specification} \sis
 * The I/O Status LED subsystem does \b not implement \ref io_drv_docs_owner "ownership" checks. The communication
 * channel used by the I/O Status LED subsystems is safe to be shared between user tasks.
 * \endtrace
 *
 *
 * \trace{8566792, Specification} \process
 * \e IoStatusLed is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_STATUS_LED_H_FILE
#define IO_STATUS_LED_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtStatusLed.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5648337, Comment}
 * \brief Status LED communication type.
 *
 * Each status LED has a corresponding variable that holds its target state to be passed to the I/O Driver task. The
 * caller must reserve memory for the struct, but the contents are handled by the I/O Driver internally. Variables of
 * this type must not be modified by the user. The data in it must be accessed only by the API functions.
 *
 * \note If the application needs to access the LEDs from different tasks, it needs to make this data object accessible
 *       for those tasks. The functions #IoStatusLedSet and #IoStatusLedSetMask allow concurrent access to this
 *       data structure.
 */
typedef struct
{
    TtStatusLedsType leds; /**< Status LEDs target states. */
} IoStatusLedComType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{9146068, Specification} \sis
 * \brief Initializes the status LEDs.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the status LEDs and establishes the
 *      communication channel between the \e IoStatusLed and the \e IoDrv subsystems.
 *
 * \param [in] com  Com-channel for communication with driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Status LEDs are already initialized.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoStatusLedInit(IoStatusLedComType const *const com);

/**
 * \tracehead{5648341, Specification} \sis
 * \brief Sets the status of a single LED.
 *
 * \par OS mechanism
 *      For better performance this function sets the value via the established communication channel.
 *
 * \param [in]    led    ECU status LED (refer to \ref tt_status_leds).
 * \param [in]    value  LED target state:
 *                       - #TT_FALSE: Disables the LED.
 *                       - #TT_TRUE:  Enables the LED (any value unequal #TT_FALSE is interpreted as #TT_TRUE).
 * \param [inout] com    Com-channel for communication with driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Status LEDs have not been initialized.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The status LEDs are not updated immediately but with the update rate specified in \ref io_drv_cycle_times.
 */
TtErrorType IoStatusLedSet(TtStatusLedType led, boolean value, IoStatusLedComType *const com);

/**
 * \tracehead{5648343, Specification} \sis
 * \brief Sets the status LEDs using a bitmask.
 *
 * \par OS mechanism
 *      For better performance this function sets the value via the established communication channel.
 *
 * \param [in]    leds      ECU status LED target states. Each LED number defined in \ref tt_status_leds corresponds
 *                          to a bit-position in \e leds.
 * \param [in]    ledsMask  Status LED bitmask. A "1" for a specific LED takes over the value from leds for that LED.
 * \param [inout] com       Com-channel for communication with driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK               Everything OK.
 * \retval #TT_E_NULL_POINTER     Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED  Status LEDs have not been initialized.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The status LEDs are not updated immediately but with the update rate specified in \ref io_drv_cycle_times.
 */
TtErrorType IoStatusLedSetMask(TtStatusLedsType leds, TtStatusLedsType ledsMask, IoStatusLedComType *const com);

/**
 * \tracehead{5648345, Specification} \sis
 * \brief Deinitializes the status LEDs.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize status LEDs and tears down the
 *      communication channel between the \e IoStatusLed and the \e IoDrv subsystems.
 *
 * \param [inout] com  The com-channel pointer for communication with driver task.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Driver tasks have not been initialized.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoStatusLedDeInit(IoStatusLedComType *const com);

#ifdef __cplusplus
}
#endif

#endif /* IO_STATUS_LED_H_FILE */
