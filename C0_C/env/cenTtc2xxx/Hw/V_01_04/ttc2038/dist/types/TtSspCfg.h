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
 * \tracehead{11115943, Specification}
 * \section tt_lpo_supply_Var Variable sensor supply used as LPO supply voltage.
 *
 * This ECU does **not** have a variable sensor supply and therefore also no switchable supply for LPO pins.
 * (see #TtSspLpoSupplyType).
 */
#define TT_SSP_LPO_SUPPLY_SSP_VAR_PIN (TT_PIN_NA)

#ifdef __cplusplus
}
#endif

#endif /* TT_SSP_CFG_H_FILE */
