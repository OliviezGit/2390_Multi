/**
 * \file TtPwm.h
 *
 * \brief Common definitions for PWM outputs (PWMs).
 *
 * Diagnosis of high-side PWM outputs {#tt_pwm_hs_diag}
 * ====================================================
 *
 * For \b high-side PWM outputs the diagnosis is run independent of the duty cycle settings. Open-load and
 * short-to-battery conditions, however, can only be distinguished with a duty cycle setting of _0_. Since this value is
 * controlled by the application, the following steps must be performed to correctly diagnose high-side PWM outputs
 * in case the duty cycle is not set to _0_:
 *
 * - If an open-load or short-to-battery condition is present on a PWM pin, the \e StatusGet function provides the
 *   status #TT_S_PWM_PULSE_LENGTHENED. Only if this status value is reported the following steps may be performed to
 *   trigger the refinement of the diagnosis.
 *
 * - To determine the actual status of the pin, the application has to set the duty cycle to _0_ using the
 *   \e DutyCycleSet function. The status will change to #TT_S_PWM_BUSY to indicate that the refinement for
 *   the diagnosis value has been initiated. For high-side outputs used in conjunction with a low-side output as
 *   redundant shut-off path the low-side output must be enabled during this phase.
 *
 * - Setting the duty cycle to a value that is not _0_ while the diagnosis is running will abort the diagnosis.
 *   The \e StatusGet function will continue to provide #TT_S_PWM_PULSE_LENGTHENED for as long as the error is present.
 *
 * - In case the duty cycle is not modified and thus constantly set to _0_ during the diagnosis, the \e StatusGet
 *   function will eventually provide either #TT_S_PWM_OPEN_LOAD or #TT_S_PWM_SHORT_BAT as pin status, depending on the
 *   actual error condition. Please notice that in case of a temporary short or a **loose connection** the
 *   diagnosis may resolve to #TT_S_OK instead of the aforementioned status values, while the error condition
 *   is not active (e.g., valid contact for loose connection).
 *
 * \note For high-side PWM outputs using the *Diagnostic Margin* feature (see #TtPwmDiagModeType) the minimum pulse
 *       is disabled during the refinement for the diagnosis value: If the status #TT_S_PWM_PULSE_LENGTHENED is
 *       present on a pin and the user calls \e DutyCycleSet with a duty cycle _0_, the I/O Driver disables the
 *       minimum pulse in order to be able to diagnose a #TT_S_PWM_OPEN_LOAD or #TT_S_PWM_SHORT_BAT condition. The
 *       diagnostic margin remains disabled until the status changes to #TT_S_OK.
 *
 * \note If the *Diagnostic Margin* feature is not enabled for a high-side PWM output the I/O Driver can only diagnose
 *       a #TT_S_PWM_PULSE_LENGTHENED condition if the duty cycle is never at _0 %_ or _100 %_, i.e., the application
 *       must ensure that the correct margins are applied.
 *
 * Diagnosis of low-side PWM outputs {#tt_pwm_ls_diag}
 * ===================================================
 *
 * For \b low-side PWM outputs diagnosis for open-load is only possible with a duty cycle of _0_. In contrast to the
 * high-side PWMs the status #TT_S_PWM_PULSE_LENGTHENED is not necessarily reported if an open-load is present on the
 * PWM pin. To correctly diagnose low-side PWM outputs:
 *
 * - In case #TT_S_PWM_PULSE_LENGTHENED is reported, e.g., due to a short-to-GND or short to another PWM output
 *   the same procedure as documented for the high-side PWMs must be applied, i.e., the duty cycle is set to _0_
 *   by the application; the \e StatusGet function will eventually provide the correct status (e.g., #TT_S_PWM_OPEN_LOAD
 *   or #TT_S_PWM_SHORT_GND).
 *
 * - In case the duty cycle is _>0_ the status #TT_S_OK may still be reported for pins with an open-load
 *   condition; for low-side PWMs it is necessary to set the duty cycle to _0_ to correctly diagnose open-load
 *   conditions: Once the duty cycle is set to _0_ the same mechanism as documented for the high-side PWMs
 *   will be triggered, i.e., the diagnosis will be started once the duty cycle is set to _0_.
 *
 * Restricted PWM outputs {#tt_pwm_restrictions}
 * =============================================
 *
 * Definitions
 * -----------
 *
 * "Stand-alone" setup refers to pins being used as PWM outputs without combining them with another pin. Using a pin
 *  as redundant shut-off path is not considered a "pin combination" in this sense since it only provides the means to
 *  disable another pin.
 *
 * "Half-bridge" setup means that a HS and LS output is hardwired to a push-pull stage with only the HS or LS output
 * being operated at a time. A half-bridge is one half of what is commonly known as H-bridge.
 *
 * "Static operation" means that for all affected pins the \e DutyCycleSet function translates the provided duty
 * cycle into a _0_ % or _100_ % value: For pins or modes that allow static operation only, the value
 * #TT_PWM_DUTY_CYCLE_STATIC_ON is interpreted as "on" and therefore  as _100_ % duty cycle. Every other value disables
 * the output.
 *
 * Restrictions
 * ------------
 *
 * The pins of the pin group \e tt_pwm_ls_4a_cm do not allow PWM operation in a stand-alone setup because they do not
 * have a timer feedback which - besides the current feedback - is also necessary for protecting the output. Therefore,
 * the outputs of this pin group only support static operation.
 *
 * The pins of the pin group \e tt_pwm_ls_4a_cm allow PWM operation only in mode #E_TT_PWM_DIAG_MODE_MOTOR_HBR when they
 * are used in a half-bridge setup together with a high-side PWM output from which they can borrow the timer feedback.
 * Refer to \ref tt_pwm_ls_hs_shared_tin for information about the possible pin combinations.
 *
 * \note Any pins that are configured with the mode #E_TT_PWM_DIAG_MODE_MOTOR_HBR_STATIC allow static operation
 *       only.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PWM_H_FILE
#define TT_PWM_H_FILE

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
 * \name Duty cycle values for controlling statically operated outputs.
 *
 * - #TT_PWM_DUTY_CYCLE_STATIC_OFF sets a duty cycle of 0 %.
 * - #TT_PWM_DUTY_CYCLE_STATIC_ON sets a duty cycle of 100 %.
 */
/** \{ */
#define TT_PWM_DUTY_CYCLE_STATIC_OFF 0x0000U
#define TT_PWM_DUTY_CYCLE_STATIC_ON  0xFFFFU
/** \} */

/**
 * \brief Diagnostic mode.
 *
 * Diagnostic Features
 * ===================
 *
 * ## Current Measurement Diagnostic
 *
 * Periodically checks the offset voltage of the current measurement amplifier to detect defects (stuck-at-low
 * conditions) in the current measurement circuit.
 *
 * \attention Modes that deactivate the *Current Measurement Diagnostic* **must not** be used for safety-related
 *            functions because it limits the diagnostic capability of the output. An inactive *Current Measurement
 *            Diagnostic* causes a malfunctioning current measurement circuit to go undetected by the driver.
 *
 * ## Timer Feedback Filter
 *
 * Applies a digital filter on the read back timer input signal to filter out noise, e.g., caused by conventional
 * electric DC motors (induced electric force and disturbance produced by the commutator).
 *
 * \attention Modes that activate the *Timer Feedback Filter* **must not** be used for safety-related functions because
 *            it limits the diagnostic capability of the output. An active *Timer Feedback Filter* may cause shorts to
 *            other signal sources to go undetected by the driver. Enabling this filter also increases the interrupt
 *            load and thus CPU time consumption of the driver.
 *
 * ## Diagnostic Margin
 *
 * Applies diagnostic margins to the duty cycle. If this feature is activated the pulse width of the PWM signal is held
 * in the following range:
 *
 * *T_on_min <= T_pw <= T-T_off_min*, where
 * - \e T         .. period time,
 * - \e T_on_min  .. minimal on time,
 * - \e T_off_min .. minimal off-time,
 * - \e T_pw      .. pulse width.
 *
 * Refer to \ref doc_ref "[FAM-SYSM]" for detailed values of \e T_on_min and \e T_off_min. Applying diagnostic margins
 * allows the PWM diagnostics to detect open-load \b or short-to-battery conditions independently of the target duty
 * cycle since the output signal is alternating at any time.
 *
 * The PWM diagnostics, however, are not able to distinguish between an open-load or short-to-battery conditions until
 * the PWM signal is disabled entirely, including the diagnostic margin itself. The sequence to disable the PWM signal
 * _for diagnosis_ is described in detail in \ref tt_pwm_hs_diag.
 *
 * This feature is available only on high-side PWMs and has no effect on low-side PWMs. For safety-related applications
 * it is highly recommended to chose a mode that includes this feature.
 *
 * Mode Details
 * ============
 *
 * ## High-side PWMs
 *
 * | Mode                                 | Current Measurement Diagnostic | Timer Feedback Filter | Diagnostic Margin |
 * | :----------------------------------- | :----------------------------: | :-------------------: | :---------------: |
 * | #E_TT_PWM_DIAG_MODE_SAFE             |               ON               |          OFF          |        ON         |
 * | #E_TT_PWM_DIAG_MODE_DEFAULT          |               ON               |          OFF          |        OFF        |
 * | #E_TT_PWM_DIAG_MODE_MOTOR_HBR        |               ON               |          ON           |        OFF        |
 * | #E_TT_PWM_DIAG_MODE_MOTOR_HBR_STATIC |               OFF              |          OFF          |        OFF        |
 * | #E_TT_PWM_DIAG_MODE_MOTOR            |               ON               |          ON           |        OFF        |
 *
 * ## Low-side PWMs
 *
 * | Mode                                 | Timer Feedback Filter |
 * | :----------------------------------- | :-------------------: |
 * | #E_TT_PWM_DIAG_MODE_DEFAULT          |          OFF          |
 * | #E_TT_PWM_DIAG_MODE_MOTOR_HBR        |          ON           |
 * | #E_TT_PWM_DIAG_MODE_MOTOR_HBR_STATIC |          OFF          |
 * | #E_TT_PWM_DIAG_MODE_MOTOR            |          ON           |
 *
 * ## H-bridge setup
 *
 * \verbatim
 * hs0       hs1
 *  |         |
 *  |         |
 *  |---(M)---|
 *  |         |
 *  |         |
 * ls0       ls1
 * \endverbatim
 *
 * As shown in the drawing above, an H-bridge consists of the two half-bridges formed by hs0/ls0 and hs1/ls1. In case
 * low-side outputs of the pin group \ref tt_pwm_ls_4a_cm are used for PWM operation the statically operated high-side
 * outputs of a half-bridge must be initialized first using the mode #E_TT_PWM_DIAG_MODE_MOTOR_HBR_STATIC. Afterwards,
 * the low-side outputs of the pin group \ref tt_pwm_ls_4a_cm can be initialized for PWM operation using the mode
 * E_TT_PWM_DIAG_MODE_MOTOR_HBR.
 *
 * Refer to
 * - \ref tt_pwm_ls_hs_shared_tin for possible pin combinations when using pins of group \ref tt_pwm_ls_4a_cm for PWM
 *   operation in an H-bridge setup.
 * - \ref doc_ref "[FAM-SYSM]" for detailed instructions regarding the H-Bridge setup.
 */
typedef enum
{
    /** Default diagnostic mode. This mode is **highly recommended** for safety-related applications and recommended
     * in general for all ohmic and inductive loads. */
    E_TT_PWM_DIAG_MODE_SAFE,
    /** Mode providing the minimum required diagnostic capability for safety-related applications. If there are
     * indications against applying the diagnostic margin that is being activated by the mode #E_TT_PWM_DIAG_MODE_SAFE
     * then this mode can be selected instead. It, however, comes with the penalty that open-load/short-to-battery
     * cannot be detected with every set target duty cycle (see \ref tt_pwm_hs_diag). */
    E_TT_PWM_DIAG_MODE_DEFAULT,
    /** Diagnostic mode for controlling electric DC motors in an H-bridge setup for the output that is applying the
     *  PWM signal. */
    E_TT_PWM_DIAG_MODE_MOTOR_HBR,
    /** Diagnostic mode for controlling electric DC motors in an H-bridge setup for the output that is applying the
     *  static signal. Independent of the output type the restrictions described in \ref tt_pwm_restrictions apply. */
    E_TT_PWM_DIAG_MODE_MOTOR_HBR_STATIC,
    /** Diagnostic mode for controlling electric DC motors in a single output setup. */
    E_TT_PWM_DIAG_MODE_MOTOR
} TtPwmDiagModeType;

/**
 * \brief PWM configuration parameters.
 *
 * ## Period time
 *
 * The field \e period configures the period time for current measurement. Values can be selected according to the
 * pin group and in the following ranges:
 * - For \ref tt_pwm_hs_4a_cm_fm in the range [1000 .. 20000] us
 * - For \ref tt_pwm_ls_4a_cm    in the range [250  .. 20000] us
 * - For \ref tt_pwm_ls_4a_cm_fm in the range [250  .. 20000] us
 * - For \ref tt_pwm_hs_8a_cm_fm in the range [1000 .. 20000] us
 *
 * In addition, the selectable values must be configured according to the following step size:
 * - In the range [  250 ..  5000] us in steps of  250 us
 * - In the range [ 5000 .. 10000] us in steps of  500 us
 * - In the range [10000 .. 20000] us in steps of 1000 us
 *
 * \note When using PWM low-side outputs in combination with PWM high-side outputs the configured period time on the
 *       statically operated output must be identical or at least a multiple of the output generating the PWM signal.
 *       Otherwise the current measurement will produce wrong measurement values. See also, \ref doc_ref "[FAM-SYSM]".
 *
 * ## Redundant shut-off pin
 *
 * For the application controlled redundant shut-off path of a safety-related high-side PWM output the field \e rsoPin
 * must be set to the connected low-side output. This field is only used for \b high-side PWM outputs, for low-side
 * outputs this option is not used and must be set to #TT_PIN_NA.
 *
 * When activating loads the application software must follow the following sequence:
 * - enable the \e rsoPin,
 * - enable the high-side output.
 *
 * When deactivating loads the application software must follow the following sequence:
 * - disable the high-side output,
 * - disable the \e rsoPin.
 *
 * From a safety perspective disabling the \e rsoPin is required if controlling the high-side output fails due to an
 * internal fault or an externally applied voltage.
 *
 * The field \e rsoPin is ignored entirely if output tests are disabled, see #TtEcuCfgType.
 *
 * \note The driver does not restrict the configuration of the \e rsoPin regardless of the selected \e diagMode: Any
 *       available diagnostic mode can be selected regardless of whether or not an \e rsoPin is configured. The
 *       application software must select the appropriate diagnostic mode. Please refer to \ref doc_ref "[FAM-SM]".
 *
 * ## Status sticky time
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 */
typedef struct
{
    uint32 period;              /**< Period time in microseconds. */
    uint16 statusStickyTime;    /**< Time in milliseconds a status persists until it is healed. */
    TtPinType rsoPin;           /**< Connected low-side output for application controlled redundant shut-off path. */
    TtPwmDiagModeType diagMode; /**< Diagnostic mode, see #TtPwmDiagModeType. */
} TtPwmCfgType;

#ifdef __cplusplus
}
#endif

#endif /* TT_PWM_H_FILE */
