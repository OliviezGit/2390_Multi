/**
 * \file IoPin.h
 *
 * \brief I/O Pin subsystem.
 *
 * \trace{10477522, Specification} \sis
 * The I/O Pin subsystem implements the _excplicit ownership_ principles for subsystems using the #TtPinType
 * outlined in \ref io_drv_docs_owner.
 * \endtrace
 *
 *
 * \section io_pin_ownership I/O pin ownership concept
 *
 * For any given pin, the first task that successfully calls an initialization function for the pin claims its
 * \b ownership. Only this task is able to call additional initialization functions (see section
 * \ref io_pin_ownership_multiple below) and only this task is able to deinitialize the pin. For any other task
 * the de-/initialization functions return #TT_E_NOT_THE_OWNER.
 *
 * Ownership of a pin is released once the pin is deinitialized. Only then another task may call an initialization
 * function for the pin and thereby claim ownership.
 *
 *
 * \subsection io_pin_ownership_multiple Using multiple I/O functions
 *
 * For certain pins it is possible to call multiple initialization functions. E.g., for a pin of the group
 * \ref tt_dop_hs_4a_cs_lpo that is initialized using #IoLpoInit it is possible to subsequently call #IoAdcVinInit.
 * Since ownership is defined on a \b per-pin basis, any additional I/O function can only be initialized by the owning
 * task (e.g., #IoAdcVinInit for the previous example).
 *
 * To release the ownership, the owning task must call the deinitialization function for each I/O function. E.g., for
 * the above scenario, ownership of the pin is only released after both, #IoAdcDeInit and #IoLpoDeInit have been
 * called.
 *
 *
 * \subsection io_pin_ownership_ucm UCM and ownership
 *
 * Certain pin functions use the Userspace Communication Mechanism (Ucm), e.g., \e Set functions like
 * #IoPwmDutyCycleSet. This mechanism implements implicit ownership since only the task owning the UCM has access to the
 * memory area where the object is stored.
 *
 * For performance reason, ownership may not be checked \e explicitly by I/O Driver functions:
 *
 *   - A task that is not the owner does typically not know the location of the correct UCM. When passing an invalid UCM
 *     to the driver, the function returns #TT_E_INVALID_PARAMETER.
 *   - Any task that is not the owner must not have access to the memory where the UCM is stored, therefore, even when
 *     passing the correct reference to the UCM, freedom from interference is guaranteed by the MPU: A trap will be
 *     triggered once the driver attempts to write to the UCM.
 *
 * Only functions that explicitly check the ownership provide the return value #TT_E_NOT_THE_OWNER.
 *
 *
 * \trace{8566154, Specification} \process
 * \e IoPin is developed as a \b safety-related subsystem.
 * \endtrace
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef IO_PIN_H_FILE
#define IO_PIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtError.h"
#include "TtPin.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \tracehead{5393605, Specification} \sis
 * \brief Gets the pin group of the given ECU pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in] pin  \ref TtPinCfg.h "ECU pin".
 *
 * \return #TtPinGrpType     Pin group of the given pin, one of #TtPinGrpType.
 * \retval #E_TT_PIN_GRP_NA  The parameter \e pin is not a valid pin.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
TtPinGrpType IoPinGrpGet(TtPinType pin);

/**
 * \tracehead{5393607, Specification} \sis
 * \brief Gets the usage of the given pin.
 *
 * This function allows to determine which I/O Driver subsystem is using the given pin.
 *
 * \par OS mechanism
 *      The value is read directly from the I/O Driver, no OS mechanism or UCM data object is used.
 *
 * \param [in]  pin    \ref TtPinCfg.h "ECU pin".
 * \param [out] usage  Pin usage, one of #TtPinDrvType.
 *
 * \return #TtErrorType
 * \retval #TT_E_OK                 Everything OK.
 * \retval #TT_E_NULL_POINTER       Null pointer has been passed.
 * \retval #TT_E_INVALID_PARAMETER  Invalid parameter has been passed.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 *
 * \note The pin driver #E_TT_PIN_DRV_ADC is currently not implemented and thus not provided for any pin that is
 *       initialized for any ADC pin function. Tracked via TTC2000-7732.
 */
TtErrorType IoPinUsageGet(TtPinType pin, TtPinDrvType *const usage);

#ifdef __cplusplus
}
#endif

#endif /* IO_PIN_H_FILE */
