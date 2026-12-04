/**
 * \file TtSspCfg.h
 *
 * \brief ECU specific definitions for SSP.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SSP_CFG_H_FILE
#define TT_SSP_CFG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPinCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10958903, Specification}
 * \section tt_lpo_supply_Var Variable sensor supply used as LPO supply voltage.
 *
 * This ECU has a switchable supply for LPO pins (see #TtSspLpoSupplyType). This definition provides the ECU pin
 * of the variable sensor supply that is used as supply for the LPO pins for the setting #E_TT_SSP_LPO_SUPPLY_SSP_VAR.
 */
#define TT_SSP_LPO_SUPPLY_SSP_VAR_PIN (TT_PIN_BL1)

#ifdef __cplusplus
}
#endif

#endif /* TT_SSP_CFG_H_FILE */
