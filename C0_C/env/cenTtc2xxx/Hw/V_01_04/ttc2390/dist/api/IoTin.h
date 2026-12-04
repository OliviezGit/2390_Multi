/**
 * \file IoTin.h
 *
 * \brief I/O Timer Input (TIN) subsystem.
 *
 *
 * ECU initialization
 * ==================
 *
 * TINs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to
 * initialize and use a TIN independent of the ECU state.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10601734, Specification} \sis
 * The I/O Timer Input (TIN) subsystem implements the following \ref io_drv_docs_owner "ownership" mechanisms:
 *
 * - The I/O functions \e TIN_PWD and \e TIN_PWD_CL use \b implicit and \b explicit ownership.
 * - The I/O functions \e TIN_INC and \e TIN_CNT use \b explicit ownership.
 *
 * \note Implicit ownership is used for \e TIN_PWD and \e TIN_PWD_CL since the measurement values are buffered in the
 *       UCM provided by the application and a call to #IoTinPwdGet is therefore consuming the measurement results.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - TIN_PWD
 * - TIN_PWD_CL
 * - TIN_INC
 * - TIN_CNT
 *
 * \trace{8566930, Specification} \process
 * \e IoTin is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_TIN_H_FILE
#define IO_TIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtPin.h"
#include "TtPull.h"
#include "TtStatus.h"
#include "TtTin.h"
#include "UcmFifoTypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{5346632, Comment}
 * \brief TIN UCM consumer type.
 *
 * Each pin that has been initialized for TIN has an assigned UCM consumer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user. For #IoTinDeInit and #IoTinPwdGet, the pin is passed together with the corresponding UCM consumer.
 *
 * \note UCM data objects replace OS mechanisms for better performance. It must be located in the protected context of
 *       the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    UcmFifoConsumerType tinPwdConsumer; /**< UCM consumer instance. */
    TtPinType pin;                      /**< ECU connector pin. */
} IoTinPwdUcmType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5346634, Specification} \sis
 * \brief Initializes the given pin as TIN for period and pulse-width measurement.
 *
 * This function initializes the timer input measurement and configures the pull resistors. Until the pull resistor
 * configuration has been applied the measurement does not deliver any values. The function #IoTinStatusGet reports
 * the status #TT_S_TIN_BUSY until the input is ready.
 *
 * This function can also be used to initialize the period and pulse-width measurement on the \b secondary input
 * (_pinB_) of an incremental encoder which has been initialized using #IoTinIncInit. In this case, the pull resistor
 * configuration \e cfg.pull is ignored, i.e., the pull configuration remains unchanged when initializing the period and
 * pulse-width measurement for the secondary input.
 *
 * The absolute voltage measurement mode \e ADC_VIN_x is automatically initialized for the given \e pin. Therefore,
 * after a successful call to this function it is also possible to call #IoAdcVinGet for the given \e pin to read the
 * absolute voltage at the input.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given ECU pin and establishes the
 *      communication channel between the \e IoTin and the \e IoDrv subsystems.
 *
 * \param [in] pin   ECU connector pin from one of the following pin groups:
 *                   - \ref tt_tin_cl
 *                   - \ref tt_tin_sent
 * \param [in]  cfg  Timer input configuration. See #TtTinPwdCfgType.
 * \param [out] ucm  Com-channel for communication with driver task, see #IoTinPwdUcmType.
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
 * This function also returns #TT_E_ALREADY_INITIALIZED in case the passed \e ucm object is already initialized.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoTinPwdInit(TtPinType pin, TtTinPwdCfgType const *const cfg, IoTinPwdUcmType *const ucm);

/**
 * \tracehead{5346636, Specification} \sis
 * \brief Gets the period and pulse width of the given pin.
 *
 * The samples are provided in ticks and must be interpreted according to the timer resolution \e cfg.resolution that
 * has been passed to #IoTinPwdInit for the provided \e pin.
 *
 * The interpretation of the pulse width value (pulse width of _ON_ or _OFF_ time) is based on the polarity
 * \e cfg.polarity that has been passed to #IoTinPwdInit for the provided \e pin.
 *
 * The output parameter \e resultBuffer is not modified in case \e inProgress is #TT_TRUE; the driver only writes
 * new measurement results to the buffer.
 *
 * The output parameter \e resultBuffer is not modified in case \e inProgress is #TT_TRUE; the driver only writes
 * new measurement results to the buffer. The parameter \e inProgress remains #TT_TRUE indefinitely in case the input
 * signal is stuck. The driver automatically starts a measurement once it detects next rising or falling edge,
 * depending on the configured polarity \e cfg.polarity that has been passed to #IoTinPwdInit for the provided \e pin.
 *
 * \par Measurements
 *      The I/O Driver will only update the measurement results in the UCM if it is empty, i.e., if the application
 *      software has called this function to retrieve the last available result. If a new result is available but the
 *      application did not read the last value from the UCM, the result is \b dropped by the I/O Driver since it
 *      cannot write the new result to the UCM. It is therefore not possible to use a single call to this function to
 *      sporadically read measurement results. See also, the note below.
 *
 * \par OS mechanism
 *      The values are read using the UCM data object, no OS mechanism is used.
 *
 * \param [in]  pin           ECU connector pin from one of the following pin groups:
 *                            - \ref tt_tin_cl
 *                            - \ref tt_tin_sent
 * \param [out] resultBuffer  Buffer containing period time and pulse-width samples.
 * \param [out] ucm           Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoTinPwdInit.
 * \param [out] inProgress    Status of the measurement: [optional]
 *                            - #TT_TRUE:  Measurement is pending (no new measurement result available).
 *                            - #TT_FALSE: Measurement result available.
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
 * \note The size of \e resultBuffer must match the number of samples configured using \e cfg.captureCount
 *       in the call to #IoTinPwdInit.
 *
 * \note Overflows of the measurement timer are handled internally, the driver always provides valid measurement
 *       results, i.e., the measurements are always correct. It is, however, up to the application to detect signal
 *       timeouts and to perform plausibility checks for the measured values.
 *
 * \note If the \e resultBuffer is aligned to the CPU byte alignment boundary for double-words #TT_CPU_DWORD_ALIGN,
 *       then the result is copied using a double-word copy operation, which is twice as fast as a normal word
 *       copy. Passing a buffer that is not #TT_CPU_DWORD_ALIGN byte aligned leads to a normal (slow) copy operation.
 *
 * \note No ownership checks are performed by this function. It is assumed that only the owning task has write access
 *       to the \e ucm data object. For any task that is not the owner, calling this function with the correct \e ucm
 *       object leads to a memory access violation and therefore to a trap.
 *
 * \note To ensure that the application software always reads the most recent measurement result this function must
 *       be called with a cycle time that is equal or less than the configured cycle time for the dedicated timer inputs
 *       \e cfg.cycleTimes.tin in the I/O Driver configuration #IoDrvInitType passed to #IoDrvInit. If the user task is
 *       triggered using the event #IO_DRV_EVT_EOC_1MS, then a new result is available after every \e n-th event, where
 *       _n_ is the configured cycle time \e cfg.cycleTimes.tin, since the event mechanism ensures that the user task is
 *       always triggered \e after all results have been processed by the I/O Driver.
 */
TtErrorType IoTinPwdGet(
    TtPinType pin, TtTinResultType *const resultBuffer, IoTinPwdUcmType *const ucm, boolean *const inProgress);

/**
 * \tracehead{6039466, Specification} \sis
 * \brief Initializes the given pin as TIN in counter mode.
 *
 * This function initializes the timer input measurement and configures the pull resistors. Pull resistor settings are
 * not immediate, it is therefore not possible to immediately read results. The function #IoTinStatusGet will report
 * the status #TT_S_TIN_BUSY until the pull resistor configuration is active. Only once the configuration has been
 * applied it is possible to use #IoTinCntGet to read the counter value.
 *
 * The absolute voltage measurement mode \e ADC_VIN_x is automatically initialized for the given \e pin. Therefore,
 * after a successful call to this function it is also possible to call #IoAdcVinGet for the given \e pin to read the
 * absolute voltage at the input.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_tin_cl
 *                  - \ref tt_tin_sent
 * \param [in] cfg  Counter input configuration, see #TtTinCntCfgType.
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
 * For any task that is not the owner of the pin, the return code #TT_E_NOT_THE_OWNER is provided if the pin has
 * already been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoTinCntInit(TtPinType pin, TtTinCntCfgType const *const cfg);

/**
 * \tracehead{6039468, Specification} \sis
 * \brief Gets the counter value.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin      ECU connector pin from one of the following pin groups:
 *                       - \ref tt_tin_cl
 *                       - \ref tt_tin_sent
 * \param [out] counter  Counter value (counts from 0 to 2^24 - 1 and wraps around at the maximum).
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
TtErrorType IoTinCntGet(TtPinType pin, uint32 *const counter);

/**
 * \tracehead{6039470, Specification} \sis
 * \brief Restarts the counter (resets the counter value to 0).
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pin  ECU connector pin from one of the following pin groups:
 *                  - \ref tt_tin_cl
 *                  - \ref tt_tin_sent
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized as counter input before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Unlike for the incremental encoder interface (cf. #IoTinIncSet) it is not possible to set the counter to a
 *       user defined start value, it is only possible to reset the counter to _0_.
 */
TtErrorType IoTinCntRestart(TtPinType pin);

/**
 * \tracehead{6039472, Specification} \sis
 * \brief Initializes the given pins as TINs in incremental encoder interface mode.
 *
 * This function initializes the timer input measurement and configures the pull resistors. Until the pull resistor
 * configuration has been applied the measurement delivers no values. The function #IoTinStatusGet reports the status
 * #TT_S_TIN_BUSY until the input is ready.
 *
 * The combination of ECU pins used for \e pinA and \e pinB is fixed and cannot be chosen freely. Refer to the
 * \ref tt_tin_inc_pin_pairs "ECU specific pin configuration" for details. Both parameters, \e pinA and \e pinB, must
 * be set to the correct pin pair.
 *
 * This function initializes both, \e pinA and \e pinB of the incremental encoder interface. The pull configuration
 * provided by \e pull is applied to both pins. For \e pinB the function #IoTinPwdInit can be called to initialize the
 * period and pulse-width measurement for the incremental encoder interface.
 *
 * The absolute voltage measurement mode \e ADC_VIN_x is automatically initialized for both \e pinA and \e pinB.
 * Therefore, after a successful call to this function it is also possible to call #IoAdcVinGet for either pin to read
 * the absolute voltage at the input.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pinA  ECU connector pin of the \b primary input (channel A) from one of the following pin groups:
 *                   - \ref tt_tin_cl
 *                   - \ref tt_tin_sent
 * \param [in] pinB  ECU connector pin of the \b secondary input (channel B) from one of the following pin groups:
 *                   - \ref tt_tin_cl
 *                   - \ref tt_tin_sent
 * \param [in] cfg   Incremental interface input configuration, see #TtTinIncCfgType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                   Everything OK.
 * \retval #TT_E_NULL_POINTER         Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER    Invalid parameter has been passed.
 * \retval #TT_E_ALREADY_INITIALIZED  At least one of \e pinA or \e pinB is already initialized.
 * \retval #TT_E_NOT_INITIALIZED      Driver tasks have not been initialized.
 * \retval #TT_E_RESOURCE_LIMIT       Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS       The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER        The calling task is not the owner and is not allowed to initialize the pin.
 *                                    See also, \ref io_pin_ownership.
 *
 * For any task that is not the owner of the pin, the return code #TT_E_NOT_THE_OWNER is provided if the pin has
 * already been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Use the function #IoTinIncPairGet to programmatically retrieve the corresponding pair pin of the interface.
 *
 * \attention It is important to set the primary and secondary channel for the correct ECU connector pin: Switching
 *            the pin pair results in the wrong counting direction.
 */
TtErrorType IoTinIncInit(TtPinType pinA, TtPinType pinB, TtTinIncCfgType const *const cfg);

/**
 * \tracehead{8848764, Specification} \sis
 * \brief Retrieves the pin pair for a TIN in incremental encoder mode.
 *
 * This function can also be called before #IoTinIncInit to determine the primary and secondary channels
 * programmatically.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pinAorB  ECU connector pin from one of the following pin groups:
 *                      - \ref tt_tin_cl
 *                      - \ref tt_tin_sent
 * \param [out] pinA   ECU connector pin that is the \b primary input (channel A). [optional]
 * \param [out] pinB   ECU connector pin that is the \b secondary input (channel B). [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention It is important to set the primary and secondary channel for the correct ECU connector pin: Switching
 *            the pin pair results in the wrong counting direction. This function is intended to be used by a
 *            middleware or additional abstraction layer only, it is highly recommended to always directly set the
 *            parameters \e pinA and \e pinB in the corresponding function calls.
 */
TtErrorType IoTinIncPairGet(TtPinType pinAorB, TtPinType *const pinA, TtPinType *const pinB);

/**
 * \tracehead{6039474, Specification} \sis
 * \brief Reads the counter value of the incremental encoder interface.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pinA      ECU connector pin of the \b primary input (channel A) from one of the following pin groups:
 *                       - \ref tt_tin_cl
 *                       - \ref tt_tin_sent
 * \param [out] counter  Counter value (counts from 0 to 2^24 - 1 and wraps around at the maximum or at 0).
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
 * \note If the phase shift between the primary (_pinA_) and secondary (_pinB_) channel of the incremental encoder
 *       is positive, then the counter counts up. If the phase shift is negative the counter counts down.
 */
TtErrorType IoTinIncGet(TtPinType pinA, uint32 *const counter);

/**
 * \tracehead{6039476, Specification} \sis
 * \brief Sets the counter value of the incremental encoder interface.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to perform the operation.
 *
 * \param [in] pinA     ECU connector pin of the \b primary input (channel A) from one of the following pin groups:
 *                      - \ref tt_tin_cl
 *                      - \ref tt_tin_sent
 * \param [in] counter  Counter value. Valid value in the range [0 .. 2^24 - 1].
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized as counter input before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoTinIncSet(TtPinType pinA, uint32 counter);

/**
 * \tracehead{9546310, Specification} \sis
 * \brief Resets permanent status values determined during runtime associated with the given TIN pin.
 *
 * The following status values can be reset:
 * - #TT_S_TIN_PROT_REENABLE
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to reset the status of the given ECU pin.
 *
 * \param [in]  pin            ECU connector pin from one of the following pin groups:
 *                             - \ref tt_tin_cl
 * \param [out] overloadCount  Number of occurred overloads [optional]. Up to 10 overloads can be reset. With the 11th
 *                             overload, the returned value is 11 and the returned error code is #TT_E_SEQUENCE_ERROR.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The status of the pin cannot be reset (e.g., protection reset impossible).
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to modify the pin.
 *
 * The output parameter \e overloadCount, if provided, is also set to the number of occurred overloads if this
 * function returns #TT_E_SEQUENCE_ERROR. Thus, even if it is not possible to reset the status this function provides
 * the number of overloads.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note This function is only relevant for timer inputs in current measurement mode (#E_TT_PULL_CURRENT_LOOP) since
 *       the status value #TT_S_TIN_PROT_REENABLE is only reported for that configuration.
 *
 * \note The function is supposed to be called only in case a resettable status value is reported by #IoTinStatusGet,
 *       and not cyclically. The function uses OS mechanisms to pass data to the driver. Sending a single message to
 *       reset a specific status value does not increase the OS overhead noticeably, however, cyclically calling this
 *       function does. See also, \ref doc_ref "[FAM-SWM]".
 */
TtErrorType IoTinStatusReset(TtPinType pin, uint8 *const overloadCount);

/**
 * \tracehead{7771401, Specification} \sis
 * \brief Returns the status of the given TIN pin.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *      - #TT_S_TIN_PROT_ACTIVE:
 *            Pin is disabled due to overload protection. Overload protection is active, but protection reset is not
 *            yet possible.
 *      - #TT_S_TIN_PROT_REENABLE:
 *            Pin is disabled due to overload protection. Protection reset is now possible by calling
 *            #IoTinStatusReset.
 *      - #TT_S_TIN_PROT_PERMANENT_OFF:
 *            Pin is disabled due to overload protection. Protection reset is not possible anymore.
 *      - #TT_S_TIN_BUSY:
 *            Input is being configured. Measurement is being paused.
 *      - #TT_S_TIN_DMA_ADDR:
 *            The DMA transactions responsible of reading the timer input values from the peripheral timer unit
 *            malfunctioned due to an address calculation failure. Once this status has been reported, the timer input
 *            must not be trusted anymore. In case the timer input is used for a safety-related purpose it is highly
 *            recommended to activate the safe state.
 *      - #TT_S_TIN_DMA_TRL:
 *            A DMA transfer has been triggered before the previous one could be finished. At least one measurement
 *            sample has been lost. This status value indicates that the DMA controller is not able to finish the
 *            transfers for the given timer input in time. Single measurement values of the \e resultBuffer provided
 *            by #IoTinPwdGet are still correct but they don't represent consecutive signal periods anymore.
 *      - #TT_S_TIN_FM_FAULT:
 *            Severe malfunction detected in the TIN measurement mechanism. It is required to deactivate all mission
 *            paths related to the affected input on the fist occurrence of this fault. It is furthermore highly
 *            recommended to trigger the safe state since the cause of this status value is likely a HW fault.
 *
 *      Only the pin groups \ref tt_tin_cl and \ref tt_tin_sent report the following status values for the primary pin
 *      of an incremental encoder interface pin pair:
 *      - #TT_S_TIN_FM_FAULT
 *
 *      Only the pin groups \ref tt_tin_cl and \ref tt_tin_sent report the following status values in case the parameter
 *      \e  cfg.captureCount of function #IoTinPwdInit has been set to a value greater _1_:
 *      - #TT_S_TIN_DMA_ADDR
 *      - #TT_S_TIN_DMA_TRL
 *
 *      Only the pin group \ref tt_tin_cl reports the following status values:
 *      - #TT_S_TIN_PROT_ACTIVE
 *      - #TT_S_TIN_PROT_REENABLE
 *      - #TT_S_TIN_PROT_PERMANENT_OFF
 *
 * \par OS mechanism
 *      The status value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin     ECU connector pin from one of the following pin groups:
 *                      - \ref tt_tin_cl
 *                      - \ref tt_tin_sent
 * \param [out] status  TIN status.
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
TtErrorType IoTinStatusGet(TtPinType pin, TtStatusType *const status);

/**
 * \tracehead{6039478, Specification} \sis
 * \brief Deinitializes the given TIN pin.
 *
 * For timer inputs initialized using #IoTinIncInit either of \e pinA or \e pinB can be used to deinitialize the
 * incremental encoder, i.e., both pins are deinitialized by a call to this function. If the secondary pin
 * has also been initialized using #IoTinPwdInit, this function also deinitializes the period and pulse-width
 * measurement; therefore an additional call to this function is \b not necessary. The parameter \e ucm must
 * contain a valid pointer in this case.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize the given ECU pin and, if used, tears down the
 *      communication channel between the \e IoTin and the \e IoDrv subsystems.
 *
 * \param [in]  pin  ECU connector pin from one of the following pin groups:
 *                   - \ref tt_tin_cl
 *                   - \ref tt_tin_sent
 * \param [out] ucm  Com-channel for communication with driver task. [optional]
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
 * \retval #TT_E_NOT_THE_OWNER      The calling task is not the owner and is not allowed to deinitialize the pin.
 *                                  See also, \ref io_pin_ownership.
 *
 * The parameter \e ucm is must be passed for all pin functions that use an UCM, i.e., pins initialized
 * using #IoTinPwdInit.
 *
 * If #IoTinPwdInit has been called to initialize the period and pulse-width measurement on the \b secondary input
 * pin of an incremental interface, the corresponding \e ucm must also be provided when deinitializing the pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoTinDeInit(TtPinType pin, IoTinPwdUcmType *const ucm);

#ifdef __cplusplus
}
#endif

#endif /* IO_TIN_H_FILE */
