/**
 * \file TtSswCfg.h
 *
 * \brief ECU specific definitions for SSW.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SSW_CFG_H_FILE
#define TT_SSW_CFG_H_FILE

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
 * \section tt_ssw_devices Safety switch devices.
 * \name
 *
 * Internal safety switch and reverse polarity protection devices.
 * \{ */
#define TT_SSW_DEV_RPP_A (0U)
#define TT_SSW_DEV_RPP_B (1U)
#define TT_SSW_DEV_SW_A  (2U)
#define TT_SSW_DEV_SW_B  (3U)
#define TT_SSW_DEV_SW_C  (4U)
#define TT_SSW_DEV_MAX   (5U)
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_SSW_CFG_H_FILE */
