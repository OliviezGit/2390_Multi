/**
 * \file TtDinCfgChk.h
 *
 * \brief Compile time assertions for the DIN configuration.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_DIN_CFG_CHK_H_FILE
#define TT_DIN_CFG_CHK_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtDin.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

// TT_DIN_STB_HIGH_MAX is configured to TT_UINT16_MAX, therefore highMax must be two bytes of size.
TT_STATIC_ASSERT(TT_SIZEOF_MEMBER(TtDinThresholdsType, highMax) == 2U, "Align TT_DIN_STB_HIGH_MAX to datatype maximum");

#ifdef __cplusplus
}
#endif

#endif /* TT_DIN_CFG_CHK_H_FILE */
