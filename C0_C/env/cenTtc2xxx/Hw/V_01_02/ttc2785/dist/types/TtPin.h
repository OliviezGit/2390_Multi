/**
 * \file TtPin.h
 *
 * \brief ECU pin and pin related types.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_PIN_H_FILE
#define TT_PIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPinCfg.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Value definition for an unavailable pin.
 */
#define TT_PIN_NA (TT_PIN_MAX)

/**
 * \brief Pin groups.
 *
 * A pin group represents a unique hardware part that handles a specific I/O pin. The following definitions combine pin
 * groups that are handled identically by the driver, e.g., #E_TT_PIN_GRP_PWM_HS_CM_FM is used for both, 4 A and 8 A PWM
 * pin groups, since they only differ in the supported limits.
 */
typedef enum
{
    E_TT_PIN_GRP_NA = 0U,       /**< Invalid pin group. */
    E_TT_PIN_GRP_ADC_4_MODE,    /**< \ref tt_adc_4_mode */
    E_TT_PIN_GRP_ADC_2_MODE,    /**< \ref tt_adc_2_mode */
    E_TT_PIN_GRP_TIN_SENT,      /**< \ref tt_tin_sent */
    E_TT_PIN_GRP_TIN_CL,        /**< \ref tt_tin_cl */
    E_TT_PIN_GRP_PWM_HS_CM_FM,  /**< \ref tt_pwm_hs_4a_cm_fm and \ref tt_pwm_hs_8a_cm_fm */
    E_TT_PIN_GRP_DOP_HS_CS_FM,  /**< \ref tt_dop_hs_4a_cs_fm */
    E_TT_PIN_GRP_DOP_HS_CS_LPO, /**< \ref tt_dop_hs_4a_cs_lpo */
    E_TT_PIN_GRP_PWM_LS_CM_FM,  /**< \ref tt_pwm_ls_4a_cm_fm */
    E_TT_PIN_GRP_PWM_LS_CM,     /**< \ref tt_pwm_ls_4a_cm */
    E_TT_PIN_GRP_DOP_LS_CM,     /**< \ref tt_dop_ls_4a_cm */
    E_TT_PIN_GRP_DOP_LS_CS,     /**< \ref tt_dop_ls_4a_cs */
    E_TT_PIN_GRP_SSP_5V,        /**< \ref tt_ssp_5v */
    E_TT_PIN_GRP_SSP_VAR,       /**< \ref tt_ssp_var */
    E_TT_PIN_GRP_STB,           /**< \ref tt_t15 and \ref tt_wake_up */
    E_TT_PIN_GRP_ESO_IN,        /**< \ref tt_eso_in */
    E_TT_PIN_GRP_ESO_OUT,       /**< \ref tt_eso_out */
    E_TT_PIN_GRP_BAT,           /**< \ref tt_bat_power and \ref tt_bat_cpu */
    E_TT_PIN_GRP_MAX
} TtPinGrpType;

/**
 * \brief Pin drivers.
 *
 * This group defines to which driver the pin group belongs to. E.g., the pin groups #E_TT_PIN_GRP_PWM_HS_CM_FM,
 * #E_TT_PIN_GRP_PWM_LS_CM_FM and #E_TT_PIN_GRP_PWM_LS_CM belong to the driver #E_TT_PIN_DRV_PWM because their
 * main function is handled by the PWM subsystems.
 */
typedef enum
{
    E_TT_PIN_DRV_NA = 0U, /**< No driver. */
    E_TT_PIN_DRV_ADC,     /**< Main function handled by the ADC and DIN driver. */
    E_TT_PIN_DRV_TIN,     /**< Main function handled by the TIN driver. */
    E_TT_PIN_DRV_PWM,     /**< Main function handled by the PWM driver. */
    E_TT_PIN_DRV_DOP,     /**< Main function handled by the DOP driver. */
    E_TT_PIN_DRV_LPO,     /**< Main function handled by the LPO driver. */
    E_TT_PIN_DRV_SENT,    /**< Main function handled by the SENT driver. */
    E_TT_PIN_DRV_SSP,     /**< Main function handled by the SSP driver. */
    E_TT_PIN_DRV_MAX
} TtPinDrvType;

/**
 * \brief Pin type.
 */
typedef uint16 TtPinType;

/**
 * \brief Pin group index type.
 */
typedef uint8 TtPinGrpIdxType;

/**
 * \brief Pin driver index type.
 */
typedef uint8 TtPinDrvIdxType;

/**
 * \name Invalid pin driver and group index.
 * \{ */
#define TT_PIN_GRP_IDX_NA (TT_UINT8_MAX)
#define TT_PIN_DRV_IDX_NA (TT_UINT8_MAX)
/** \} */

// Assertions for consistency checks of index types
TT_STATIC_ASSERT((TT_PIN_GRP_IDX_NA) == ((1UL << (8U * sizeof(TtPinGrpIdxType))) - 1U), "Invalid group index maxima.");
TT_STATIC_ASSERT((TT_PIN_DRV_IDX_NA) == ((1UL << (8U * sizeof(TtPinDrvIdxType))) - 1U), "Invalid driver index maxima.");

#ifdef __cplusplus
}
#endif

#endif /* TT_PIN_H_FILE */
