/**
 * \file TtLinCfg.h
 *
 * \brief ECU specific definitions for LIN.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_LIN_CFG_H_FILE
#define TT_LIN_CFG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtSci.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{11115975, Specification}
 * \brief LIN module clock configuration in MHz.
 */
#define TT_LIN_CLOCK 20U

/**
 * \tracehead{11115977, Specification}
 * \section tt_lin_interfaces LIN interfaces.
 * \name
 * \{ */
#define TT_LIN_IFC_0   0U
#define TT_LIN_IFC_MAX 1U
/** \} */

/**
 * \tracehead{11115979, Specification}
 * \brief Maximum speed in bit/s supported by the LIN transceiver.
 */
#define TT_LIN_TRCV_MAX_SPEED 20000UL

/**
 * \tracehead{11115981, Specification}
 * \section tt_lin_baudrates LIN baud rates.
 * \name
 *
 * \note The listed definitions specify the timings for standard baud rates, the number in the name of the definition
 *       is the speed in bit/s, e.g., #TT_LIN_BAUDRATE_1200 specifies the bit timings for a baud rate of 1200 bit/s.
 *       Custom baud rates can be calculated according to the formula in #TtSciBaudrateType, with #TT_LIN_CLOCK for
 *       the parameter \e f_asclin.
 * \{ */
// clang-format off
#define TT_LIN_BAUDRATE_1200  {.numerator =  24U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_LIN_BAUDRATE_2400  {.numerator =  48U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_LIN_BAUDRATE_4800  {.numerator =  96U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_LIN_BAUDRATE_9600  {.numerator = 192U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_LIN_BAUDRATE_19200 {.numerator = 384U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_LIN_BAUDRATE_20000 {.numerator = 400U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
// clang-format on
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_LIN_CFG_H_FILE */
