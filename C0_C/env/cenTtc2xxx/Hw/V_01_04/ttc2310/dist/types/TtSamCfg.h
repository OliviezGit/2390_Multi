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
 * \tracehead{10958913, Specification}
 * \section tt_sam_interfaces SAM interfaces.
 * \name
 * \{ */
#define TT_SAM_IFC_FLASH 0U
#define TT_SAM_IFC_FRAM  1U
#define TT_SAM_IFC_MAX   2U
/** \} */

/**
 * \tracehead{10958915, Specification}
 * \section tt_sam_memories Parameters of the NOR flash.
 * \name
 *
 * The Ttc2310 variant has a NOR flash #TT_SAM_IFC_FLASH. Memory areas must be erased before being written, every erase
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

/**
 * \tracehead{10958917, Specification}
 * \name Parameters of the FRAM.
 *
 * The Ttc2310 variant has an FRAM #TT_SAM_IFC_FRAM. This memory does not have a built-in erase operation. The erase
 * operation is simulated by the driver using a write buffer of size #TT_SAM_FRAM_ERASE_BUFFER_SIZE containing the
 * pattern #TT_SAM_FRAM_ERASE_PATTERN. Please refer to the documentation of the erase functions.
 * \{ */
#define TT_SAM_FRAM_SIZE ((64UL * 1024UL) / 8UL) /**< Total memory size in bytes. */
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_SAM_CFG_H_FILE */
