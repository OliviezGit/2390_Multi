/**
 * \file LfsChk.h
 *
 * \brief Header for checking provided compile time parameters.
 *
 * \e LfsTc3xx is developed as a \b non-safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef LFS_CHK_H_FILE
#define LFS_CHK_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "lfs.h"

// parasoft-begin-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4 "Basic type 'int' is used by LFS"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Compile-Time check of provided options
 **********************************************************************************************************************/

#if !defined(LFS_NO_MALLOC) || (defined(LFS_NO_MALLOC) && (LFS_NO_MALLOC != 1U))
#error "Invalid Build Configuration: LFS option LFS_NO_MALLOC must be set"
#endif

#if !defined(LFS_NO_DEBUG) || (defined(LFS_NO_DEBUG) && (LFS_NO_DEBUG != 1U))
#error "Invalid Build Configuration: LFS option LFS_NO_DEBUG must be set"
#endif

#if !defined(LFS_NO_WARN) || (defined(LFS_NO_WARN) && (LFS_NO_WARN != 1U))
#error "Invalid Build Configuration: LFS option LFS_NO_WARN must be set"
#endif

#if !defined(LFS_NO_ERROR) || (defined(LFS_NO_ERROR) && (LFS_NO_ERROR != 1U))
#error "Invalid Build Configuration: LFS option LFS_NO_ERROR must be set"
#endif

#if !defined(LFS_THREADSAFE) || (defined(LFS_THREADSAFE) && (LFS_THREADSAFE != 1U))
#error "Invalid Build Configuration: LFS option LFS_THREADSAFE must be set"
#endif

#ifdef __cplusplus
}
#endif

// parasoft-end-suppress MISRA2004-6_3_b-3 MISRAC2012-DIR_4_6-b-4

#endif /* LFS_CHK_H_FILE */
