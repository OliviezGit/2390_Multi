/**
 * \file IoDop.h
 *
 * \brief I/O Digital Output (DOP) subsystem.
 *
 * The I/O subsystem DOP handles the digital output pins. It also offers an output protection against current overload.
 *
 * ECU initialization
 * ==================
 *
 * Digital outputs are affected by the output tests performed by the ECU. The output tests can be disabled or enabled
 * via the configuration passed to #IoEcuInit. Therefore, it is \b not possible to initialize any DOP before the
 * function #IoEcuInit has been called:
 *
 * - In case output tests are \b enabled, the DOPs behave as \ref io_dop_operation "specified below".
 * - If output test are \b disabled, then the DOPs can be activated immediately after initialization.
 *
 *
 * Digital output operation
 * ========================
 * \anchor io_dop_operation
 *
 * ## Initial state and startup ##
 *
 * Digital outputs can be initialized using #IoDopInit or #IoDopPeriodInit after #IoEcuInit has been called.
 * Initially, the digital outputs are \b off, #IoDopStatusGet reports #TT_S_DOP_STARTUP to indicate that the startup
 * tests still need to be triggered by the application.
 *
 * The application initiates the ECU startup tests using #IoEcuInitComplete. While the startup tests are still
 * executing the status of the pin remains #TT_S_DOP_STARTUP.
 *
 * \attention The I/O Driver does \b not prevent calling #IoDopSet before executing the startup tests.
 *
 * The function #IoDopSet can be called at any time after #IoDopInit. The target value is stored by the I/O Driver
 * internally and is immediately applied after the startup tests have been executed successfully or the user has
 * acknowledged all errors reported for the pin. More details are provided below.
 *
 * ## Normal operation ##
 *
 * If no error is detected during the startup tests, the status of the digital output is set to #TT_S_OK. The \e state
 * of the digital output remains \b off unless #IoDopSet has ben called before the completion of the startup tests:
 *
 * In case #IoDopSet has been called before the startup tests have been completed, the last value passed to #IoDopSet
 * is immediately applied by the I/O Driver. In such a case, the output is only off if the last output value passed to
 * #IoDopSet was #TT_FALSE.
 *
 * ## Handling startup errors ##
 *
 * If errors are detected during the startup tests, the function #IoDopStatusGet reports any of the status
 * \e TT_S_DOP_STARTUP_[err], where \e err indicates the actual error (refer to the documentation of #IoDopStatusGet);
 * the digital output remains \b off.
 *
 * \attention Errors during the startup test mean that the a safe operation of the digital outputs may \b not possible.
 *            Please refer to \ref doc_ref "[FAM-SM]".
 *
 * \attention The status #TT_S_DOP_STARTUP_SHORT_BAT is especially dangerous because:
 *            - The load connected to the digital output may be activated unintentionally.
 *            - Outputs that are connected to a safety switch compromise its operation if there is a short-to-battery
 *              condition because the output switches are reverse conducting. If a short-to-battery condition is
 *              detected on any output, no matter if it is used for safety-related purposes or not, it is recommended
 *              to enter the safe state. Please refer to \ref doc_ref "[FAM-SM]".
 *
 * The application must decide how to proceed in case of errors. If an error can be tolerated in the current driving
 * cycle, the application calls the function #IoDopStatusReset to \e acknowledge the error on the digital output pin.
 *
 * Once acknowledged, the pin behaves as if the startup tests completed normally: In case #IoDopSet has been called
 * before the error has been acknowledged by the application, the last value passed to #IoDopSet is immediately applied
 * by the I/O Driver. If #IoDopSet has not been called before, the output remains \b off.
 *
 * ## Safety switches ##
 *
 * Digital outputs that are connected to a safety switch will report the status #TT_S_DOP_PWR_OFF in case the safety
 * switch is disabled, e.g., due to an error during the startup test, or if the safety switch has been disabled by the
 * application.
 *
 *
 * Ownership
 * =========
 *
 * \trace{9947082, Specification} \sis
 * The I/O Digital Output (DOP) subsystem uses \ref io_drv_docs_owner "implicit and explicit ownership" to ensure
 * freedom from interference for DOPs.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - DOP_HS_4A
 * - DOP_LS_4A
 *
 * \trace{8123843, Specification} \process
 * \e IoDop is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_DOP_H_FILE
#define IO_DOP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtDop.h"
#include "TtError.h"
#include "TtPin.h"
#include "TtStatus.h"
#include "UcmFifoTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5225065, Comment}
 * \brief Buffer size of UCM FIFO used for sending the output value to the I/O Driver task.
 *
 * \note The size is one byte for the FIFO and one byte for internal processing.
 */
#define IO_DOP_OUTPUT_VALUE_BUFFER_SIZE (1U + 1U)

/**
 * \tracehead{5163666, Comment}
 * \brief DOP UCM producer type.
 *
 * Each pin that has been initialized for DOP has an assigned UCM producer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user. For #IoDopDeInit and #IoDopSet, the pin is passed together with the corresponding UCM producer.
 *
 * \note UCM data objects replace OS mechanisms for better performance. It must be located in the protected context of
 *       the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    /** \tracehead{9947084, Comment} DOP UCM producer data. */
    struct
    {
        UcmFifoProducerType producer;                    /**< UCM producer instance. */
        boolean buffer[IO_DOP_OUTPUT_VALUE_BUFFER_SIZE]; /**< UCM FIFO buffer for output value. */
    } outputValue;
    TtPinType pin; /**< UCM producer referred ECU pin. */
} IoDopUcmType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5163668, Specification} \sis
 * \brief Initializes a pin as digital output.
 *
 * For low-side outputs this function configures default period time of 10 ms for the current measurement. For any
 * other setting the function #IoDopPeriodInit must be used.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given ECU pin and establishes the
 *      communication channel between the \e IoDop and the \e IoDrv subsystems.
 *
 * \param [in] pin   ECU connector pin from one of the following pin groups:
 *                   - \ref tt_dop_hs_4a_cs_lpo
 *                   - \ref tt_dop_hs_4a_cs_fm
 *                   - \ref tt_dop_ls_4a_cm
 *                   - \ref tt_dop_ls_4a_cs
 * \param [in]  cfg  Digital output configuration. See #TtDopCfgType.
 * \param [out] ucm  Com-channel for communication with the I/O Driver task, see #IoDopUcmType.
 *
 * \return #TtErrorType
 *
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_SEQUENCE_ERROR       Precondition for initialization not fulfilled (see below) or the startup
 *                                    test has already been executed (#IoEcuInitComplete has already been called).
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized or the ECU initialization function
 *                                    (i.e. #IoEcuInit) has not been called before.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * Depending on the ECU variant, pins of the group \ref tt_dop_hs_4a_cs_lpo can be affected by the supply configuration
 * as explained on the page \ref tt_ssp_lpo_supply. For these pins the supply must be configured to battery voltage for
 * this \e DOP_x mode. If the supply setting is not configured to battery voltage, this function returns
 * #TT_E_SEQUENCE_ERROR. In case of success this initialization function locks the supply setting to battery voltage.
 * See also, #IoSspLpoSupplySet.
 *
 * If a low-side output is given in \e cfg.rsoPin as application managed redundant shut-off path, this pin must
 * be initialized in advance, i.e., the corresponding initialization function must be called before this function.
 * If the associated \e cfg.rsoPin is has not been initialized yet, this function returns #TT_E_SEQUENCE_ERROR.
 *
 * Diagnostics for digital outputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note For more information about the accuracy of the current measurement for high-side digital outputs refer to the
 *       dedicated section on \ref tt_dop_cm "Current measurement for DOPs".
 *
 * \note If a pin has been initialized for a certain \e cfg.rsoPin before, it is \b not possible to change the
 *       \e cfg.rsoPin when reinitializing the pin (any other parameter in \e cfg may be changed). Consider the
 *       following call sequence:
 *       - The \e pin is initialized using #IoDopInit for a given \e cfg.rsoPin.
 *       - After #IoEcuInitComplete has been called, the pin is deinitialized using #IoDopDeInit.
 *       - In the next call to #IoDopInit, the same value for \e cfg.rsoPin must be used.
 *       - For any other value, this function returns #TT_E_INVALID_PARAMETER.
 */
TtErrorType IoDopInit(TtPinType pin, TtDopCfgType const *const cfg, IoDopUcmType *const ucm);

/**
 * \tracehead{6040984, Specification} \sis
 * \brief Initializes a low-side pin as digital output and configures the period time for current measurement.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given ECU pin and establishes the
 *      communication channel between the \e IoDop and the \e IoDrv subsystems.
 *
 * \param [in]  pin  ECU connector pin from one of the following pin groups:
 *                   - \ref tt_dop_ls_4a_cm
 * \param [in]  cfg  Digital output configuration. See #TtDopPeriodCfgType.
 * \param [out] ucm  Com-channel for communication with the I/O Driver task, see #IoDopUcmType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  Pin has been initialized already.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized or the ECU initialization function
 *                                    (i.e. #IoEcuInit) has not been called before.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * Diagnostics for digital outputs are executed cyclically. The time configured in \e cfg.statusStickyTime must be a
 * multiple of the cycle time of the diagnostics (refer to \ref io_drv_cycle_times) or this function returns
 * #TT_E_INVALID_PARAMETER.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The current measurement of digital low-side outputs used in combination with high-side PWM outputs must be
 *       tuned to the period time set for the PWM output. Otherwise the current measurement will produce wrong
 *       measurement values.
 */
TtErrorType IoDopPeriodInit(TtPinType pin, TtDopPeriodCfgType const *const cfg, IoDopUcmType *const ucm);

/**
 * \tracehead{5163670, Specification} \sis
 * \brief Deinitializes the given DOP pin.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize the given ECU pin and tears down the
 *      communication channel between the \e IoLpo and the \e IoDrv subsystems.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_dop_hs_4a_cs_lpo
 *                  - \ref tt_dop_hs_4a_cs_fm
 *                  - \ref tt_dop_ls_4a_cm
 *                  - \ref tt_dop_ls_4a_cs
 * \param [in] ucm  Com-channel assigned to the parameter \e ucm for \e pin in the call to \e IoDop[Period]Init.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_SEQUENCE_ERROR     The startup phase has been triggered using #IoEcuInitComplete but has not been
 *                                  completed yet.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the pin.
 *                                  See also, \ref io_pin_ownership.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * This function also returns #TT_E_INVALID_PARAMETER in case \e pin is a valid ECU connector pin but the \e ucm is not
 * associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDopDeInit(TtPinType pin, IoDopUcmType *const ucm);

/**
 * \tracehead{5163672, Specification} \sis
 * \brief Sets the output value of the given DOP pin.
 *
 * \par OS mechanism
 *      For better performance this function sends the output value via a UCM data object to the I/O Driver task.
 *
 * \param [in]  pin          ECU connector pin from one of the following pin groups:
 *                           - \ref tt_dop_hs_4a_cs_lpo
 *                           - \ref tt_dop_hs_4a_cs_fm
 *                           - \ref tt_dop_ls_4a_cm
 *                           - \ref tt_dop_ls_4a_cs
 * \param [in]  outputValue  Output value:
 *                           - #TT_FALSE: Output is set to \e low.
 *                           - #TT_TRUE:  Output is set to \e high.
 * \param [out] ucm          Com-channel assigned to parameter \e pin through #IoDopInit or #IoDopPeriodInit call.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The function has been called too often. Digital outputs can be updated with
 *                                  the update rate specified in \ref io_drv_cycle_times.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e pin is a valid ECU connector pin but the \e ucm is not associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note No ownership checks are performed by this function. It is assumed that only the owning task has write access
 *       to the \e ucm data object. For any task that is not the owner, calling this function with the correct \e ucm
 *       object will lead to a memory access violation and therefore to a trap.
 *
 * \attention As outlined in the \ref io_dop_operation "section on the digital output operation", this function stores
 *            the new target state. If called before the completion of the startup tests this new target state will be
 *            immediately applied if the startup test was successful or after the application acknowledges startup test
 *            errors using #IoDopStatusReset.
 */
TtErrorType IoDopSet(TtPinType pin, boolean outputValue, IoDopUcmType *const ucm);

/**
 * \tracehead{5231251, Specification} \sis
 * \brief Retrieves the measured current in mA of the given DOP pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin         ECU connector pin from one of the following pin groups:
 *                         - \ref tt_dop_hs_4a_cs_lpo
 *                         - \ref tt_dop_hs_4a_cs_fm
 *                         - \ref tt_dop_ls_4a_cm
 *                         - \ref tt_dop_ls_4a_cs
 * \param [out] current    Current in mA.
 * \param [out] timestamp  Timestamp in ms. [optional]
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
 * \note For more information about the accuracy and method used for the current measurement refer to the dedicated
 *       section on \ref tt_dop_cm "Current measurement for DOPs".
 */
TtErrorType IoDopCurrentGet(TtPinType pin, uint32 *const current, uint32 *const timestamp);

/**
 * \tracehead{5163676, Specification} \sis
 * \brief Resets permanent status values determined during startup or runtime.
 *
 * The following status values can be reset:
 * - #TT_S_DOP_STARTUP_SHORT_GND
 * - #TT_S_DOP_STARTUP_OPEN_LOAD
 * - #TT_S_DOP_STARTUP_SHORT_BAT
 * - #TT_S_DOP_STARTUP_SHORT_OTHER
 * - #TT_S_DOP_STARTUP_RSO
 * - #TT_S_DOP_PROT_REENABLE
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to reset the status of the given ECU pin.
 *
 * \param [in]  pin            ECU connector pin from one of the following pin groups:
 *                             - \ref tt_dop_hs_4a_cs_lpo
 *                             - \ref tt_dop_hs_4a_cs_fm
 *                             - \ref tt_dop_ls_4a_cm
 *                             - \ref tt_dop_ls_4a_cs
 * \param [out] overloadCount  Number of occurred overloads [optional]. Up to 10 overloads can be reset. With the 11th
 *                             overload, the returned value is 11 and the returned error code is #TT_E_SEQUENCE_ERROR.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     No permanent status value present (reset impossible).
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 *
 * The output parameter \e overloadCount, if provided, is also set to the number of occurred overloads if this
 * function returns #TT_E_SEQUENCE_ERROR. Thus, even if it is not possible to reset the status this function provides
 * the number of overloads.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoDopStatusGet,
 *       and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a single message to
 *       reset a specific status value does not increase the OS overhead noticeably, however, cyclically calling this
 *       function does. See also, \ref doc_ref "[FAM-SWM]".
 */
TtErrorType IoDopStatusReset(TtPinType pin, uint8 *const overloadCount);

/**
 * \tracehead{5163678, Specification} \sis
 * \brief Retrieves the status of the given DOP pin.
 *
 * Refer to the \ref tt_dop_diag "section on diagnosis for DOPs" for additional information about available status
 * values depending on the output state.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_UNKNOWN:
 *            Status could not be determined.
 *      - #TT_S_DOP_STARTUP:
 *            The DOP driver is in the startup state waiting for the completion of the startup tests. User control over
 *            the digital outputs is disabled.
 *      - #TT_S_DOP_STARTUP_SHORT_GND:
 *            Short-to-ground detected during startup tests.
 *      - #TT_S_DOP_STARTUP_OPEN_LOAD:
 *            Open-load detected during startup tests.
 *      - #TT_S_DOP_STARTUP_SHORT_BAT:
 *            Short-to-battery detected during startup tests.
 *      - #TT_S_DOP_STARTUP_SHORT_OTHER:
 *            Short to other signal source detected during startup tests.
 *      - #TT_S_DOP_STARTUP_RSO:
 *            Startup test for Redundant Shut-Off path failed.
 *      - #TT_S_DOP_PROT_ACTIVE:
 *            Pin is disabled due to overload protection. Overload protection is active, but protection reset is not
 *            yet possible.
 *      - #TT_S_DOP_PROT_REENABLE:
 *            Pin is disabled due to overload protection. Protection reset is now possible by calling
 *            #IoDopStatusReset.
 *      - #TT_S_DOP_PROT_PERMANENT_OFF:
 *            Pin is disabled due to overload protection. Protection reset is not possible any more.
 *      - #TT_S_DOP_SHORT_GND:
 *            Short-to-ground detected. For \b high-side DOP pins, this value is superseded by the status
 *            #TT_S_DOP_PROT_ACTIVE.
 *      - #TT_S_DOP_SHORT_BAT:
 *            Short-to-battery detected. For \b low-side DOP pins, this value is superseded by the status
 *            #TT_S_DOP_PROT_ACTIVE.
 *      - #TT_S_DOP_OPEN_LOAD:
 *            Open-load detected.
 *      - #TT_S_DOP_PWR_OFF:
 *            The power to the digital output has been disabled.
 *      - #TT_S_DOP_BUSY:
 *            Diagnosis is not yet running since the output signal recently changed, the I/O Driver is applying an
 *            internal settling timeout. Refer to the \ref tt_dop_diag "section on diagnosis for DOPs".
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin      ECU connector pin from one of the following pin groups:
 *                      - \ref tt_dop_hs_4a_cs_lpo
 *                      - \ref tt_dop_hs_4a_cs_fm
 *                      - \ref tt_dop_ls_4a_cm
 *                      - \ref tt_dop_ls_4a_cs
 * \param [out] status  DOP status.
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
 * \note The cycle time of the diagnostics specified in \ref io_drv_cycle_times also applies to the diagnosis of DOPs.
 *       To detect sporadic values, the application must call this function within the specified cycle time or use the
 *       status sticky time configuration in #IoDopInit or #IoDopPeriodInit.
 *
 * \note The sticky time for status values configured during initialization (parameter \e cfg.statusStickyTime)
 *       affects the following status values:
 *       - #TT_S_DOP_SHORT_GND
 *       - #TT_S_DOP_SHORT_BAT
 *       - #TT_S_DOP_OPEN_LOAD
 *
 * \attention The following values for \e status \b must be acknowledged using #IoDopStatusReset to continue operation
 *            after a failed startup test (refer to the \ref io_dop_operation "digital output operation"):
 *            - #TT_S_DOP_STARTUP_SHORT_GND
 *            - #TT_S_DOP_STARTUP_OPEN_LOAD
 *            - #TT_S_DOP_STARTUP_SHORT_BAT
 *            - #TT_S_DOP_STARTUP_SHORT_OTHER
 *            If any of the above values is reported after the startup tests are run then the digital output remains
 *            disabled until the status has been acknowledged using #IoDopStatusReset. Please notice that the digital
 *            output might still be on, e.g., in case of #TT_S_DOP_STARTUP_SHORT_BAT or #TT_S_DOP_STARTUP_SHORT_OTHER.
 *            It is the software integrators responsibility to decide for an error reaction. Refer to the
 *            \ref doc_ref "[FAM-SM]".
 *
 * \attention For the following status values the control signal for the digital output is disabled. In case the output
 *            stage is damaged (internal short), the output might still be on! Only if #IoAdcVinGet reports a voltage
 *            level that does not actuate the load, the application can assume the output is switched off:
 *            - #TT_S_DOP_PROT_ACTIVE
 *            - #TT_S_DOP_PROT_REENABLE
 *            - #TT_S_DOP_PROT_PERMANENT_OFF
 */
TtErrorType IoDopStatusGet(TtPinType pin, TtStatusType *const status);

/**
 * \tracehead{8123845, Specification} \sis
 * \brief Checks the status of the given UCM communication channel.
 *
 * \par OS mechanism
 *      This function directly evaluates the given parameters, no communication with the I/O Driver is necessary.
 *
 * \param [in]  pin      ECU connector pin from one of the following pin groups:
 *                       - \ref tt_dop_hs_4a_cs_lpo
 *                       - \ref tt_dop_hs_4a_cs_fm
 *                       - \ref tt_dop_ls_4a_cm
 *                       - \ref tt_dop_ls_4a_cs
 * \param [in]  ucm      Com-channel assigned to the parameter \e ucm for \e pin in the call to \e IoDop[Period]Init.
 * \param [out] isEmpty  Status of the given Com-channel FIFO:
 *                       - #TT_TRUE:  The FIFO is empty.
 *                       - #TT_FALSE: The FIFO is not empty.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoDopUcmFifoCheck(TtPinType pin, IoDopUcmType const *const ucm, boolean *const isEmpty);

#ifdef __cplusplus
}
#endif

#endif /* IO_DOP_H_FILE */
