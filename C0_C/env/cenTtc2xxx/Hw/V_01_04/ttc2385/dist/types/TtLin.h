/**
 * \file TtLin.h
 *
 * \brief Common definitions for the Local Interconnect Network (LIN).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_LIN_H_FILE
#define TT_LIN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtLinCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Inclusive maximum value for LIN header IDs (6 bit value).
 */
#define TT_LIN_ID_MAX (63U)

/**
 * \name LIN data length limits.
 *
 * \{ */
#define TT_LIN_DATA_LENGTH_MIN (1U) /**< Minimum data length of a LIN frame. */
#define TT_LIN_DATA_LENGTH_MAX (8U) /**< Maximum data length of a LIN frame. */
/** \} */

/**
 * \brief LIN interface type.
 */
typedef uint16 TtLinIfcType;

/**
 * \brief LIN checksum type.
 */
typedef enum
{
    E_TT_LIN_CHECKSUM_CLASSIC = 0U, /**< Classic checksum for LIN version 1.3. */
    E_TT_LIN_CHECKSUM_ENHANCED,     /**< Enhanced checksum for LIN version 2.0 and higher. */
    E_TT_LIN_CHECKSUM_MAX           /**< Invalid checksum configuration. */
} TtLinChecksumType;

/**
 * \brief LIN baudrate type.
 */
typedef TtSciBaudrateType TtLinBaudrateType;

/**
 * \brief LIN message type.
 *
 * This type defines the LIN message to exchange data with one or more LIN nodes.
 * The structure members are used according to the called function.
 */
typedef struct
{
    uint8 data[TT_LIN_DATA_LENGTH_MAX]; /**< Read/write data buffer. */
    uint8 id;                           /**< LIN header ID. */
    uint8 dataLen;                      /**< Number of valid bytes in \e data. */
    TtLinChecksumType checksum;         /**< LIN checksum type. */
    uint8 rxLen;                        /**< Expected data length of the valid data in \e data. */
} TtLinMsgType;
#ifdef __cplusplus
}
#endif

#endif /* TT_LIN_H_FILE */
