// clang-format off
/**
 * \file TtEcu.h
 *
 * \brief Common definitions for the ECU.
 *
 *
 * ECU device status values
 * ================================
 * \anchor tt_ecu_dev_status_values
 *
 * The following tables document possible combinations of status values and ECU devices. Notice that a combination of
 * status value and ECU device may be subject to multiple conditions and therefore cannot uniquely identify the cause.
 *
 * Enable Tree (ETR) startup test
 * ------------------------------
 *
 * The term "enable tree" refers to the switch-off path of the test equipment of the microcontroller and its supply as
 * a whole. It has the authority to shut off outputs and safety switches via an independent switch-off path in case
 * it detects errors. It consists of the following HW components:
 *
 * - The external voltage monitor #TT_ECU_DEV_VMON,
 * - the software serviced external window watchdog #TT_ECU_DEV_WD,
 * - and the external SMU/FSP watchdog #TT_ECU_DEV_WD_SMU.
 *
 * | Status                         | Device             | Description                                                                                                                                                                                             |
 * | :----------------------------- | :----------------- | :------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
 * | #TT_S_ECU_FATAL_ETR_STARTUP    | #TT_ECU_DEV_WD     | ETR startup condition not met: The level of the status signal of the _external window watchdog_ is invalid.                                                                                             |
 * | #TT_S_ECU_FATAL_ETR_STARTUP    | #TT_ECU_DEV_WD_SMU | ETR startup condition not met: The level of the status signal of the _external SMU/FSP watchdog_ is invalid.                                                                                            |
 * | #TT_S_ECU_FATAL_ETR_STARTUP    | #TT_ECU_DEV_VMON   | ETR startup condition not met: The level of the status signal of the _external voltage monitor_ is invalid.                                                                                             |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_PRE        | #TT_ECU_DEV_WD     | ETR precondition not met: The voltage measured for at least one safety switch is out of range (1).                                                                                                      |
 * | #TT_S_ECU_FATAL_ETR_PRE        | #TT_ECU_DEV_WD     | ETR precondition not met: The level of the status signal of the _external window watchdog_ is invalid.                                                                                                  |
 * | #TT_S_ECU_FATAL_ETR_PRE        | #TT_ECU_DEV_WD_SMU | ETR precondition not met: The level of the status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                                          |
 * | #TT_S_ECU_FATAL_ETR_PRE        | #TT_ECU_DEV_VMON   | ETR precondition not met: The level of the status signal of the _external voltage monitor_ is invalid.                                                                                                  |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_VMON_SOP   | #TT_ECU_DEV_VMON   | The voltage monitor switch off path test failed: The state of a low-side output is different than expected (disabled instead of enabled).                                                               |
 * | #TT_S_ECU_FATAL_ETR_VMON_SOP   | #TT_ECU_DEV_VMON   | The voltage monitor switch off path test failed: The level of the status signal of the _external voltage monitor_ is invalid.                                                                           |
 * | #TT_S_ECU_FATAL_ETR_VMON_SOP   | #TT_ECU_DEV_WD     | The voltage monitor switch off path test failed: The level of the status signal of the _external window watchdog_ is invalid.                                                                           |
 * | #TT_S_ECU_FATAL_ETR_VMON_SOP   | #TT_ECU_DEV_WD_SMU | The voltage monitor switch off path test failed: The level of the status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                   |
 * | #TT_S_ECU_FATAL_ETR_VMON_SOP   | #TT_ECU_DEV_VMON   | The voltage monitor switch off path test failed: The voltage monitor failed to disable a high-side output.                                                                                              |
 * | #TT_S_ECU_STARTUP_ETR_VMON_SOP | #TT_ECU_DEV_VMON   | The voltage monitor switch off path test failed: The voltage monitor failed to disable a high-side output due to a short-battery condition.                                                             |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_SMU_SOP    | #TT_ECU_DEV_WD     | The SMU switch off path test failed: The status signal of the _external window watchdog_ is invalid.                                                                                                    |
 * | #TT_S_ECU_FATAL_ETR_SMU_SOP    | #TT_ECU_DEV_WD_SMU | The SMU switch off path test failed: The status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                                            |
 * | #TT_S_ECU_FATAL_ETR_SMU_SOP    | #TT_ECU_DEV_VMON   | The SMU switch off path test failed: The status signal of the _external voltage monitor_ is invalid.                                                                                                    |
 * | #TT_S_ECU_FATAL_ETR_SMU_SOP    | #TT_ECU_DEV_WD_SMU | The SMU switch off path test failed: The high-side shut off by the _SMU_ failed.                                                                                                                        |
 * | #TT_S_ECU_FATAL_ETR_SMU_SOP    | #TT_ECU_DEV_WD_SMU | The SMU switch off path test failed: The shut off path for a high-side output by the _SMU_ via the application-configured low-side failed.                                                              |
 * | #TT_S_ECU_STARTUP_ETR_SMU_SOP  | #TT_ECU_DEV_WD_SMU | The SMU switch off path test failed: The high-side shut off by the _SMU_ failed due to a short-battery condition.                                                                                       |
 * | #TT_S_ECU_STARTUP_ETR_SMU_SOP  | #TT_ECU_DEV_WD_SMU | The SMU switch off path test failed: The shut off path for a high-side output by the _SMU_ via the application-configured low-side failed due to a short-battery condition.                             |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_SMU_RESP   | #TT_ECU_DEV_WD     | The SMU response test failed: The status signal of the _external window watchdog_ is invalid.                                                                                                           |
 * | #TT_S_ECU_FATAL_ETR_SMU_RESP   | #TT_ECU_DEV_WD_SMU | The SMU response test failed: The status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                                                   |
 * | #TT_S_ECU_FATAL_ETR_SMU_RESP   | #TT_ECU_DEV_VMON   | The SMU response test failed: The status signal of the _external voltage monitor_ is invalid.                                                                                                           |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_WD         | #TT_ECU_DEV_WD     | Watchdog switch off path precondition not met: The voltage measured for at least one safety switch is out of range (1).                                                                                 |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The status signal of the _external window watchdog_ is invalid.                                                                                               |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_WD_SMU | The watchdog switch off path test failed: The status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                                       |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_VMON   | The watchdog switch off path test failed: The status signal of the _external voltage monitor_ is invalid.                                                                                               |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The safety switch shut-off by the _external window watchdog_ failed.                                                                                          |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The high-side switches have been found enabled when they are expected to be switched off.                                                                     |
 * | #TT_S_ECU_FATAL_ETR_WD_SOP     | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The low-side switches configured as RSO have been found enabled when they are expected to be switched off.                                                    |
 * | #TT_S_ECU_STARTUP_ETR_WD_SOP   | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The safety switch shut-off by the _external window watchdog_ failed due to a short-battery condition.                                                         |
 * | #TT_S_ECU_STARTUP_ETR_WD_SOP   | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The high-side switches have been found enabled when they are expected to be switched off due to a short-battery condition.                                    |
 * | #TT_S_ECU_STARTUP_ETR_WD_SOP   | #TT_ECU_DEV_WD     | The watchdog switch off path test failed: The low-side switches configured as RSO have been found enabled when they are expected to be switched off due to a short-to ground condition. |
 * |                                |                    |                                                                                                                                                                                                         |
 * | #TT_S_ECU_FATAL_ETR_VMON_PRE   | #TT_ECU_DEV_VMON   | Voltage monitor startup test precondition not met: The status signal of the _external voltage monitor_ is invalid.                                                                                      |
 * | #TT_S_ECU_FATAL_ETR_VMON_OVP   | #TT_ECU_DEV_VMON   | Voltage monitor startup test failed: Overvoltage protection test failed.                                                                                                                                |
 * | #TT_S_ECU_FATAL_ETR_VMON_UVP   | #TT_ECU_DEV_VMON   | Voltage monitor startup test failed: Undervoltage protection test failed.                                                                                                                               |
 * | #TT_S_ECU_FATAL_ETR_VMON_RST   | #TT_ECU_DEV_VMON   | Voltage monitor startup test reset condition not met: The _external voltage monitor_ did not reset its failure status after completing the test (2).                                                    |
 *
 * \note (1) To determine which safety switch caused the ETR precondition to fail, use the _SswStatusGet_ function.
 *
 * \note (2) After simulating overvoltage/undervoltage conditions, the simulated condition is removed and the voltage
 *       monitor must release the failure indication signal.
 * 
 * Resettable startup status values
 * --------------------------------
 * \anchor tt_ecu_dev_resettable_status_values
 *
 * The following status values are resettable. In case any of them are reported, the ECU will remain in the ECU state
 * #E_TT_ECU_STATE_PRE_RUNNING until all of them are reset using the \e StatusReset function.
 *
 * - #TT_S_ECU_STARTUP_ETR_VMON_SOP:
 *   This status value indicates that a high-side output could not be shut-off while testing the voltage monitor. The
 *   \e StatusGet function of the affected output stages will report the status \e TT_S_[PWM|DOP]_SHORT_BAT.
 * - #TT_S_ECU_STARTUP_ETR_SMU_SOP:
 *   This status value indicates that a high-side or low-side output could not be shut-off while testing external
 *   SMU/FSP watchdog. The \e StatusGet function of the affected output stages and, if applicable, the corresponding
 *   safety switch will report the status \e TT_S_[SSW|PWM|DOP]_SHORT_BAT.
 * - #TT_S_ECU_STARTUP_ETR_WD_SOP:
 *   This status value indicates that a safety switch could not be shut-off while testing the external window watchdog
 *   or one of the high-side/low-side outputs have been found enabled, when they are expected to be switched off.
 *
 * \note If the status of an output and its corresponding safety switch (if present) is #TT_S_OK after the ECU startup
 *       tests have been run and the ECU is not in the state #E_TT_ECU_STATE_SAFE_STATE, then it can be assumed that the
 *       _Enable Tree (ETR) startup test_ succeeded for this particular output.
 *
 * \attention The mentioned status values potentially indicate a severe malfunction of the ECUs shutoff paths. Whether
 *            the problem is caused by an externally applied short-to-battery condition or a damaged ECU component
 *            (output stage or safety switch) cannot be detected by the I/O driver. The application may only acknowledge
 *            these status values and continue execution of safety functions if it can be ruled out that a dangerous
 *            situation will be the result. Otherwise the **safe state** must be activated.
 *
 * Runtime tests
 * -------------
 *
 * | Status                        | Device                  | Description                                                                                                                                   |
 * | :---------------------------- | :---------------------- | :-------------------------------------------------------------------------------------------------------------------------------------------- |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_SMU         | The Aurix 2G safety management unit (SMU) has activated the safe state. See note (1).                                                         |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_REF_5V      | The 5 V reference voltage is out of range.                                                                                                    |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_CM_REF      | The current measurement reference is out of range.                                                                                            |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_HOUSING     | The voltage difference between the ECU's housing and the ground voltage is out of range.                                                      |
 * | #TT_S_ECU_VALUE_OOR           | #TT_ECU_DEV_TIMER_IN_TH | The timer input comparator threshold voltage is out of range.                                                                                 |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_BOARD_TEMP  | The board temperature is outside its absolute maximum operating conditions.                                                                   |
 * |                               |                         |                                                                                                                                               |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_RPP         | The gate control voltage of the reverse polarity protection is outside its allowed range.                                                     |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_SHR         | A transaction error has been detected in the shift register transmission.                                                                     |
 * |                               |                         |                                                                                                                                               |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_DRV         | An internal malfunction has been detected in the I/O Driver. See note (2).                                                                    |
 * | #TT_S_ECU_FATAL_LIMIT_MAX     | #TT_ECU_DEV_DRV         | A safe state request has been received, but timed out. See note (3).                                                                          |
 * | #TT_S_ECU_FATAL_OS_CORRUPTION | #TT_ECU_DEV_DRV         | OS specific error occurred, see \ref TtStatus.h.                                                                                              |
 * | #TT_S_WDT_FATAL_SUPERVISION   | #TT_ECU_DEV_DRV         | The I/O Driver failed to service the WDTS and violated its execution timings. (4)                                                             |
 * |                               |                         |                                                                                                                                               |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_WD          | The status signal of the _external window watchdog_ is invalid.                                                                               |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_WD_SMU      | The status status signal of the _external SMU/FSP watchdog_ is invalid.                                                                       |
 * | #TT_S_ECU_FATAL_VALUE_OOR     | #TT_ECU_DEV_VMON        | The status signal of the _external voltage monitor_ is invalid.                                                                               |
 * |                               |                         |                                                                                                                                               |
 * | #TT_S_ECU_FATAL_MUX           | #TT_ECU_DEV_ADC         | The control signals for the external analog multiplexers have invalid values. (5)                                                             |
 * | #TT_S_ECU_FATAL_DMA_ADDR      | #TT_ECU_DEV_ADC         | The DMA transactions used for copying conversion results from the ADC peripheral to memory failed because of an invalid address checksum. (5) |
 *
 * \note (1) **SMU safe state:** The Aurix 2G safety management unit (SMU) executes certain tests and can therefore also
 *       trigger the activation of the safe state, see also \ref tt_ecu_safe_fault. Active alarms can be read using the
 *       _EcuSmuAlarmStatusGet_ function. The SMU alarm configuration and therefore the behavior for each alarm is CPU
 *        variant specific, see \ref tt_ecu_smu_alarms "ECU SMU alarm table".
 *
 * \note (2) **Software malfunctions:** The diagnostics of the I/O Driver also execute plausibility checks. A failed
 *       plausibility check is considered a software malfunction that prevents the execution of the diagnostic tests.
 *       The I/O Driver activates the safe state but allows the application to continue its execution, e.g., to forward
 *       this error to a diagnostic server or device.
 *
 * \note (3) **Safe state request timeout:** The application and the I/O Driver itself issue _requests_ for the
 *       activation of the safe state. Internally, this activation request is processed by the I/O Driver diagnostics.
 *       Since - in theory - the periodic execution may fail to accept such a request, it is internally monitored: If a
 *       request has been received but isn't processed within a predefined timeout, the I/O Driver activates the safe
 *       state with the status #TT_S_ECU_FATAL_LIMIT_MAX and the device #TT_ECU_DEV_DRV. The timeout used by the I/O
 *       Driver is within the failure reaction time of the ECU.
 *
 * \note (4) The status #TT_S_WDT_FATAL_SUPERVISION can only be observed temporarily or with an attached debugger since
 *       a failed WDTS supervision leads to an SMU alarm that subsequently leads to an ECU reset. Refer to the
 *       \ref tt_ecu_safe_fault "section on the non-recoverable safe state" for details.
 *
 * \note (5) In case the status values #TT_S_ECU_FATAL_MUX and TT_S_ECU_FATAL_DMA_ADDR are reported, none of the analog
 *       measurement values the ECU provides can be trusted anymore.
 * \endtrace
 *
 * \frame
 * In case any of the status values #TT_S_ECU_FATAL_MUX and TT_S_ECU_FATAL_DMA_ADDR are reported, the application
 * software must cease using the analog voltage measurement values provided by the ECU.
 * \endframe
 *
 * Safe state activation by the application software
 * -------------------------------------------------
 *
 * As documented in the _EcuSafeStateRequest_ function, the application software may request the activation of the safe
 * state with a user specific status value. In such a scenario, the reported ECU device is #TT_ECU_DEV_USR and the
 * provided status is reported with the offset #TT_STATUS_SCOPE_OFFS_ECU_USR.
 *
 *
 * Non-recoverable safe state
 * ==========================
 * \anchor tt_ecu_safe_fault
 *
 * The safe state #E_TT_ECU_STATE_SAFE_STATE is irrevocable and cannot be left during runtime: The application software
 * has to at least initiate a software reset such that upon boot the diagnostics of the I/O Driver are reset and the
 * application can start over.
 *
 * This is, however, not possible for all conditions that lead to the activation of the safe state: The safety measures
 * implemented by the I/O Driver include the configuration of the alarm system used by the Aurix Safety Management
 * Unit (SMU).
 *
 * - The SMU is configured to execute certain tests, outlined in the \ref tt_ecu_smu_alarms "ECU SMU alarm table".
 * - In case any such test fails, the SMU reports the matching alarm in the #TtEcuSmuAlarmsType.
 * - For certain alarms and thus tests, the SMU is configured to enter its so called \e fault state.
 * - The I/O Driver monitors the SMU's state and reports that the safe state is active in case the SMU is its
 *   \e fault state.
 *
 * In case the SMU enters its \e fault state and thereby activates the safe state, the \e EcuStatusGet function
 * reports the ECU device #TT_ECU_DEV_SMU as the device that activated the safe state. This safe state \b cannot be
 * left via a reset since the SMU fault state is non-recoverable. In such a case the safe state can only be left
 * via a power cycle of the microcontroller, which can be one of the following:
 *
 * - A power-on reset via the \ref tt_bat_cpu pins.
 * - A full sleep and wakeup cycle, e.g., via a \ref tt_t15 reset or any other supported wakeup source.
 *
 * \note For the latter case it is important that the ECU actually enters the sleep state. This is not necessarily
 *       the case if, e.g., a wakeup source is active while the ECU is still busy entering its sleep state. In such a
 *       case, the ECU would simply execute a reset without a power cycle of the MCU; the safe state is still active.
 *
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */
// clang-format on

#ifndef TT_ECU_H_FILE
#define TT_ECU_H_FILE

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
 * \section tt_ecu_diag_dev ECU diagnostic devices.
 * \name
 *
 * Each of the ECU devices represents a part of the ECU that is involved in the diagnosis, therefore each device has
 * its own status value.
 *
 * The device #TT_ECU_DEV_DRV is used by the I/O Driver in case of severe problems that do no longer allow a safe
 * execution, e.g., errors in the communication between I/O Driver tasks, software errors, or a failed user task
 * supervision by the WDT subsystem.
 *
 * The device #TT_ECU_DEV_SMU indicates that an alarm was triggered and the Aurix Safety Management Unit (SMU) has
 * activated the safe state.
 *
 * The device #TT_ECU_DEV_ADC represents the analog to digital conversion facility as a whole, including the EVADC
 * peripheral, the DMA constructs and the external _8-to-1_ analog multiplexer.
 *
 * \note Not all ECU variants are equipped with all listed ECU devices, e.g., the shift registers #TT_ECU_DEV_SHR may
 *       not exist on an ECU variant. For consistency across the ECU platform, however, the ECU devices are defined
 *       globally and the application software must consider all available ECU devices in its reporting.
 *
 * \note The status of the ECU device #TT_ECU_DEV_VMON is also influenced by the ECU devices #TT_ECU_DEV_WD and
 *       #TT_ECU_DEV_WD_SMU. In case the status of either #TT_ECU_DEV_WD or #TT_ECU_DEV_WD_SMU is not OK, then also the
 *       ECU device #TT_ECU_DEV_VMON will report an error status.
 *
 * \{ */
#define TT_ECU_DEV_WD          0U  /**< External window watchdog (software serviced). */
#define TT_ECU_DEV_WD_SMU      1U  /**< External SMU/FSP watchdog. */
#define TT_ECU_DEV_VMON        2U  /**< External voltage monitor. */
#define TT_ECU_DEV_SMU         3U  /**< Aurix Safety Management Unit (SMU). */
#define TT_ECU_DEV_REF_5V      4U  /**< 5 V reference voltage. */
#define TT_ECU_DEV_CM_REF      5U  /**< Current measurement reference. */
#define TT_ECU_DEV_HOUSING     6U  /**< Voltage between housing and ground voltage. */
#define TT_ECU_DEV_TIMER_IN_TH 7U  /**< Timer input comparator threshold voltage. */
#define TT_ECU_DEV_BOARD_TEMP  8U  /**< Board temperature. */
#define TT_ECU_DEV_RPP         9U  /**< Reverse polarity protection. */
#define TT_ECU_DEV_SHR         10U /**< Shift registers. */
#define TT_ECU_DEV_DRV         11U /**< I/O Driver. */
#define TT_ECU_DEV_USR         12U /**< User application. */
#define TT_ECU_DEV_ADC         13U /**< Analog to digital conversion. */
#define TT_ECU_DEV_MAX         14U /**< Maximum number of ECU devices. */
/** \} */

/**
 * \brief ECU device type.
 */
typedef uint8 TtEcuDevType;

/**
 * \brief ECU safety configuration.
 *
 * ## Initializing/deinitializing power outputs ##
 *
 * If output tests are enabled then power outputs can only be initialized before the startup tests are being executed.
 * Therefore, after the execution of the startup tests, it is no longer possible to initialize power outputs. However,
 * deinitializing and/or reinitializing power outputs that have been initialized \e before the startup tests have
 * been executed is still possible.
 *
 * ## Status sticky time
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 */
typedef struct
{
    uint16 statusStickyTime;  /**< Time in milliseconds a status persists until it is healed. */
    boolean outputTestEnable; /**< Enable the execution of the startup tests for the power outputs. */
} TtEcuCfgType;

/**
 * \brief ECU states.
 */
typedef enum
{
    E_TT_ECU_STATE_PRE_INIT = 0U, /**< Pre-init state. */
    E_TT_ECU_STATE_INIT,          /**< Initial state. */
    E_TT_ECU_STATE_STARTUP,       /**< Output tests have been enabled and the I/O initialization is complete. */
    E_TT_ECU_STATE_PRE_RUNNING,   /**< Startup tests are being executed. */
    E_TT_ECU_STATE_RUNNING,       /**< ECU is fully operational. Startup tests have been finished. */
    E_TT_ECU_STATE_SAFE_STATE,    /**< ECU is in the safe state. */
} TtEcuStateType;

#ifdef __cplusplus
}
#endif

#endif /* TT_ECU_H_FILE */