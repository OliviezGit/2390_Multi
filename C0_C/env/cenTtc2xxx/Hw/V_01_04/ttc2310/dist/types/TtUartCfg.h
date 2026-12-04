/**
 * \file TtUartCfg.h
 *
 * \brief ECU specific definitions for UART.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_UART_CFG_H_FILE
#define TT_UART_CFG_H_FILE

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
 * \tracehead{10958887, Specification}
 * \brief UART module clock in MHz.
 *
 * The module clock is also referred to as \e f_asclin, see also \ref tt_uart_baudrates "UART baud rates".
 */
#define TT_UART_CLOCK 20U

/**
 * \tracehead{10958889, Specification}
 * \brief Maximum number of bytes for UART write calls.
 *
 * This buffer size has been derived from the following assumptions: This UART driver is a debug interface. Assuming
 * a baud rate of 115200 baud (supported by all major computer operating systems) an application software may
 * periodically transmit data, e.g., with a low transmission period of 20 ms. At this baud rate at most 230 characters
 * can be sent per round. To reduce the RAM consumption of this driver, the buffer size has therefore been limited
 * to 256 bytes.
 */
#define TT_UART_TX_BYTES_MAX 256U

/**
 * \tracehead{10958891, Specification}
 * \section tt_uart_baudrates UART baud rates.
 * \name
 *
 * \note The listed definitions specify the timings for standard baud rates, the number in the name of the definition
 *       is the speed in bit/s, e.g., #TT_UART_BAUDRATE_1200 specifies the bit timings for a baud rate of 1200 bit/s.
 *       Custom baud rates can be calculated according to the formula in #TtSciBaudrateType, with #TT_UART_CLOCK for the
 *       parameter \e f_asclin.
 * \{ */
// clang-format off
#define TT_UART_BAUDRATE_1200   { .numerator =   24U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_2400   { .numerator =   48U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_4800   { .numerator =   96U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_9600   { .numerator =  192U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_19200  { .numerator =  384U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_38400  { .numerator =  768U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_57600  { .numerator = 1152U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
#define TT_UART_BAUDRATE_115200 { .numerator = 2304U, .denominator = 2500U, .prescaler = 10U, .oversampling = 16U, .samplePoint = 8U, .sampleMode = E_TT_SCI_SM_1_PER_BIT}
// clang-format on
/** \} */

#ifdef __cplusplus
}
#endif

#endif /* TT_UART_CFG_H_FILE */
