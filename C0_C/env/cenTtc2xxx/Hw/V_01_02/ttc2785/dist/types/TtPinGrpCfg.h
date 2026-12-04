/**
 * \file TtPinGrpCfg.h
 *
 * \brief ECU specific pin definitions, by group.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PIN_GRP_CFG_H_FILE
#define TT_PIN_GRP_CFG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \name ADC 4-mode
 * \{ */
#define TT_PIN_ADC_4_MODE_00    0U
#define TT_PIN_ADC_4_MODE_01    1U
#define TT_PIN_ADC_4_MODE_02    2U
#define TT_PIN_ADC_4_MODE_03    3U
#define TT_PIN_ADC_4_MODE_04    4U
#define TT_PIN_ADC_4_MODE_05    5U
#define TT_PIN_ADC_4_MODE_06    6U
#define TT_PIN_ADC_4_MODE_07    7U
#define TT_PIN_ADC_4_MODE_08    8U
#define TT_PIN_ADC_4_MODE_09    9U
#define TT_PIN_ADC_4_MODE_10    10U
#define TT_PIN_ADC_4_MODE_11    11U
#define TT_PIN_ADC_4_MODE_12    12U
#define TT_PIN_ADC_4_MODE_13    13U
#define TT_PIN_ADC_4_MODE_14    14U
#define TT_PIN_ADC_4_MODE_15    15U
#define TT_PIN_ADC_4_MODE_16    16U
#define TT_PIN_ADC_4_MODE_17    17U
#define TT_PIN_ADC_4_MODE_18    18U
#define TT_PIN_ADC_4_MODE_19    19U
#define TT_PIN_ADC_4_MODE_20    20U
#define TT_PIN_ADC_4_MODE_21    21U
#define TT_PIN_ADC_4_MODE_22    22U
#define TT_PIN_ADC_4_MODE_23    23U
#define TT_PIN_ADC_4_MODE_24    24U
#define TT_PIN_ADC_4_MODE_25    25U
#define TT_PIN_ADC_4_MODE_26    26U
#define TT_PIN_ADC_4_MODE_27    27U
#define TT_PIN_ADC_4_MODE_28    28U
#define TT_PIN_ADC_4_MODE_29    29U
#define TT_PIN_ADC_4_MODE_30    30U
#define TT_PIN_ADC_4_MODE_31    31U
#define TT_PIN_ADC_4_MODE_COUNT 32U
/** \} */

/**
 * \name ADC 2-mode
 * \{ */
#define TT_PIN_ADC_2_MODE_00    32U
#define TT_PIN_ADC_2_MODE_01    33U
#define TT_PIN_ADC_2_MODE_02    34U
#define TT_PIN_ADC_2_MODE_03    35U
#define TT_PIN_ADC_2_MODE_04    36U
#define TT_PIN_ADC_2_MODE_05    37U
#define TT_PIN_ADC_2_MODE_06    38U
#define TT_PIN_ADC_2_MODE_07    39U
#define TT_PIN_ADC_2_MODE_08    40U
#define TT_PIN_ADC_2_MODE_09    41U
#define TT_PIN_ADC_2_MODE_10    42U
#define TT_PIN_ADC_2_MODE_11    43U
#define TT_PIN_ADC_2_MODE_12    44U
#define TT_PIN_ADC_2_MODE_13    45U
#define TT_PIN_ADC_2_MODE_COUNT 14U
/** \} */

/**
 * \name TIN/SENT
 * \{ */
#define TT_PIN_TIN_SENT_00    46U
#define TT_PIN_TIN_SENT_01    47U
#define TT_PIN_TIN_SENT_02    48U
#define TT_PIN_TIN_SENT_03    49U
#define TT_PIN_TIN_SENT_04    50U
#define TT_PIN_TIN_SENT_05    51U
#define TT_PIN_TIN_SENT_06    52U
#define TT_PIN_TIN_SENT_07    53U
#define TT_PIN_TIN_SENT_COUNT 8U
/** \} */

/**
 * \name TIN/CL
 * \{ */
#define TT_PIN_TIN_CL_00    54U
#define TT_PIN_TIN_CL_01    55U
#define TT_PIN_TIN_CL_02    56U
#define TT_PIN_TIN_CL_03    57U
#define TT_PIN_TIN_CL_04    58U
#define TT_PIN_TIN_CL_05    59U
#define TT_PIN_TIN_CL_06    60U
#define TT_PIN_TIN_CL_07    61U
#define TT_PIN_TIN_CL_COUNT 8U
/** \} */

/**
 * \name PWM HS 4A+CM+FM
 * \{ */
#define TT_PIN_PWM_HS_4A_CM_FM_00    62U
#define TT_PIN_PWM_HS_4A_CM_FM_01    63U
#define TT_PIN_PWM_HS_4A_CM_FM_02    64U
#define TT_PIN_PWM_HS_4A_CM_FM_03    65U
#define TT_PIN_PWM_HS_4A_CM_FM_04    66U
#define TT_PIN_PWM_HS_4A_CM_FM_05    67U
#define TT_PIN_PWM_HS_4A_CM_FM_06    68U
#define TT_PIN_PWM_HS_4A_CM_FM_07    69U
#define TT_PIN_PWM_HS_4A_CM_FM_08    70U
#define TT_PIN_PWM_HS_4A_CM_FM_09    71U
#define TT_PIN_PWM_HS_4A_CM_FM_10    72U
#define TT_PIN_PWM_HS_4A_CM_FM_11    73U
#define TT_PIN_PWM_HS_4A_CM_FM_12    74U
#define TT_PIN_PWM_HS_4A_CM_FM_13    75U
#define TT_PIN_PWM_HS_4A_CM_FM_14    76U
#define TT_PIN_PWM_HS_4A_CM_FM_15    77U
#define TT_PIN_PWM_HS_4A_CM_FM_16    78U
#define TT_PIN_PWM_HS_4A_CM_FM_17    79U
#define TT_PIN_PWM_HS_4A_CM_FM_18    80U
#define TT_PIN_PWM_HS_4A_CM_FM_19    81U
#define TT_PIN_PWM_HS_4A_CM_FM_20    82U
#define TT_PIN_PWM_HS_4A_CM_FM_21    83U
#define TT_PIN_PWM_HS_4A_CM_FM_22    84U
#define TT_PIN_PWM_HS_4A_CM_FM_23    85U
#define TT_PIN_PWM_HS_4A_CM_FM_24    86U
#define TT_PIN_PWM_HS_4A_CM_FM_25    87U
#define TT_PIN_PWM_HS_4A_CM_FM_26    88U
#define TT_PIN_PWM_HS_4A_CM_FM_27    89U
#define TT_PIN_PWM_HS_4A_CM_FM_28    90U
#define TT_PIN_PWM_HS_4A_CM_FM_29    91U
#define TT_PIN_PWM_HS_4A_CM_FM_30    92U
#define TT_PIN_PWM_HS_4A_CM_FM_31    93U
#define TT_PIN_PWM_HS_4A_CM_FM_32    94U
#define TT_PIN_PWM_HS_4A_CM_FM_33    95U
#define TT_PIN_PWM_HS_4A_CM_FM_34    96U
#define TT_PIN_PWM_HS_4A_CM_FM_35    97U
#define TT_PIN_PWM_HS_4A_CM_FM_36    98U
#define TT_PIN_PWM_HS_4A_CM_FM_37    99U
#define TT_PIN_PWM_HS_4A_CM_FM_38    100U
#define TT_PIN_PWM_HS_4A_CM_FM_39    101U
#define TT_PIN_PWM_HS_4A_CM_FM_COUNT 40U
/** \} */

/**
 * \name PWM HS 8A+CM+FM
 * \{ */
#define TT_PIN_PWM_HS_8A_CM_FM_00    102U
#define TT_PIN_PWM_HS_8A_CM_FM_01    103U
#define TT_PIN_PWM_HS_8A_CM_FM_02    104U
#define TT_PIN_PWM_HS_8A_CM_FM_03    105U
#define TT_PIN_PWM_HS_8A_CM_FM_04    106U
#define TT_PIN_PWM_HS_8A_CM_FM_05    107U
#define TT_PIN_PWM_HS_8A_CM_FM_COUNT 6U
/** \} */

/**
 * \name DOP HS 4A+CS/LPO
 * \{ */
#define TT_PIN_DOP_HS_4A_CS_LPO_00    108U
#define TT_PIN_DOP_HS_4A_CS_LPO_01    109U
#define TT_PIN_DOP_HS_4A_CS_LPO_02    110U
#define TT_PIN_DOP_HS_4A_CS_LPO_03    111U
#define TT_PIN_DOP_HS_4A_CS_LPO_04    112U
#define TT_PIN_DOP_HS_4A_CS_LPO_05    113U
#define TT_PIN_DOP_HS_4A_CS_LPO_06    114U
#define TT_PIN_DOP_HS_4A_CS_LPO_07    115U
#define TT_PIN_DOP_HS_4A_CS_LPO_08    116U
#define TT_PIN_DOP_HS_4A_CS_LPO_09    117U
#define TT_PIN_DOP_HS_4A_CS_LPO_10    118U
#define TT_PIN_DOP_HS_4A_CS_LPO_11    119U
#define TT_PIN_DOP_HS_4A_CS_LPO_COUNT 12U
/** \} */

/**
 * \name PWM LS 4A+CM+FM
 * \{ */
#define TT_PIN_PWM_LS_4A_CM_FM_00    120U
#define TT_PIN_PWM_LS_4A_CM_FM_01    121U
#define TT_PIN_PWM_LS_4A_CM_FM_COUNT 2U
/** \} */

/**
 * \name DOP HS 4A+CS+FM
 * \{ */
#define TT_PIN_DOP_HS_4A_CS_FM_COUNT 0U
/** \} */

/**
 * \name PWM LS 4A+CM
 * \{ */
#define TT_PIN_PWM_LS_4A_CM_00    122U
#define TT_PIN_PWM_LS_4A_CM_01    123U
#define TT_PIN_PWM_LS_4A_CM_02    124U
#define TT_PIN_PWM_LS_4A_CM_03    125U
#define TT_PIN_PWM_LS_4A_CM_04    126U
#define TT_PIN_PWM_LS_4A_CM_05    127U
#define TT_PIN_PWM_LS_4A_CM_06    128U
#define TT_PIN_PWM_LS_4A_CM_07    129U
#define TT_PIN_PWM_LS_4A_CM_08    130U
#define TT_PIN_PWM_LS_4A_CM_09    131U
#define TT_PIN_PWM_LS_4A_CM_COUNT 10U
/** \} */

/**
 * \name DOP LS 4A+CM
 * \{ */
#define TT_PIN_DOP_LS_4A_CM_COUNT 0U
/** \} */

/**
 * \name DOP LS 4A+CS
 * \{ */
#define TT_PIN_DOP_LS_4A_CS_COUNT 0U
/** \} */

/**
 * \name SSP_5V
 * \{ */
#define TT_PIN_SSP_5V_00    132U
#define TT_PIN_SSP_5V_01    133U
#define TT_PIN_SSP_5V_02    134U
#define TT_PIN_SSP_5V_03    135U
#define TT_PIN_SSP_5V_COUNT 4U
/** \} */

/**
 * \name SSP_VAR
 * \{ */
#define TT_PIN_SSP_VAR       136U
#define TT_PIN_SSP_VAR_COUNT 1U
/** \} */

/**
 * \name STB
 * \{ */
#define TT_PIN_STB_T15    137U
#define TT_PIN_STB_WAKEUP 138U
#define TT_PIN_STB_COUNT  2U
/** \} */

/**
 * \name ESO IN
 * \{ */
#define TT_PIN_ESO_IN_COUNT 0U
/** \} */

/**
 * \name ESO OUT
 * \{ */
#define TT_PIN_ESO_OUT_COUNT 0U
/** \} */

/**
 * \name BAT+ Power
 * \{ */
#define TT_PIN_T30_POWER_A 139U
#define TT_PIN_T30_POWER_B 140U
#define TT_PIN_T30_CPU     141U
#define TT_PIN_T30_CPU_RPP 142U
#define TT_PIN_BAT_COUNT   4U
/** \} */

/**
 * \brief Number of pins.
 *
 * The definition #TT_PIN_MAX is set to the highest pin index plus _1_ and thus to the number of entries in the pin
 * configuration table.
 *
 * \note This list of pins does not include communication interfaces.
 */
#define TT_PIN_MAX 143U

#ifdef __cplusplus
}
#endif

#endif /* TT_PIN_GRP_CFG_H_FILE */
