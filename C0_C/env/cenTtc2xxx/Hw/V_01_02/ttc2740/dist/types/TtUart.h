/**
 * \file TtUart.h
 *
 * \brief Common definitions for Universal Asynchronous Receive Transmit (UART) subsystem.
 *
 *
 * UART configurations
 * -------------------
 * \anchor tt_uart_configuration
 *
 * ## Mandatory configurations
 *
 * The following configuration parameters are internally configured for the UART driver, thus the UART receiver has
 * to use the same configurations:
 * -# 8 data bits
 * -# 1 stop bit
 * -# No parity
 *
 * ## Selectable configurations
 *
 * -# The baudrate can be configured as documented in the UART initialization function.
 *
 * -# The flow control can be set to any of the following configurations:
 *    - Transmitter on/transmitter off (XON/XOFF),
 *    - Request to send/clear to send (RTS/CTS) or
 *    - None.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_UART_H_FILE
#define TT_UART_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtUartCfg.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \brief Bit timing parameters for UART baudrate settings.
 */
typedef TtSciBaudrateType TtUartBaudrateType;

#ifdef __cplusplus
}
#endif

#endif /* TT_UART_H_FILE */
