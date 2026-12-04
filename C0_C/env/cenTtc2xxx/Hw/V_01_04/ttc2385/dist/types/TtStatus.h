/**
 * \file TtStatus.h
 *
 * \brief General status definitions.
 *
 * Status value structure
 * ---------------------------
 * \anchor tt_status_structure
 *
 * The nibbles of the status value are used as following:
 *
 * \verbatim
 *       __________ scope (nibble 5, 4).
 *      /
 *     ||
 * 0x00000000
 *   ||  ||||
 *   ||    \_______ status number (nibble 3, 2, 1, 0 with nibble 3 representing the status number offset).
 *   ||
 *    \____________ severity (bits 30, 31), flags (bits 24 to 29).
 *
 * \endverbatim
 *
 * See the corresponding sections below:
 * - \ref tt_status_flags
 * - \ref tt_status_severities
 * - \ref tt_status_scope_offsets
 * - \ref tt_status_nbr_offs
 *
 * The above definition allows distinct status values for 256 scopes and 65536 values per scope. The scope is added
 * as an offset to the status number, see also \ref tt_status_nbr_offs.
 *
 *
 * Handling of status values
 * -------------------------
 *
 * The macros defined within this subsystem allow the application to classify status values according to their
 * severity, e.g., by using #TT_STATUS_IS_MAJOR. Except for the severity #TT_STATUS_SEVERITY_FATAL, all severities
 * are default classifications provided by the I/O Driver.
 *
 * It is, however, still the responsibility of the application software to evaluate whether this classification matches
 * the application's needs. E.g., a status value classified as \e minor by this default classification might still have
 * a major impact for certain applications.
 *
 * \note For status values with the severity #TT_STATUS_SEVERITY_FATAL the I/O Driver will always activate the safe
 *       state; this cannot be prevented by the application software. For all other severities it is up to the
 *       application to decide which action to take.
 *
 *
 * PXROS Integration
 * -----------------
 *
 * The following status values have a specific meaning for the PXROS integration:
 *
 * - #TT_S_ECU_FATAL_OS_CORRUPTION
 *      The \e Io layer functions are executed in the context of the calling task and implement the required
 *      communication with the I/O Driver tasks. The I/O Driver uses well-defined message structures for communicating
 *      with the user application, implemented within the \e Io layer functions.
 *      Thus, the I/O Driver expects a certain communication sequence and message content when receiving messages from
 *      the application tasks. Even though the mailboxes and internal implementation of the I/O Driver are not exposed
 *      to the application, it may still happen that stray messages arrive at the driver tasks, e.g., due to a bug in
 *      the application, overwriting a mailbox ID with a valid ID of a driver task.
 *      In such a scenario, i.e., in case the I/O Driver observes unexpected behaviour, the I/O Driver drops the
 *      invalid objects and activates the safe state with the status value #TT_S_ECU_FATAL_OS_CORRUPTION. The I/O Driver
 *      tasks continue to execute, thus communication with the I/O Driver is still possible; the application can
 *      decide which action to take.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_STATUS_H_FILE
#define TT_STATUS_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Status type.
 *
 * \note All functions using this type list all the possible values and their interpretation. Please refer to the
 *       corresponding documentation of the subsystem.
 */
typedef uint32 TtStatusType;

/**
 * \brief Maximum value for the sticky time of status values in milliseconds.
 */
#define TT_STATUS_STICKY_TIME_MAX (2000U)

/***********************************************************************************************************************
 * Definitions for flags
 **********************************************************************************************************************/

/**
 * \section tt_status_flags Status flags.
 * \name
 *
 * The flags are used to encode additional information into the status value. This additional information can be used
 * to filter status values or derive further actions for similar status values.
 *
 * - #TT_STATUS_FLAG_STARTUP indicates that the status has been determined during execution of the startup tests.
 * - #TT_STATUS_FLAG_RESETTABLE indicates that the status can be reset using the corresponding \e StatusReset function.
 * - #TT_STATUS_FLAG_TRANSIENT indicates that the status is transient, i.e., it can disappear without taking any further
 *   action on application level.
 *
 * \{ */
#define TT_STATUS_FLAG_STARTUP    (0x01000000UL)
#define TT_STATUS_FLAG_RESETTABLE (0x02000000UL)
#define TT_STATUS_FLAG_TRANSIENT  (0x04000000UL)
/** \} */

/**
 * \name Helper macros for testing the flags of a status value.
 *
 * \{ */
#define TT_STATUS_IS_STARTUP(_status)    (((_status) & (TT_STATUS_FLAG_STARTUP)) != 0U)
#define TT_STATUS_IS_RESETTABLE(_status) (((_status) & (TT_STATUS_FLAG_RESETTABLE)) != 0U)
#define TT_STATUS_IS_TRANSIENT(_status)  (((_status) & (TT_STATUS_FLAG_TRANSIENT)) != 0U)
/** \} */

/**
 * \name Common flag combinations for status values.
 *
 * The following definitions are used by the assembly macros #TT_STATUS_GLOBAL_ASSEMBLE and #TT_STATUS_SUBSYS_ASSEMBLE
 * to simplify the status value definitions.
 *
 * - #TT_STATUS_FLAGS__
 *   No status flags will be set in the assembled status value.
 * - #TT_STATUS_FLAGS_S
 *   Sets status flag #TT_STATUS_FLAG_STARTUP in the assembled status value.
 * - #TT_STATUS_FLAGS_SR
 *   Sets status flags #TT_STATUS_FLAG_STARTUP and #TT_STATUS_FLAG_RESETTABLE in the assembled status value.
 * - #TT_STATUS_FLAGS_R
 *   Sets status flag #TT_STATUS_FLAG_RESETTABLE in the assembled status value.
 * - #TT_STATUS_FLAGS_T
 *   Sets status flag #TT_STATUS_FLAG_TRANSIENT in the assembled status value.
 *
 * \{ */
#define TT_STATUS_FLAGS__  (0x0U)
#define TT_STATUS_FLAGS_S  (TT_STATUS_FLAG_STARTUP)
#define TT_STATUS_FLAGS_SR ((TT_STATUS_FLAG_STARTUP) + (TT_STATUS_FLAG_RESETTABLE))
#define TT_STATUS_FLAGS_R  (TT_STATUS_FLAG_RESETTABLE)
#define TT_STATUS_FLAGS_T  (TT_STATUS_FLAG_TRANSIENT)
/** \} */

/***********************************************************************************************************************
 * Definitions for severities
 **********************************************************************************************************************/

/**
 * \section tt_status_severities Status severities.
 * \name
 *
 * The severity is used to provide error classes that can be used to derive further actions if necessary:
 *
 * - #TT_STATUS_SEVERITY_NEGLIGIBLE
 *   The status does not indicate an error and hence does not require any further actions to be taken.
 * - #TT_STATUS_SEVERITY_MINOR
 *   The status indicates an error with low impact on the ECU's executed safety function(s).
 * - #TT_STATUS_SEVERITY_MAJOR
 *   The status indicates an error with significant impact on the ECU's executed safety function(s).
 * - #TT_STATUS_SEVERITY_FATAL
 *   The status indicates a fatal error that always leads to the activation of the ECU's safe state.
 *
 * \{ */
#define TT_STATUS_SEVERITY_NEGLIGIBLE (0x00000000UL)
#define TT_STATUS_SEVERITY_MINOR      (0x40000000UL)
#define TT_STATUS_SEVERITY_MAJOR      (0x80000000UL)
#define TT_STATUS_SEVERITY_FATAL      (0xC0000000UL)
/** \} */

/**
 * \name Helper macros for testing the severity of a status value.
 *
 * \{ */
#define TT_STATUS_IS_NEGLIGIBLE(_status) (TT_STATUS_SEVERITY_GET((_status)) == (TT_STATUS_SEVERITY_NEGLIGIBLE))
#define TT_STATUS_IS_MINOR(_status)      (TT_STATUS_SEVERITY_GET((_status)) == (TT_STATUS_SEVERITY_MINOR))
#define TT_STATUS_IS_MAJOR(_status)      (TT_STATUS_SEVERITY_GET((_status)) == (TT_STATUS_SEVERITY_MAJOR))
#define TT_STATUS_IS_FATAL(_status)      (TT_STATUS_SEVERITY_GET((_status)) == (TT_STATUS_SEVERITY_FATAL))
/** \} */

/***********************************************************************************************************************
 * Definitions for scopes and number offsets
 **********************************************************************************************************************/

/**
 * \section tt_status_scope_offsets Status scope offsets.
 * \name
 *
 * \note The offset range [#TT_STATUS_SCOPE_OFFS_INT_LO, #TT_STATUS_SCOPE_OFFS_INT_HI] is reserved for I/O Driver
 *       internal purposes.
 *
 * \{ */
#define TT_STATUS_SCOPE_OFFS_GENERAL (0x00000000UL) /**< Offset for cross subsystem status values. */
#define TT_STATUS_SCOPE_OFFS_ADC     (0x00010000UL) /**< Offset for specific status values of scope ADC. */
#define TT_STATUS_SCOPE_OFFS_CAN     (0x00020000UL) /**< Offset for specific status values of scope CAN. */
#define TT_STATUS_SCOPE_OFFS_DOP     (0x00030000UL) /**< Offset for specific status values of scope DOP. */
#define TT_STATUS_SCOPE_OFFS_TIN     (0x00040000UL) /**< Offset for specific status values of scope TIN. */
#define TT_STATUS_SCOPE_OFFS_PWM     (0x00050000UL) /**< Offset for specific status values of scope PWM. */
#define TT_STATUS_SCOPE_OFFS_LPO     (0x00060000UL) /**< Offset for specific status values of scope LPO. */
#define TT_STATUS_SCOPE_OFFS_SCLK    (0x00070000UL) /**< Offset for specific status values of scope SCLK. */
#define TT_STATUS_SCOPE_OFFS_SSW     (0x00080000UL) /**< Offset for specific status values of scope SSW. */
#define TT_STATUS_SCOPE_OFFS_STB     (0x00090000UL) /**< Offset for specific status values of scope STB. */
#define TT_STATUS_SCOPE_OFFS_SSP     (0x000A0000UL) /**< Offset for specific status values of scope SSP. */
#define TT_STATUS_SCOPE_OFFS_UART    (0x000B0000UL) /**< Offset for specific status values of scope UART. */
#define TT_STATUS_SCOPE_OFFS_LIN     (0x000C0000UL) /**< Offset for specific status values of scope LIN. */
#define TT_STATUS_SCOPE_OFFS_FEE     (0x000D0000UL) /**< Offset for specific status values of scope FEE. */
#define TT_STATUS_SCOPE_OFFS_TRCV    (0x000E0000UL) /**< Offset for specific status values of scope TRCV. */
#define TT_STATUS_SCOPE_OFFS_SAM     (0x000F0000UL) /**< Offset for specific status values of scope SAM. */
#define TT_STATUS_SCOPE_OFFS_SENT    (0x00100000UL) /**< Offset for specific status values of scope SENT. */
#define TT_STATUS_SCOPE_OFFS_ECU     (0x00110000UL) /**< Offset for specific status values of scope ECU. */
#define TT_STATUS_SCOPE_OFFS_WDT     (0x00120000UL) /**< Offset for specific status values of scope WDT. */
#define TT_STATUS_SCOPE_OFFS_HSM     (0x00130000UL) /**< Offset for specific status values of scope HSM. */
#define TT_STATUS_SCOPE_OFFS_ECU_USR (0x00EF0000UL) /**< Offset for specific user status values of scope ECU. */
#define TT_STATUS_SCOPE_OFFS_INT_LO  (0x00F00000UL) /**< Offset for specific status values of an internal scope. */
#define TT_STATUS_SCOPE_OFFS_INT_HI  (0x00FF0000UL) /**< Offset for specific status values of an internal scope. */
/** \} */

/**
 * \section tt_status_nbr_offs Status number offsets.
 * \name
 *
 * In order to have unique and non-overlapping status numbers, status number offsets are introduced for global and
 * subsystem specific status values.
 *
 * - Numbers with an offset #TT_STATUS_NUMBER_OFFS_GENERAL do not have any offsets or scopes. These status values can
 *   always be compared without any kind of masking, e.g., a direct comparison against #TT_S_OK is always possible.
 *   See also \ref tt_status_values_general.
 *
 * - Numbers with an offset #TT_STATUS_NUMBER_OFFS_GLOBAL are used for consistency of status values that exist across
 *   different subsystems, e.g., multiple subsystems may indicate an active protection mechanism using the status number
 *   #TT_GLOBAL_PROT_ACTIVE. This status number still includes an offset and scope; it is therefore necessary to use
 *   the corresponding mask #TT_STATUS_MASK_NUMBER to only retrieve the number.
 *
 * - Numbers with an offset #TT_STATUS_NUMBER_OFFS_SUBSYS are specific for the corresponding subsystem scope. Thus, when
 *   using a #TT_STATUS_MASK_NUMBER mask, the same number might indicate different status values depending on the
 *   subsystem reporting the status.
 *
 * - The offset #TT_STATUS_NUMBER_OFFS_INT is reserved for I/O Driver internal purposes.
 *
 * \{ */
#define TT_STATUS_NUMBER_OFFS_GENERAL (0x00000000UL)
#define TT_STATUS_NUMBER_OFFS_GLOBAL  (0x00001000UL)
#define TT_STATUS_NUMBER_OFFS_SUBSYS  (0x00002000UL)
#define TT_STATUS_NUMBER_OFFS_INT     (0x0000F000UL)
/** \} */

/***********************************************************************************************************************
 * Definitions for masks and helpers
 **********************************************************************************************************************/

/**
 * \section tt_status_value_masks Status value masks.
 * \name
 *
 * \{ */
#define TT_STATUS_MASK_SEVERITY    (0xC0000000UL) /**< Mask for the \ref tt_status_severities "severity". */
#define TT_STATUS_MASK_FLAGS       (0x3F000000UL) /**< Mask for the \ref tt_status_flags "flags". */
#define TT_STATUS_MASK_SCOPE       (0x00FF0000UL) /**< Mask for the \ref tt_status_scope_offsets "scope". */
#define TT_STATUS_MASK_NUMBER      (0x0000FFFFUL) /**< Mask for the \ref tt_status_nbr_offs "status number". */
#define TT_STATUS_MASK_NUMBER_OFFS (0x0000F000UL) /**< Mask for the \ref tt_status_nbr_offs "status number offset". */
#define TT_STATUS_MASK_NUMBER_NO_OFFS \
    (0x00000FFFUL) /**< Mask for the \ref tt_status_nbr_offs "status number" without offset. */
/** \} */

/**
 * \name Helper macros for masking the individual components of a status value.
 *
 * The macros mask the corresponding bits of the status value such that the resulting value can be compared against the
 * definitions in this file (this has the same effect as using the corresponding \e TT_STATUS_IS_[x] macros).
 *
 * - #TT_STATUS_SEVERITY_GET for the \ref tt_status_severities "severity".
 * - #TT_STATUS_SCOPE_GET for the \ref tt_status_scope_offsets "scope".
 * - #TT_STATUS_NUMBER_GET for the entire status number including the \ref tt_status_nbr_offs "number offset".
 * - #TT_STATUS_NUMBER_OFFS_GET for the \ref tt_status_nbr_offs "number offset".
 * - #TT_STATUS_NUMBER_NO_OFFS_GET for the status number excluding the \ref tt_status_nbr_offs "number offset".
 *
 * The value provided by these values can be matched directly against the corresponding macros.
 *
 * \{ */
#define TT_STATUS_SEVERITY_GET(_status)       (uint32)((_status) & (TT_STATUS_MASK_SEVERITY))
#define TT_STATUS_SCOPE_GET(_status)          (uint32)((_status) & (TT_STATUS_MASK_SCOPE))
#define TT_STATUS_NUMBER_GET(_status)         (uint32)((_status) & (TT_STATUS_MASK_NUMBER))
#define TT_STATUS_NUMBER_OFFS_GET(_status)    (uint32)((_status) & (TT_STATUS_MASK_NUMBER_OFFS))
#define TT_STATUS_NUMBER_NO_OFFS_GET(_status) (uint32)((_status) & (TT_STATUS_MASK_NUMBER_NO_OFFS))
/** \} */

/**
 * \brief Compare the status number of two status values.
 *
 * \param [in] _statusA  Status value.
 * \param [in] _statusB  Status value.
 *
 * \retval #TT_TRUE   The status numbers of \e _statusA and \e _statusB are equal.
 * \retval #TT_FALSE  The status numbers of \e _statusA and \e _statusB are different.
 */
#define TT_STATUS_NUMBER_CMP(_statusA, _statusB) \
    ((TT_STATUS_NUMBER_GET((_statusA))) == (TT_STATUS_NUMBER_GET((_statusB))))

/**
 * \brief Assembles a \e global status value.
 *
 * This is a helper macro to simplify the assembling of status values. It assembles a status value using the given
 * severity, scope and \ref tt_status_numbers_global "global status number".
 */
#define TT_STATUS_GLOBAL_ASSEMBLE(_severity, _scope, _statusName) \
    ((TT_STATUS_SEVERITY_##_severity) + (TT_STATUS_SCOPE_OFFS_##_scope) + (TT_GLOBAL_##_statusName))

/**
 * \brief Assembles a subsystem specific status value.
 *
 * This is a helper macro to simplify the assembling of status values. It assembles a status value using the given
 * severity, flags, scope and subsystem specific status number.
 */
#define TT_STATUS_SUBSYS_ASSEMBLE(_severity, _scope, _statusNumber, _flags)                            \
    ((TT_STATUS_SEVERITY_##_severity) + (TT_STATUS_FLAGS_##_flags) + (TT_STATUS_SCOPE_OFFS_##_scope) + \
     (TT_STATUS_NUMBER_OFFS_SUBSYS) + (_statusNumber))

/**
 * \brief Assembles a specific status value without offset for the status number.
 *
 * This is a helper macro to simplify the assembling of status values. It assembles a status value using the given
 * severity, flags, scope and status number.
 */
#define TT_STATUS_ASSEMBLE(_severity, _scope, _statusNumber, _flags) \
    ((TT_STATUS_SEVERITY_##_severity) + (TT_STATUS_FLAGS_##_flags) + (TT_STATUS_SCOPE_OFFS_##_scope) + (_statusNumber))

/***********************************************************************************************************************
 * Definitions for status values
 **********************************************************************************************************************/

/**
 * \section tt_status_values_general General status values.
 * \name
 *
 * The status value _0_ is reserved for the global status #TT_S_OK, i.e., the status number _0_ is not used by any
 * scope-specific status. Thus, any returned status value can be compared against #TT_S_OK without masking.
 *
 * \{ */
#define TT_S_OK      ((TT_STATUS_SCOPE_OFFS_GENERAL) + (0x0U) + (TT_STATUS_SEVERITY_NEGLIGIBLE))
#define TT_S_UNKNOWN ((TT_STATUS_SCOPE_OFFS_GENERAL) + (0x1U) + (TT_STATUS_SEVERITY_MINOR))
/** \} */

TT_STATIC_ASSERT(TT_S_OK == 0x0U, "TT_S_OK must be 0");

/**
 * \section tt_status_numbers_global Global status numbers.
 * \name
 *
 * The macro #TT_GLOBAL_MAX contains the amount of global status numbers. It can be used to create mapping tables
 * between the global status numbers and dedicated status values of subsystems.
 *
 * \{ */
#define TT_GLOBAL_STARTUP             ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x0U) + (TT_STATUS_FLAGS_S))
#define TT_GLOBAL_STARTUP_SHORT_GND   ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x1U) + (TT_STATUS_FLAGS_SR))
#define TT_GLOBAL_STARTUP_OPEN_LOAD   ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x2U) + (TT_STATUS_FLAGS_SR))
#define TT_GLOBAL_STARTUP_SHORT_BAT   ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x3U) + (TT_STATUS_FLAGS_SR))
#define TT_GLOBAL_STARTUP_SHORT_OTHER ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x4U) + (TT_STATUS_FLAGS_SR))
#define TT_GLOBAL_STARTUP_RSO         ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x5U) + (TT_STATUS_FLAGS_SR))
#define TT_GLOBAL_PROT_ACTIVE         ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x6U) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_PROT_REENABLE       ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x7U) + (TT_STATUS_FLAGS_R))
#define TT_GLOBAL_PROT_PERMANENT_OFF  ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x8U))
#define TT_GLOBAL_SHORT_GND           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x9U) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_OPEN_LOAD           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xAU) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_SHORT_BAT           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xBU) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_PWR_OFF             ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xCU))
#define TT_GLOBAL_VALUE_OOR           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xDU) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_LIMIT_MIN           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xEU) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_LIMIT_MAX           ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0xFU) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_BUSY                ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x10U) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_OPERATION_FAILED    ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x11U))
#define TT_GLOBAL_DMA_ADDR            ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x12U))
#define TT_GLOBAL_DMA_TRL             ((TT_STATUS_NUMBER_OFFS_GLOBAL) + (0x13U) + (TT_STATUS_FLAGS_T))
#define TT_GLOBAL_MAX                 (0x14U)
/** \} */

/**
 * \section tt_status_values_adc ADC status values.
 * \name
 * \{ */
#define TT_S_ADC_PROT_ACTIVE           TT_STATUS_GLOBAL_ASSEMBLE(MINOR, ADC, PROT_ACTIVE)
#define TT_S_ADC_PROT_REENABLE         TT_STATUS_GLOBAL_ASSEMBLE(MINOR, ADC, PROT_REENABLE)
#define TT_S_ADC_PROT_PERMANENT_OFF    TT_STATUS_GLOBAL_ASSEMBLE(MINOR, ADC, PROT_PERMANENT_OFF)
#define TT_S_ADC_LIMIT_MIN             TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, ADC, LIMIT_MIN)
#define TT_S_ADC_LIMIT_MAX             TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, ADC, LIMIT_MAX)
#define TT_S_ADC_SWITCH_CHECK_PERIODIC TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, ADC, 0x0U, T)
/** \} */

/**
 * \section tt_status_values_can CAN status values.
 * \name
 * \{ */
#define TT_S_CAN_BUSY          TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, CAN, BUSY)
#define TT_S_CAN_ERROR_WARNING TT_STATUS_SUBSYS_ASSEMBLE(MINOR, CAN, 0x0U, T)
#define TT_S_CAN_ERROR_PASSIVE TT_STATUS_SUBSYS_ASSEMBLE(MINOR, CAN, 0x1U, T)
#define TT_S_CAN_BUS_OFF       TT_STATUS_SUBSYS_ASSEMBLE(MINOR, CAN, 0x2U, R)
/** \} */

/**
 * \section tt_status_values_dop DOP status values.
 * \name
 * \{ */
#define TT_S_DOP_STARTUP             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, DOP, STARTUP)
#define TT_S_DOP_STARTUP_SHORT_GND   TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, STARTUP_SHORT_GND)
#define TT_S_DOP_STARTUP_OPEN_LOAD   TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, STARTUP_OPEN_LOAD)
#define TT_S_DOP_STARTUP_SHORT_BAT   TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, STARTUP_SHORT_BAT)
#define TT_S_DOP_STARTUP_SHORT_OTHER TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, STARTUP_SHORT_OTHER)
#define TT_S_DOP_STARTUP_RSO         TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, STARTUP_RSO)
#define TT_S_DOP_PROT_ACTIVE         TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, PROT_ACTIVE)
#define TT_S_DOP_PROT_REENABLE       TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, PROT_REENABLE)
#define TT_S_DOP_PROT_PERMANENT_OFF  TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, PROT_PERMANENT_OFF)
#define TT_S_DOP_SHORT_GND           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, SHORT_GND)
#define TT_S_DOP_OPEN_LOAD           TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, OPEN_LOAD)
#define TT_S_DOP_SHORT_BAT           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, DOP, SHORT_BAT)
#define TT_S_DOP_PWR_OFF             TT_STATUS_GLOBAL_ASSEMBLE(MINOR, DOP, PWR_OFF)
#define TT_S_DOP_BUSY                TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, DOP, BUSY)
/** \} */

/**
 * \section tt_status_values_tin TIN status values.
 * \name
 * \{ */
#define TT_S_TIN_PROT_ACTIVE        TT_STATUS_GLOBAL_ASSEMBLE(MINOR, TIN, PROT_ACTIVE)
#define TT_S_TIN_PROT_REENABLE      TT_STATUS_GLOBAL_ASSEMBLE(MINOR, TIN, PROT_REENABLE)
#define TT_S_TIN_PROT_PERMANENT_OFF TT_STATUS_GLOBAL_ASSEMBLE(MINOR, TIN, PROT_PERMANENT_OFF)
#define TT_S_TIN_BUSY               TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, TIN, BUSY)
#define TT_S_TIN_DMA_ADDR           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, TIN, DMA_ADDR)
#define TT_S_TIN_DMA_TRL            TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, TIN, DMA_TRL)
#define TT_S_TIN_FM_FAULT           TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, TIN, 0x0U, T)
/** \} */

/**
 * \section tt_status_values_pwm PWM status values.
 * \name
 * \{ */
#define TT_S_PWM_STARTUP             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, PWM, STARTUP)
#define TT_S_PWM_STARTUP_SHORT_GND   TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, STARTUP_SHORT_GND)
#define TT_S_PWM_STARTUP_OPEN_LOAD   TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, STARTUP_OPEN_LOAD)
#define TT_S_PWM_STARTUP_SHORT_BAT   TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, STARTUP_SHORT_BAT)
#define TT_S_PWM_STARTUP_SHORT_OTHER TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, STARTUP_SHORT_OTHER)
#define TT_S_PWM_STARTUP_RSO         TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, STARTUP_RSO)
#define TT_S_PWM_PROT_ACTIVE         TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, PROT_ACTIVE)
#define TT_S_PWM_PROT_REENABLE       TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, PROT_REENABLE)
#define TT_S_PWM_PROT_PERMANENT_OFF  TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, PROT_PERMANENT_OFF)
#define TT_S_PWM_SHORT_GND           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, SHORT_GND)
#define TT_S_PWM_OPEN_LOAD           TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, OPEN_LOAD)
#define TT_S_PWM_SHORT_BAT           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, PWM, SHORT_BAT)
#define TT_S_PWM_PWR_OFF             TT_STATUS_GLOBAL_ASSEMBLE(MINOR, PWM, PWR_OFF)
#define TT_S_PWM_BUSY                TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, PWM, BUSY)
#define TT_S_PWM_PULSE_LENGTHENED    TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, PWM, 0x0U, T)
#define TT_S_PWM_PERIOD_MISMATCH     TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, PWM, 0x1U, T)
#define TT_S_PWM_FM_INVALID          TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, PWM, 0x2U, T)
#define TT_S_PWM_FM_FAULT            TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, PWM, 0x3U, T)
/** \} */

/**
 * \section tt_status_values_lpo LPO status values.
 * \name
 *
 * \deprecated TTC2000-7895: The following status values are deprecated and not reported by any function. They are
 *             provided for compatibility reasons to older SW versions only and will be removed in the future.
 * \{ */
#define TT_S_LPO_PROT_ACTIVE        TT_STATUS_GLOBAL_ASSEMBLE(MINOR, LPO, PROT_ACTIVE)
#define TT_S_LPO_PROT_REENABLE      TT_STATUS_GLOBAL_ASSEMBLE(MINOR, LPO, PROT_REENABLE)
#define TT_S_LPO_PROT_PERMANENT_OFF TT_STATUS_GLOBAL_ASSEMBLE(MINOR, LPO, PROT_PERMANENT_OFF)
/** \} */

/**
 * \section tt_status_values_ssw SSW status values.
 * \name
 * \{ */
#define TT_S_SSW_STARTUP             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, SSW, STARTUP)
#define TT_S_SSW_STARTUP_SHORT_GND   TT_STATUS_GLOBAL_ASSEMBLE(MINOR, SSW, STARTUP_SHORT_GND)
#define TT_S_SSW_STARTUP_SHORT_BAT   TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSW, STARTUP_SHORT_BAT)
#define TT_S_SSW_STARTUP_SHORT_OTHER TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSW, STARTUP_SHORT_OTHER)
#define TT_S_SSW_PROT_PERMANENT_OFF  TT_STATUS_GLOBAL_ASSEMBLE(MINOR, SSW, PROT_PERMANENT_OFF)
#define TT_S_SSW_SHORT_GND           TT_STATUS_GLOBAL_ASSEMBLE(MINOR, SSW, SHORT_GND)
#define TT_S_SSW_SHORT_BAT           TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSW, SHORT_BAT)
#define TT_S_SSW_PWR_OFF             TT_STATUS_GLOBAL_ASSEMBLE(MINOR, SSW, PWR_OFF)
#define TT_S_SSW_BUSY                TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, SSW, BUSY)
/** \} */

/**
 * \section tt_status_values_stb STB status values.
 * \name
 * \{ */
#define TT_S_STB_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MINOR, STB, OPERATION_FAILED)
#define TT_S_STB_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, STB, BUSY)
#define TT_S_STB_WAKEUP_INVALID   TT_STATUS_SUBSYS_ASSEMBLE(MINOR, STB, 0x0U, _)
/** \} */

/**
 * \section tt_status_values_ssp SSP status values.
 * \name
 * \{ */
#define TT_S_SSP_LIMIT_MIN        TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSP, LIMIT_MIN)
#define TT_S_SSP_LIMIT_MAX        TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSP, LIMIT_MAX)
#define TT_S_SSP_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, SSP, OPERATION_FAILED)
#define TT_S_SSP_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, SSP, BUSY)
/** \} */

/**
 * \section tt_status_values_uart UART status values.
 * \name
 * \{ */
#define TT_S_UART_BUSY     TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, UART, BUSY)
#define TT_S_UART_FULL     TT_STATUS_SUBSYS_ASSEMBLE(MINOR, UART, 0x0U, T)
#define TT_S_UART_OVERFLOW TT_STATUS_SUBSYS_ASSEMBLE(MINOR, UART, 0x1U, T)
/** \} */

/**
 * \section tt_status_values_lin LIN status values.
 * \name
 * \{ */
#define TT_S_LIN_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MINOR, LIN, OPERATION_FAILED)
#define TT_S_LIN_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, LIN, BUSY)
#define TT_S_LIN_TIMEOUT          TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x0U, T)
#define TT_S_LIN_RESPONSE_READY   TT_STATUS_SUBSYS_ASSEMBLE(NEGLIGIBLE, LIN, 0x1U, _)
#define TT_S_LIN_RX_FIFO_OVERFLOW TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x2U, T)
#define TT_S_LIN_TX_FIFO_OVERFLOW TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x3U, T)
#define TT_S_LIN_COLLISION        TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x4U, T)
#define TT_S_LIN_CHECKSUM_ERROR   TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x5U, T)
#define TT_S_LIN_FRAMING          TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x6U, T)
#define TT_S_LIN_PARITY_ERROR     TT_STATUS_SUBSYS_ASSEMBLE(MINOR, LIN, 0x7U, T)
/** \} */

/**
 * \section tt_status_values_fee FEE status values.
 * \name
 * \{ */
#define TT_S_FEE_OPERATION_FAILED   TT_STATUS_GLOBAL_ASSEMBLE(MINOR, FEE, OPERATION_FAILED)
#define TT_S_FEE_BUSY               TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, FEE, BUSY)
#define TT_S_FEE_BLOCK_INCONSISTENT TT_STATUS_SUBSYS_ASSEMBLE(MINOR, FEE, 0x0U, T)
#define TT_S_FEE_LOCKED             TT_STATUS_SUBSYS_ASSEMBLE(NEGLIGIBLE, FEE, 0x1U, T)
/** \} */

/**
 * \section tt_status_values_trcv TRCV status values.
 * \name
 * \{ */
#define TT_S_TRCV_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MINOR, TRCV, OPERATION_FAILED)
#define TT_S_TRCV_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, TRCV, BUSY)
/** \} */

/**
 * \section tt_status_values_sam SAM status values.
 * \name
 * \{ */
#define TT_S_SAM_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MINOR, SAM, OPERATION_FAILED)
#define TT_S_SAM_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, SAM, BUSY)
/** \} */

/**
 * \section tt_status_values_sent SENT status values.
 * \name
 * \{ */
#define TT_S_SENT_NOT_SYNCHRONIZED TT_STATUS_SUBSYS_ASSEMBLE(MINOR, SENT, 0x0U, T)
#define TT_S_SENT_FREQUENCY_ERROR  TT_STATUS_SUBSYS_ASSEMBLE(MINOR, SENT, 0x1U, T)
#define TT_S_SENT_NIBBLE_ERROR     TT_STATUS_SUBSYS_ASSEMBLE(MINOR, SENT, 0x2U, T)
#define TT_S_SENT_CRC_ERROR        TT_STATUS_SUBSYS_ASSEMBLE(MINOR, SENT, 0x3U, T)
/** \} */

/**
 * \section tt_status_values_hsm HSM status values.
 * \name
 * \{ */
#define TT_S_HSM_OPERATION_FAILED TT_STATUS_GLOBAL_ASSEMBLE(MINOR, HSM, OPERATION_FAILED)
#define TT_S_HSM_BUSY             TT_STATUS_GLOBAL_ASSEMBLE(NEGLIGIBLE, HSM, BUSY)
#define TT_S_HSM_TRNG_ERR         TT_STATUS_SUBSYS_ASSEMBLE(MINOR, HSM, 0x0U, _)
#define TT_S_HSM_ILL_ALIGN        TT_STATUS_SUBSYS_ASSEMBLE(MINOR, HSM, 0x1U, _)
#define TT_S_HSM_INVALID_PARAM    TT_STATUS_SUBSYS_ASSEMBLE(MINOR, HSM, 0x2U, _)
#define TT_S_HSM_NOT_SUPPORTED    TT_STATUS_SUBSYS_ASSEMBLE(MINOR, HSM, 0x3U, _)
/** \} */

/**
 * \section tt_status_values_ecu ECU status values.
 * \name
 *
 * \note The following status values are deprecated and not reported by any function. They are provided for
 *       compatibility reasons to older SW versions only and will be removed in the future:
 *       - #TT_S_ECU_FATAL_ETR_VMON
 *       - #TT_S_ECU_FATAL_ETR_SMU
 *
 * \{ */
/* Status values for limit checking (non-fatal status) */
#define TT_S_ECU_VALUE_OOR TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, ECU, VALUE_OOR)
#define TT_S_ECU_LIMIT_MIN TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, ECU, LIMIT_MIN)
#define TT_S_ECU_LIMIT_MAX TT_STATUS_GLOBAL_ASSEMBLE(MAJOR, ECU, LIMIT_MAX)
/* Status values for limit checking. */
#define TT_S_ECU_FATAL_VALUE_OOR TT_STATUS_GLOBAL_ASSEMBLE(FATAL, ECU, VALUE_OOR)
#define TT_S_ECU_FATAL_LIMIT_MIN TT_STATUS_GLOBAL_ASSEMBLE(FATAL, ECU, LIMIT_MIN)
#define TT_S_ECU_FATAL_LIMIT_MAX TT_STATUS_GLOBAL_ASSEMBLE(FATAL, ECU, LIMIT_MAX)
#define TT_S_ECU_FATAL_DMA_ADDR  TT_STATUS_GLOBAL_ASSEMBLE(FATAL, ECU, DMA_ADDR)
/* Status values for overall enable trees startup test. */
#define TT_S_ECU_FATAL_ETR_STARTUP TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x0U, S)
#define TT_S_ECU_FATAL_ETR_PRE     TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x1U, S)
/** \deprecated TTC2000-7895: The status value #TT_S_ECU_FATAL_ETR_VMON will be removed in future. */
#define TT_S_ECU_FATAL_ETR_VMON       TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x2U, S)
#define TT_S_ECU_STARTUP_ETR_VMON_SOP TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, ECU, 0x3U, SR)
#define TT_S_ECU_FATAL_ETR_VMON_SOP   TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x4U, S)
/** \deprecated TTC2000-7895: The status value #TT_S_ECU_FATAL_ETR_SMU will be removed in future. */
#define TT_S_ECU_FATAL_ETR_SMU       TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x5U, S)
#define TT_S_ECU_STARTUP_ETR_SMU_SOP TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, ECU, 0x6U, SR)
#define TT_S_ECU_FATAL_ETR_SMU_SOP   TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x7U, S)
#define TT_S_ECU_FATAL_ETR_SMU_RESP  TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x8U, S)
#define TT_S_ECU_FATAL_ETR_WD        TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x9U, S)
#define TT_S_ECU_STARTUP_ETR_WD_SOP  TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, ECU, 0xAU, SR)
#define TT_S_ECU_FATAL_ETR_WD_SOP    TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xBU, S)
/* Status values for VMON startup test. */
#define TT_S_ECU_FATAL_ETR_VMON_PRE TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xCU, S)
#define TT_S_ECU_FATAL_ETR_VMON_OVP TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xDU, S)
#define TT_S_ECU_FATAL_ETR_VMON_UVP TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xEU, S)
#define TT_S_ECU_FATAL_ETR_VMON_RST TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xFU, S)
/* Status values triggered by the STB subsystem. */
#define TT_S_ECU_FATAL_SHUTDOWN TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x10U, _)
#define TT_S_ECU_FATAL_RESET    TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x11U, _)
/* Status values for faults detected when switching the analog multiplexers. */
#define TT_S_ECU_FATAL_MUX TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0x12U, _)
/* Status values for other ECU problems. */
#define TT_S_ECU_FATAL_OS_CORRUPTION TT_STATUS_SUBSYS_ASSEMBLE(FATAL, ECU, 0xFFU, _)
/** \} */

/**
 * \section tt_status_values_wdt WDT status values.
 * \name
 * \{ */
/* Status values indicating that supervision limits have been exceeded. */
#define TT_S_WDT_MISSED_LO          TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, WDT, 0x0U, _)
#define TT_S_WDT_MISSED_HI          TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, WDT, 0x1U, _)
#define TT_S_WDT_MISSED_START       TT_STATUS_SUBSYS_ASSEMBLE(MAJOR, WDT, 0x2U, _)
#define TT_S_WDT_FATAL_MISSED_LO    TT_STATUS_SUBSYS_ASSEMBLE(FATAL, WDT, 0x0U, _)
#define TT_S_WDT_FATAL_MISSED_HI    TT_STATUS_SUBSYS_ASSEMBLE(FATAL, WDT, 0x1U, _)
#define TT_S_WDT_FATAL_MISSED_START TT_STATUS_SUBSYS_ASSEMBLE(FATAL, WDT, 0x2U, _)
/* Status value indicating that the supervision mechanism failed. */
#define TT_S_WDT_FATAL_SUPERVISION TT_STATUS_SUBSYS_ASSEMBLE(FATAL, WDT, 0x3U, _)
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_STATUS_H_FILE */
