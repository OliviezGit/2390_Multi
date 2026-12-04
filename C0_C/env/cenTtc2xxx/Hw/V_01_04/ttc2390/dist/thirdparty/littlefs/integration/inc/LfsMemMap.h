/**
 * \file LfsMemMap.h
 *
 * \brief Memory mapping for the Lfs integration.
 *
 * \e Lfs is developed as a \b non-safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

// Using a dedicated guard for the correct use of this MemMap file.
#if defined(LFS_MEM_MAP_ONCE) || !(defined(LFS_MEM_MAP))
#error "Multiple inclusions or missing subsystem definition detected for MemMap file"
#else
#define LFS_MEM_MAP_ONCE
#endif // parasoft-suppress MISRAC2012-DIR_4_10-a "MemMap files use different include-guards"

#ifndef LFS_MEMMAP_H_FILE
#define LFS_MEMMAP_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtMemMap.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Text.
 */
#define TT_MEM_MAP_DECL_TEXT TT_MEM_MAP_DECL_SEC(.text.app.lfs, TT_MEM_MAP_FLAGS_TEXT())

#ifdef __cplusplus
}
#endif

#endif /* LFS_MEMMAP_H_FILE */