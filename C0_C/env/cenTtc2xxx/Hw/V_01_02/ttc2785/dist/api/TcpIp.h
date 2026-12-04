/**
 * \file TcpIp.h
 *
 * \brief TCP/IP task API functions and definitions
 *
 * Provides functionality to intialize the ECU's Ethernet hardware and the TCP/IP stack.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TCPIP_H_FILE
#define TCPIP_H_FILE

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
 * Converts a quadruple of bytes to a 32-bits unsigned integer value
 */
#define TCPIP_MAKEUINT32(a, b, c, d) \
    (((uint32) ((a) &0xff) << 24) | ((uint32) ((b) &0xff) << 16) | ((uint32) ((c) &0xff) << 8) | (uint32) ((d) &0xff))

/**
 * Converts an unsigned integer from host byte order to network byte order
 */
#define TCPIP_HTONL(x)                                                              \
    ((((x) & (uint32) 0x000000ffUL) << 24) | (((x) & (uint32) 0x0000ff00UL) << 8) | \
     (((x) & (uint32) 0x00ff0000UL) >> 8) | (((x) & (uint32) 0xff000000UL) >> 24))

/**
 * Swaps byte order of a uint16 value
 */
#define TCPIP_HTONS(x) ((((x) & (uint16) 0x00ffUL) << 8) | (((x) & (uint16) 0xff00UL) >> 8))

/**
 * Converts an IP address from dotted-decimal notation (e.g. 192,168,10,254) to a
 * 32-bits unsigned integer value
 */
#define TCPIP_UINT32_IP4_ADDR(a, b, c, d) TCPIP_HTONL(TCPIP_MAKEUINT32(a, b, c, d))

/**
 * TCP/IP task user configuration
 */
typedef struct
{
    uint32 ipAddr;     /**< IPv4 address */
    uint32 netMask;    /**< Subnet mask */
    uint32 defGateway; /**< Default gateway address */
    uint8 noSockets;   /**< Max. number of sockets */
    uint8 noRcvMsgs;   /**< Max. number of RX messages per socket */
} TcpIpUserCfgType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \brief Initializes the hardware to enable network transmissions
 *
 * This function sets up the the Ethernet switch and does the static
 * configuration.
 *
 * \return #boolean
 * \retval #TT_TRUE  Initialization successful
 * \retval #TT_FALSE Initialization failed
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [supervisor-mode]
 */
boolean TcpIpHwInit(void);

/**
 * \brief Creates task for the TCP/IP stack
 *
 * The task is initialized in the context of PXROS-HR operating system.
 * Task name, memory class, task function, object pool, context, privileges,
 * rights, and the stack are set to defined values.
 * The user is able to set the task priority.
 *
 * \param[in] prio Priority of TCP/IP task [10, 31] with 31 being the lowest priority
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG Invalid argument (e.g. prio out of range)
 * \retval #NET_SOCKET_E_OK  Successful. No error occurred
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
sint32 TcpIpTaskCreate(uint32 prio);

/**
 * \brief Starts the task running the TCP/IP stack
 *
 * Loads the user configuration and starts the stack.
 *
 * \param[in] config  User configuration
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG        Invalid argument (e.g. null pointer)
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TCP/IP task not created)
 * \retval #NET_SOCKET_E_MEM        Out of Memory
 * \retval #NET_SOCKET_E_OK         Successful. No error occurred
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
sint32 TcpIpTaskStart(TcpIpUserCfgType const *const config);

#ifdef __cplusplus
}
#endif

#endif /* TCPIP_H_FILE */
