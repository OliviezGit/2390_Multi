/**
 * \file TtPinCfg.h
 *
 * \brief ECU specific pin connector definitions.
 *
 * \section tt_pin_groups_na Unsupported pin groups
 * **The following pin groups are not supported by this variant:**
 * - \ref tt_dop_hs_4a_cs_fm
 * - \ref tt_dop_ls_4a_cs
 * - \ref tt_dop_ls_4a_cm
 * - \ref tt_eso_in
 * - \ref tt_eso_out
 *
 * \section tt_tin_inc_pin_pairs Incremental encoder interfaces
 *
 * The combination of pins used to form an incremental encoder interface can't be chosen freely, i.e. is fixed in
 * hardware. The following table outlines the possible encoder mappings for this variant:
 *
 * | Encoder Interface  | Pin A       | Pin B       |
 * | ------------------ | ----------- | ----------- |
 * | Encoder 0          | #TT_PIN_AD4 | #TT_PIN_AD3 |
 * | Encoder 1          | #TT_PIN_AE4 | #TT_PIN_AE3 |
 * | Encoder 2          | #TT_PIN_DJ1 | #TT_PIN_DH1 |
 * | Encoder 3          | #TT_PIN_CK1 | #TT_PIN_CJ1 |
 * | Encoder 4          | #TT_PIN_AF4 | #TT_PIN_AF3 |
 * | Encoder 5          | #TT_PIN_AG4 | #TT_PIN_AG3 |
 * | Encoder 6          | #TT_PIN_AH4 | #TT_PIN_AH3 |
 * | Encoder 7          | #TT_PIN_AJ4 | #TT_PIN_AJ3 |
 *
 * \section tt_ssp_lpo_vout_supply_switch Switchable supply for LPO_VOUT mode
 *
 * The following subset of pins in \ref tt_dop_hs_4a_cs_lpo have a switchable supply which can be set
 * using the \c LpoSupplySet function, please refer to the documentation of the function for further details:
 * - #TT_PIN_BF2
 * - #TT_PIN_BE2
 * - #TT_PIN_BH2
 * - #TT_PIN_BG2
 *
 * \section tt_vout_variable_SSP Output voltage of variable sensor supply
 *
 * The required output voltage of the variable sensor supply is configured in **50 mV steps**. So, if it is not multiple
 * of 50 mV, driver SW will round it down to the nearest value that is multiple of 50 mV.
 *
 * \section tt_pwm_ls_hs_shared_tin PWM LS output timer feedback borrowing
 *
 * The following PWM low-side outputs without timer feedback can be operated in PWM mode if used in conjunction
 * with a PWM highside output in a half-bridge.
 *
 * | LS          | HS          |
 * | :---------- | :---------- |
 * | #TT_PIN_AB2 | #TT_PIN_AA1 |
 * | #TT_PIN_AA2 | #TT_PIN_AD1 |
 * | #TT_PIN_AC2 | #TT_PIN_AF1 |
 * | #TT_PIN_AD2 | #TT_PIN_CA1 |
 * | #TT_PIN_AE2 | #TT_PIN_CD1 |
 * | #TT_PIN_AF2 | #TT_PIN_CF1 |
 * | #TT_PIN_AG1 | #TT_PIN_CL2 |
 * | #TT_PIN_AG2 | #TT_PIN_BA1 |
 * | #TT_PIN_AH2 | #TT_PIN_BC1 |
 * | #TT_PIN_AH1 | #TT_PIN_BE1 |
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PIN_CFG_H_FILE
#define TT_PIN_CFG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPinGrpCfg.h"
#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \section tt_adc_4_mode ADC 4-mode
 * \name
 * \{ */
#define TT_PIN_BE4 (TT_PIN_ADC_4_MODE_00)
#define TT_PIN_BE3 (TT_PIN_ADC_4_MODE_01)
#define TT_PIN_BF4 (TT_PIN_ADC_4_MODE_02)
#define TT_PIN_BF3 (TT_PIN_ADC_4_MODE_03)
#define TT_PIN_BG4 (TT_PIN_ADC_4_MODE_04)
#define TT_PIN_BG3 (TT_PIN_ADC_4_MODE_05)
#define TT_PIN_BH4 (TT_PIN_ADC_4_MODE_06)
#define TT_PIN_BH3 (TT_PIN_ADC_4_MODE_07)
#define TT_PIN_CF3 (TT_PIN_ADC_4_MODE_08)
#define TT_PIN_CF4 (TT_PIN_ADC_4_MODE_09)
#define TT_PIN_CE4 (TT_PIN_ADC_4_MODE_10)
#define TT_PIN_CD4 (TT_PIN_ADC_4_MODE_11)
#define TT_PIN_CC4 (TT_PIN_ADC_4_MODE_12)
#define TT_PIN_CE3 (TT_PIN_ADC_4_MODE_13)
#define TT_PIN_CD3 (TT_PIN_ADC_4_MODE_14)
#define TT_PIN_CC3 (TT_PIN_ADC_4_MODE_15)
#define TT_PIN_DC3 (TT_PIN_ADC_4_MODE_16)
#define TT_PIN_DD3 (TT_PIN_ADC_4_MODE_17)
#define TT_PIN_DE3 (TT_PIN_ADC_4_MODE_18)
#define TT_PIN_DF3 (TT_PIN_ADC_4_MODE_19)
#define TT_PIN_DG3 (TT_PIN_ADC_4_MODE_20)
#define TT_PIN_DH3 (TT_PIN_ADC_4_MODE_21)
#define TT_PIN_DJ3 (TT_PIN_ADC_4_MODE_22)
#define TT_PIN_DK3 (TT_PIN_ADC_4_MODE_23)
#define TT_PIN_DG4 (TT_PIN_ADC_4_MODE_24)
#define TT_PIN_DH4 (TT_PIN_ADC_4_MODE_25)
#define TT_PIN_DJ4 (TT_PIN_ADC_4_MODE_26)
#define TT_PIN_DK4 (TT_PIN_ADC_4_MODE_27)
#define TT_PIN_CA4 (TT_PIN_ADC_4_MODE_28)
#define TT_PIN_CB4 (TT_PIN_ADC_4_MODE_29)
#define TT_PIN_CA3 (TT_PIN_ADC_4_MODE_30)
#define TT_PIN_CB3 (TT_PIN_ADC_4_MODE_31)
/** \} */

/**
 * \section tt_adc_2_mode ADC 2-mode
 * \name
 * \{ */
#define TT_PIN_DC4 (TT_PIN_ADC_2_MODE_00)
#define TT_PIN_DD4 (TT_PIN_ADC_2_MODE_01)
#define TT_PIN_DE4 (TT_PIN_ADC_2_MODE_02)
#define TT_PIN_DF4 (TT_PIN_ADC_2_MODE_03)
#define TT_PIN_DH2 (TT_PIN_ADC_2_MODE_04)
#define TT_PIN_DG2 (TT_PIN_ADC_2_MODE_05)
#define TT_PIN_CF2 (TT_PIN_ADC_2_MODE_06)
#define TT_PIN_CG2 (TT_PIN_ADC_2_MODE_07)
#define TT_PIN_CH2 (TT_PIN_ADC_2_MODE_08)
#define TT_PIN_CJ2 (TT_PIN_ADC_2_MODE_09)
#define TT_PIN_CG1 (TT_PIN_ADC_2_MODE_10)
#define TT_PIN_CH1 (TT_PIN_ADC_2_MODE_11)
#define TT_PIN_AK1 (TT_PIN_ADC_2_MODE_12)
#define TT_PIN_AK2 (TT_PIN_ADC_2_MODE_13)
/** \} */

/**
 * \section tt_tin_sent TIN/SENT
 * \name
 * \{ */
#define TT_PIN_AD4 (TT_PIN_TIN_SENT_00)
#define TT_PIN_AD3 (TT_PIN_TIN_SENT_01)
#define TT_PIN_AE4 (TT_PIN_TIN_SENT_02)
#define TT_PIN_AE3 (TT_PIN_TIN_SENT_03)
#define TT_PIN_DJ1 (TT_PIN_TIN_SENT_04)
#define TT_PIN_DH1 (TT_PIN_TIN_SENT_05)
#define TT_PIN_CK1 (TT_PIN_TIN_SENT_06)
#define TT_PIN_CJ1 (TT_PIN_TIN_SENT_07)
/** \} */

/**
 * \section tt_tin_cl TIN/CL
 * \name
 * \{ */
#define TT_PIN_AF4 (TT_PIN_TIN_CL_00)
#define TT_PIN_AF3 (TT_PIN_TIN_CL_01)
#define TT_PIN_AG4 (TT_PIN_TIN_CL_02)
#define TT_PIN_AG3 (TT_PIN_TIN_CL_03)
#define TT_PIN_AH4 (TT_PIN_TIN_CL_04)
#define TT_PIN_AH3 (TT_PIN_TIN_CL_05)
#define TT_PIN_AJ4 (TT_PIN_TIN_CL_06)
#define TT_PIN_AJ3 (TT_PIN_TIN_CL_07)
/** \} */

/**
 * \section tt_pwm_hs_4a_cm_fm PWM HS 4A+CM+FM
 * \name
 * \{ */
#define TT_PIN_AA1 (TT_PIN_PWM_HS_4A_CM_FM_00)
#define TT_PIN_AB1 (TT_PIN_PWM_HS_4A_CM_FM_01)
#define TT_PIN_AD1 (TT_PIN_PWM_HS_4A_CM_FM_02)
#define TT_PIN_AC1 (TT_PIN_PWM_HS_4A_CM_FM_03)
#define TT_PIN_AF1 (TT_PIN_PWM_HS_4A_CM_FM_04)
#define TT_PIN_AE1 (TT_PIN_PWM_HS_4A_CM_FM_05)
#define TT_PIN_CA1 (TT_PIN_PWM_HS_4A_CM_FM_06)
#define TT_PIN_CA2 (TT_PIN_PWM_HS_4A_CM_FM_07)
#define TT_PIN_CD1 (TT_PIN_PWM_HS_4A_CM_FM_08)
#define TT_PIN_CC1 (TT_PIN_PWM_HS_4A_CM_FM_09)
#define TT_PIN_CF1 (TT_PIN_PWM_HS_4A_CM_FM_10)
#define TT_PIN_CE1 (TT_PIN_PWM_HS_4A_CM_FM_11)
#define TT_PIN_CL2 (TT_PIN_PWM_HS_4A_CM_FM_12)
#define TT_PIN_CK2 (TT_PIN_PWM_HS_4A_CM_FM_13)
#define TT_PIN_BA1 (TT_PIN_PWM_HS_4A_CM_FM_14)
#define TT_PIN_AK3 (TT_PIN_PWM_HS_4A_CM_FM_15)
#define TT_PIN_BC1 (TT_PIN_PWM_HS_4A_CM_FM_16)
#define TT_PIN_BB1 (TT_PIN_PWM_HS_4A_CM_FM_17)
#define TT_PIN_BE1 (TT_PIN_PWM_HS_4A_CM_FM_18)
#define TT_PIN_BD1 (TT_PIN_PWM_HS_4A_CM_FM_19)
#define TT_PIN_BG1 (TT_PIN_PWM_HS_4A_CM_FM_20)
#define TT_PIN_BF1 (TT_PIN_PWM_HS_4A_CM_FM_21)
#define TT_PIN_BJ1 (TT_PIN_PWM_HS_4A_CM_FM_22)
#define TT_PIN_BH1 (TT_PIN_PWM_HS_4A_CM_FM_23)
#define TT_PIN_BL2 (TT_PIN_PWM_HS_4A_CM_FM_24)
#define TT_PIN_BK1 (TT_PIN_PWM_HS_4A_CM_FM_25)
#define TT_PIN_DD2 (TT_PIN_PWM_HS_4A_CM_FM_26)
#define TT_PIN_DC2 (TT_PIN_PWM_HS_4A_CM_FM_27)
#define TT_PIN_CB1 (TT_PIN_PWM_HS_4A_CM_FM_28)
#define TT_PIN_CB2 (TT_PIN_PWM_HS_4A_CM_FM_29)
#define TT_PIN_CD2 (TT_PIN_PWM_HS_4A_CM_FM_30)
#define TT_PIN_CC2 (TT_PIN_PWM_HS_4A_CM_FM_31)
#define TT_PIN_DB1 (TT_PIN_PWM_HS_4A_CM_FM_32)
#define TT_PIN_DA1 (TT_PIN_PWM_HS_4A_CM_FM_33)
#define TT_PIN_DD1 (TT_PIN_PWM_HS_4A_CM_FM_34)
#define TT_PIN_DC1 (TT_PIN_PWM_HS_4A_CM_FM_35)
#define TT_PIN_DF1 (TT_PIN_PWM_HS_4A_CM_FM_36)
#define TT_PIN_DE1 (TT_PIN_PWM_HS_4A_CM_FM_37)
#define TT_PIN_DL2 (TT_PIN_PWM_HS_4A_CM_FM_38)
#define TT_PIN_DK1 (TT_PIN_PWM_HS_4A_CM_FM_39)
/** \} */

/**
 * \section tt_dop_hs_4a_cs_fm DOP HS 4A+CS+FM
 * This ECU does not have any pins of this pin group.
 */

/**
 * \section tt_pwm_hs_8a_cm_fm PWM HS 8A+CM+FM
 * \name
 * \{ */
#define TT_PIN_AL1 (TT_PIN_PWM_HS_8A_CM_FM_00)
#define TT_PIN_AM1 (TT_PIN_PWM_HS_8A_CM_FM_01)
#define TT_PIN_DL1 (TT_PIN_PWM_HS_8A_CM_FM_02)
#define TT_PIN_DM1 (TT_PIN_PWM_HS_8A_CM_FM_03)
#define TT_PIN_CL1 (TT_PIN_PWM_HS_8A_CM_FM_04)
#define TT_PIN_CM1 (TT_PIN_PWM_HS_8A_CM_FM_05)
/** \} */

/**
 * \section tt_dop_hs_4a_cs_lpo DOP HS 4A+CS/LPO
 * \name
 * \{ */
#define TT_PIN_BB2 (TT_PIN_DOP_HS_4A_CS_LPO_00)
#define TT_PIN_BA2 (TT_PIN_DOP_HS_4A_CS_LPO_01)
#define TT_PIN_BD2 (TT_PIN_DOP_HS_4A_CS_LPO_02)
#define TT_PIN_BC2 (TT_PIN_DOP_HS_4A_CS_LPO_03)
#define TT_PIN_BF2 (TT_PIN_DOP_HS_4A_CS_LPO_04)
#define TT_PIN_BE2 (TT_PIN_DOP_HS_4A_CS_LPO_05)
#define TT_PIN_BH2 (TT_PIN_DOP_HS_4A_CS_LPO_06)
#define TT_PIN_BG2 (TT_PIN_DOP_HS_4A_CS_LPO_07)
#define TT_PIN_BK2 (TT_PIN_DOP_HS_4A_CS_LPO_08)
#define TT_PIN_BJ2 (TT_PIN_DOP_HS_4A_CS_LPO_09)
#define TT_PIN_BA3 (TT_PIN_DOP_HS_4A_CS_LPO_10)
#define TT_PIN_AL2 (TT_PIN_DOP_HS_4A_CS_LPO_11)
/** \} */

/**
 * \section tt_pwm_ls_4a_cm_fm PWM LS 4A+CM+FM
 * \name
 * \{ */
#define TT_PIN_AJ2 (TT_PIN_PWM_LS_4A_CM_FM_00)
#define TT_PIN_AJ1 (TT_PIN_PWM_LS_4A_CM_FM_01)
/** \} */

/**
 * \section tt_pwm_ls_4a_cm PWM LS 4A+CM
 * \name
 * \{ */
#define TT_PIN_AB2 (TT_PIN_PWM_LS_4A_CM_00)
#define TT_PIN_AA2 (TT_PIN_PWM_LS_4A_CM_01)
#define TT_PIN_AC2 (TT_PIN_PWM_LS_4A_CM_02)
#define TT_PIN_AD2 (TT_PIN_PWM_LS_4A_CM_03)
#define TT_PIN_AE2 (TT_PIN_PWM_LS_4A_CM_04)
#define TT_PIN_AF2 (TT_PIN_PWM_LS_4A_CM_05)
#define TT_PIN_AG1 (TT_PIN_PWM_LS_4A_CM_06)
#define TT_PIN_AG2 (TT_PIN_PWM_LS_4A_CM_07)
#define TT_PIN_AH2 (TT_PIN_PWM_LS_4A_CM_08)
#define TT_PIN_AH1 (TT_PIN_PWM_LS_4A_CM_09)
/** \} */

/**
 * \section tt_dop_ls_4a_cm DOP LS 4A+CM
 * This ECU does not have any pins of this pin group.
 */

/**
 * \section tt_dop_ls_4a_cs DOP LS 4A+CS
 * This ECU does not have any pins of this pin group.
 */

/**
 * \section tt_ssp_5v SSP_5V
 * \name
 * \{ */
#define TT_PIN_BD3 (TT_PIN_SSP_5V_00)
#define TT_PIN_BJ3 (TT_PIN_SSP_5V_01)
#define TT_PIN_CH4 (TT_PIN_SSP_5V_02)
#define TT_PIN_DK2 (TT_PIN_SSP_5V_03)
/** \} */

/**
 * \section tt_ssp_var SSP_VAR
 * \name
 * \{ */
#define TT_PIN_BL1 (TT_PIN_SSP_VAR)
/** \} */

/**
 * \section tt_t15 T15
 * \name
 * \{ */
#define TT_PIN_AK4 (TT_PIN_STB_T15)
/** \} */

/**
 * \section tt_wake_up Wake-Up
 * \name
 * \{ */
#define TT_PIN_AB3 (TT_PIN_STB_WAKEUP)
/** \} */

/**
 * \section tt_eso_in ESO IN
 * This ECU does not have any pins of this pin group.
 */

/**
 * \section tt_eso_out ESO OUT
 * This ECU does not have any pins of this pin group.
 */

/**
 * \section tt_bat_power BAT+ Power
 * \name
 * \{ */
#define TT_PIN_BL4 (TT_PIN_T30_POWER_A)
#define TT_PIN_BL3 (TT_PIN_T30_POWER_A)
#define TT_PIN_BM4 (TT_PIN_T30_POWER_A)
#define TT_PIN_BM3 (TT_PIN_T30_POWER_A)
#define TT_PIN_BM2 (TT_PIN_T30_POWER_A)
#define TT_PIN_DL4 (TT_PIN_T30_POWER_B)
#define TT_PIN_DL3 (TT_PIN_T30_POWER_B)
#define TT_PIN_DM4 (TT_PIN_T30_POWER_B)
#define TT_PIN_DM3 (TT_PIN_T30_POWER_B)
#define TT_PIN_DM2 (TT_PIN_T30_POWER_B)
/** \} */

/**
 * \section tt_bat_cpu BAT+ CPU
 * \name
 * \{ */
#define TT_PIN_BM1     (TT_PIN_T30_CPU)
#define TT_PIN_BM1_RPP (TT_PIN_T30_CPU_RPP)
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_PIN_CFG_H_FILE */
