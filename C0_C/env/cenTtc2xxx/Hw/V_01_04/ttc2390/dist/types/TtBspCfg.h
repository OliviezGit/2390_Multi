/**
 * \file TtBspCfg.h
 *
 * \brief ECU specific definitions for BSP.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_BSP_CFG_H_FILE
#define TT_BSP_CFG_H_FILE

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
 * \tracehead{10959231, Specification}
 * \brief Number of CPU cores of the Ttc2390 variant.
 *
 * \note This definition uses the signed type since the index is defined as linker symbol, which does not support
 *       the _U_ suffix. Coprocessors such as the Hardware Security Module (HSM) do not count as CPU cores.
 */
#define TT_BSP_NUMBER_OF_CORES 6

/**
 * \tracehead{10959233, Specification}
 * \brief Number of lockstep CPU cores of the Ttc2390 variant.
 *
 * All A2G MCUs use the following CPU layout: The lockstep cores are the cores with the lowest indices, the indices
 * of the non-lockstep start after the highest index of the lockstep cores.
 *
 * E.g., The Tc39xx has 4 lockstep cores and 2 non-lockstep cores. Therefore, the cores with the indices 0, 1, 2, 3 are
 * the lockstep cores, the cores with indices 4, 5 are non-lockstep cores.
 *
 * \attention Non-lockstep cores cannot be used for safety-related applications and must be isolated using the BUS MPU
 *            to guarantee freedom from interference with safety-related applications running on the lockstep cores.
 */
#define TT_BSP_NUMBER_OF_LOCKSTEP_CORES 4U

#ifdef __cplusplus
}
#endif

#endif /* TT_BSP_CFG_H_FILE */
