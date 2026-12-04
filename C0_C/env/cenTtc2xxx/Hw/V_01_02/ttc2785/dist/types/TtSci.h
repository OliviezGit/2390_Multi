/**
 * \file TtSci.h
 *
 * \brief Common definitions for Serial Communication Interfaces (SCI), e.g., UART and LIN
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SCI_H_FILE
#define TT_SCI_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Sample mode configuration.
 *
 * Used for configuring the number of samples per bit in the baudrate setting #TtSciBaudrateType.
 */
typedef enum
{
    E_TT_SCI_SM_1_PER_BIT = 0U, /**< One sample per bit. */
    E_TT_SCI_SM_3_PER_BIT,      /**< Three samples per bit. */
    E_TT_SCI_SM_MAX,
} TtSciSmType;

/**
 * \brief Bit timing parameters for SCI baudrate settings.
 *
 * The following ranges are allowed for the timing parameters:
 *
 * - \e numerator:    [1 .. 4095]
 * - \e denominator:  [1 .. 4095]
 * - \e prescaler:    [1 .. 4096]
 * - \e oversampling: [4 .. 16]
 * - \e samplePoint:  [1 .. 15]
 * - \e sampleMode:   #E_TT_SCI_SM_1_PER_BIT or #E_TT_SCI_SM_3_PER_BIT.
 *
 * The resulting baudrate can be calculated as following, where frequency \e f_asclin is available as the definition
 * _TT_[x]_CLOCK_ in the corresponding unit configuration.
 *
 * _baudrate [MHz] = (f_asclin * numerator) / (prescaler * denominator * oversampling)_
 *
 * \note The configuration for the sample point position \e samplePoint must be lower than the oversampling factor
 *       \e oversampling, i.e., _samplePoint < oversampling_.
 */
typedef struct
{
    uint16 numerator;       /**< Baudrate generator nominator. */
    uint16 denominator;     /**< Baudrate generator denominator. */
    uint16 prescaler;       /**< Baudrate prescaler. */
    uint8 oversampling;     /**< Oversampling factor. */
    uint8 samplePoint;      /**< Sample point position. */
    TtSciSmType sampleMode; /**< Sample mode. */
} TtSciBaudrateType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SCI_H_FILE */
