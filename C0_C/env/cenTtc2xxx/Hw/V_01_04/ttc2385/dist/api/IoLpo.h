/**
 * \file IoLpo.h
 *
 * \brief I/O Low Power Output (LPO) subsystem.
 *
 * The I/O subsystem LPO handles the output for low power output pins. It also offers an output protection against
 * current overload.
 *
 *
 * ECU initialization
 * ==================
 *
 * LPOs are \b not affected by the configuration passed to #IoEcuInit. Therefore, it is \b always possible to
 * initialize and use an LPO independent of the ECU state.
 *
 *
 * Ownership
 * =========
 *
 * \trace{10329378, Specification} \sis
 * The I/O Low Power Output (LPO) subsystem uses \ref io_drv_docs_owner "implicit and explicit ownership" to ensure
 * freedom from interference for LPOs.
 * \endtrace
 *
 *
 * I/O functions
 * =============
 *
 * This I/O subsystem covers the following I/O functions:
 * - LPO_PVG
 * - LPO_VOUT
 * - LPO_VOUT_LP
 * - LPO_ESO
 *
 * \trace{8566030, Specification} \process
 * \e IoLpo is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_LPO_H_FILE
#define IO_LPO_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtLpo.h"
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
 * \tracehead{5194042, Comment}
 * \brief Buffer size of UCM FIFO used for sending the duty cycle to the I/O Driver task.
 *
 * \note The size is one byte for the FIFO and one byte for internal processing.
 */
#define IO_LPO_DUTY_CYCLE_BUFFER_SIZE (1U + 1U)

/**
 * \tracehead{5194052, Comment}
 * \brief LPO UCM producer type.
 *
 * Each pin that has been initialized for LPO has an assigned UCM producer. The caller must reserve memory for the
 * struct, but the contents are handled by the I/O Driver internally. Variables of this type must not be modified
 * by the user. For #IoLpoDeInit and #IoLpoDutyCycleSet, the pin is passed together with the corresponding UCM producer.
 *
 * \note UCM data objects replace OS mechanisms for better performance. They must be located in the protected context
 *       of the task that controls the output and not be accessed by any other task.
 */
typedef struct
{
    /** \tracehead{9474726, Comment} LPO UCM producer data. */
    struct
    {
        UcmFifoProducerType producer;                 /**< UCM producer instance. */
        uint16 buffer[IO_LPO_DUTY_CYCLE_BUFFER_SIZE]; /**< UCM FIFO buffer for setting the duty cycle. */
    } dutyCycle;

    TtPinType pin; /**< UCM producer referred ECU pin. */
} IoLpoUcmType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5194056, Specification} \sis
 * \brief Initializes the given pin as low power output.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to initialize the given ECU pin and establishes the
 *      communication channel between the \e IoLpo and the \e IoDrv subsystems.
 *
 * \param [in]  pin  ECU connector pin from one of the following pin groups:
 *                   - \ref tt_dop_hs_4a_cs_lpo
 *                   - \ref tt_eso_out
 * \param [in]  cfg  LPO mode configuration. See #TtLpoCfgType.
 * \param [out] ucm  Com-channel for communication with the I/O Driver task, see #IoLpoUcmType.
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
 * This function returns #TT_E_ALREADY_INITIALIZED also in case the passed \e ucm object is already initialized.
 *
 * For any task that is not the owner of the pin, the error code #TT_E_NOT_THE_OWNER is returned if the pin has already
 * been initialized. #TT_E_ALREADY_INITIALIZED is only returned for the owning task.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note Additional information on the behavior in the mode #E_TT_LPO_MODE_VOUT is available in the following pages:
 *       - \ref tt_lpo_vout_fluct
 *       - \ref tt_ssp_lpo_supply
 */
TtErrorType IoLpoInit(TtPinType pin, TtLpoCfgType const *const cfg, IoLpoUcmType *const ucm);

/**
 * \tracehead{5194058, Specification} \sis
 * \brief Deinitializes the given LPO pin.
 *
 * \par OS mechanism
 *      This function sends a synchronous PXROS message to deinitialize the given ECU pin and tears down the
 *      communication channel between the \e IoLpo and the \e IoDrv subsystems.
 *
 * \param [in]  pin  ECU connector pin from one of the following pin groups:
 *                   - \ref tt_dop_hs_4a_cs_lpo
 *                   - \ref tt_eso_out
 * \param [out] ucm  Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoLpoInit.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin or driver tasks have not been initialized before.
 * \retval #TT_E_RESOURCE_LIMIT     Not enough memory available in the default object pool or memory class.
 * \retval #TT_E_ILLEGAL_ACCESS     The calling task does not have access to the default object pool or memory class.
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
TtErrorType IoLpoDeInit(TtPinType pin, IoLpoUcmType *const ucm);

/**
 * \tracehead{5194060, Specification} \sis
 * \brief Sets the duty cycle of the given LPO pin.
 *
 * \par Ownership
 *      No ownership checks are performed by this function. It is assumed that only the owning task has write access
 *      to the \e ucm data object. For any task that is not the owner, calling this function with the correct \e ucm
 *      object will lead to a memory access violation and therefore to a trap.
 *
 * \par OS mechanism
 *      For better performance this function sends the duty cycle via a UCM data object to the I/O Driver task.
 *
 * \param [in]  pin        ECU connector pin from one of the following pin groups:
 *                         - \ref tt_dop_hs_4a_cs_lpo
 *                         - \ref tt_eso_out
 * \param [in]  dutyCycle  Duty cycle in digits, range [0, 0xFFFF] (for 0% to 100%).
 * \param [out] ucm        Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoLpoInit.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The function has been called too many times in succession. Minimum time between
 *                                  two calls must match the update rate specified in \ref io_drv_cycle_times. The
 *                                  duty cycle has not be taken over by the driver task.
 *
 * This function also returns #TT_E_NOT_INITIALIZED in case the passed \e ucm object is uninitialized.
 *
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e pin is a valid ECU connector pin but the \e ucm is not associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLpoDutyCycleSet(TtPinType pin, uint16 dutyCycle, IoLpoUcmType *const ucm);

/**
 * \tracehead{5194064, Specification} \sis
 * \brief Resets permanent status values determined during startup or runtime associated with the given LPO pin.
 *
 * \par OS mechanism
 *      No OS mechanism or UCM data object is used.
 *
 * \param [in]  pin            ECU connector pin from one of the following pin groups:
 *                             - \ref tt_dop_hs_4a_cs_lpo
 *                             - \ref tt_eso_out
 * \param [out] overloadCount  Number of occurred overloads [optional]. This parameter is set to \e 0
 *
 * \return #TtErrorType
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 * \retval #TT_E_SEQUENCE_ERROR     The status of the pin cannot be reset.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention This function is being provided for compatibility reasons to older SW versions and will be removed in the
 *            future. It is without function and, if the passed parameters are correct, reports #TT_E_SEQUENCE_ERROR at
 *            all times since there is no status to reset.
 */
TtErrorType IoLpoStatusReset(TtPinType pin, uint8 *const overloadCount);

/**
 * \tracehead{5194066, Specification} \sis
 * \brief Retrieves the status of the given LPO pin.
 *
 * \par Status values
 *      The following values are reported for \e status:
 *      - #TT_S_OK:
 *            Everything OK.
 *
 * \par OS mechanism
 *      No OS mechanism or UCM data object is used.
 *
 * \param [in]  pin     ECU connector pin from one of the following pin groups:
 *                      - \ref tt_dop_hs_4a_cs_lpo
 *                      - \ref tt_eso_out
 * \param [out] status  LPO status.

 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 * \retval #TT_E_NOT_INITIALIZED    Pin has not been initialized before.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \attention This function is being provided for compatibility reasons to older SW versions and will be removed in the
 *            future. It is without function and, if the passed parameters are correct, reports #TT_E_OK at all times.
 */
TtErrorType IoLpoStatusGet(TtPinType pin, TtStatusType *const status);

/**
 * \tracehead{8566036, Specification} \sis
 * \brief Checks the status of the given UCM communication channel.
 *
 * \par OS mechanism
 *      This function directly evaluates the given parameters, no communication with the I/O Driver is necessary.
 *
 * \param [in]  pin      ECU connector pin from one of the following pin groups:
 *                       - \ref tt_dop_hs_4a_cs_lpo
 *                       - \ref tt_eso_out
 * \param [in]  ucm      Com-channel assigned to the parameter \e ucm for \e pin in the call to #IoLpoInit.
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
 * For performance reasons this function also returns #TT_E_INVALID_PARAMETER instead of #TT_E_NOT_INITIALIZED in
 * case \e pin is a valid ECU connector pin but the \e ucm is not associated with the given pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtErrorType IoLpoUcmFifoCheck(TtPinType pin, IoLpoUcmType const *const ucm, boolean *const isEmpty);

#ifdef __cplusplus
}
#endif

#endif /* IO_LPO_H_FILE */
