/**
 * \file TtSamCfg.h
 *
 * \brief ECU specific definitions for SAM.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SAM_CFG_H_FILE
#define TT_SAM_CFG_H_FILE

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
 * \tracehead{10959099, Specification}
 * \section tt_sam_interfaces SAM interfaces.
 * \name
 * \{ */
#define TT_SAM_IFC_FLASH 0U
#define TT_SAM_IFC_MAX   1U
/** \} */

/**
 * \tracehead{10959101, Specification}
 * \section tt_sam_memories Parameters of the NOR flash.
 * \name
 *
 * The Ttc2385 variant has a NOR flash #TT_SAM_IFC_FLASH. Memory areas must be erased before being written, every erase
 * operation must be aligned with #TT_SAM_NOR_FLASH_SECTOR_SIZE, i.e., the address must be aligned with this value and
 * the erase length must be a multiple of TT_SAM_NOR_FLASH_SECTOR_SIZE.
 *
 * This memory has an internal page programming buffer of #TT_SAM_NOR_FLASH_PAGE_SIZE bytes. The functions provided
 * by the SAM driver therefore issues only a single write operation if the provided buffer is smaller than
 * the page size.
 *
 * \{ */
#define TT_SAM_NOR_FLASH_SIZE        ((128UL * 1024UL * 1024UL) / 8UL) /**< Total memory size in bytes. */
#define TT_SAM_NOR_FLASH_PAGE_SIZE   256U                              /**< Page size in bytes. */
#define TT_SAM_NOR_FLASH_SECTOR_SIZE 4096U                             /**< Sector size in bytes. */
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_SAM_CFG_H_FILE */
