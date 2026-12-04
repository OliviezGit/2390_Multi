/**
 * \file TtTinCfg.h
 *
 * \brief ECU specific definitions for TIN.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_TIN_CFG_H_FILE
#define TT_TIN_CFG_H_FILE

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
 * \tracehead{11115947, Specification}
 * \brief Maximum number of TIN measurements.
 *
 * The definition #TT_TIN_NUM_SAMPLES specifies the maximum number consecutive measurement samples that can be provided
 * for timer inputs. See also, #TtTinPwdCfgType.
 */
#define TT_TIN_NUM_SAMPLES 8U

#ifdef __cplusplus
}
#endif

#endif /* TT_TIN_CFG_H_FILE */
