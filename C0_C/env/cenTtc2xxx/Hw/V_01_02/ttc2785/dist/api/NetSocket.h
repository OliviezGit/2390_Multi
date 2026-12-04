/**
 * \file NetSocket.h
 *
 * \brief NetSocket subsystem
 *
 * Implementation of a BSD like socket API for Ethernet communications
 *
 * \e NetSocket is developed as a \b safety-related subsystem.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef NET_SOCKET_H_FILE
#define NET_SOCKET_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TcpIp.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * Error codes
 * \{ */
#define NET_SOCKET_E_OK         0   /**< No error, everything OK           */
#define NET_SOCKET_E_MEM        -1  /**< Out of memory error               */
#define NET_SOCKET_E_BUF        -2  /**< Buffer error                      */
#define NET_SOCKET_E_TIMEOUT    -3  /**< Timeout                           */
#define NET_SOCKET_E_RTE        -4  /**< Routing problem                   */
#define NET_SOCKET_E_INPROGRESS -5  /**< Operation in progress             */
#define NET_SOCKET_E_VAL        -6  /**< Illegal value                     */
#define NET_SOCKET_E_WOULDBLOCK -7  /**< Operation would block             */
#define NET_SOCKET_E_USE        -8  /**< Address in use                    */
#define NET_SOCKET_E_ALREADY    -9  /**< Already connecting                */
#define NET_SOCKET_E_ISCONN     -10 /**< Conn already established          */
#define NET_SOCKET_E_CONN       -11 /**< Not connected                     */
#define NET_SOCKET_E_IF         -12 /**< Low-level network interface error */
#define NET_SOCKET_E_ABRT       -13 /**< Connection aborted                */
#define NET_SOCKET_E_RST        -14 /**< Connection reset                  */
#define NET_SOCKET_E_CLSD       -15 /**< Connection closed                 */
#define NET_SOCKET_E_ARG        -16 /**< Illegal argument                  */
/** \} */

/**
 * Socket protocol types (TCP/UDP/RAW)
 * \{ */
#define NET_SOCKET_STREAM 1 /**< TCP data stream */
#define NET_SOCKET_DGRAM  2 /**< UDP datagram  */
#define NET_SOCKET_RAW    3 /**< Not supported */
/** \} */

/**
 * Specified address families
 * \{ */
#define NET_SOCKET_AF_INET 2 /**< Internet Protocol v4 addresses */
/** \} */

/**
 * Specified protocols
 * \{ */
#define NET_SOCKET_IPPROTO_IP      0   /**< Not supported */
#define NET_SOCKET_IPPROTO_TCP     6   /**< TCP IPv4 addressing */
#define NET_SOCKET_IPPROTO_UDP     17  /**< UDP IPv4 addressing */
#define NET_SOCKET_IPPROTO_UDPLITE 136 /**< Not supported */
/** \} */

/**
 * Receive flags
 * \{ */
#define NET_SOCKET_BLOCK   0 /**< Blocking on receive */
#define NET_SOCKET_NOBLOCK 1 /**< Not blocking on receive */
/** \} */

/**
 * IPv4 adddress
 */
typedef struct
{
    uint32 sAddr; /**< IPv4 address */
} NetSocketInAddrIpv4Type;

/**
 * Address type used for IPv4
 */
typedef struct
{
    uint8 sinLen;                    /**< Length of this structure */
    uint8 sinFamily;                 /**< Family type */
    uint16 sinPort;                  /**< Port */
    NetSocketInAddrIpv4Type sinAddr; /**< IPv4 address */
    sint8 sinZero[8];                /**< Padding for compatibility reasons */
} NetSocketAddrIPv4Type;

/**
 * Generic address type (IPv4, IPv6), only used for casting
 */
typedef struct
{
    uint8 saLen;      /**< Length of this structure */
    uint8 saFamily;   /**< Family type */
    sint8 saData[14]; /**< Data */
} NetSocketAddrType;

/**
 * Typedef regarding socket address length
 */
typedef uint32 NetSocketAddrLenType;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/**
 * \brief Creates/allocates Socket (UDP/TCP)
 *
 * Instantiates socket based on input parameters
 *
 *
 *  \param[in] domain         #NET_SOCKET_AF_INET
 *  \param[in] type           #NET_SOCKET_DGRAM or #NET_SOCKET_STREAM
 *  \param[in] protocol       #NET_SOCKET_IPPROTO_UDP or #NET_SOCKET_IPPROTO_TCP
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_MEM                        Socket could not be created
 * \retval #NET_SOCKET_E_ARG                        Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS                 Operation in progress (TcpIp Task not started)
 * \retval >=0                                      Valid socket number, if no error occurred
 */
sint32 NetSocketCreate(sint32 domain, sint32 type, sint32 protocol);

/**
 * \brief Binds socket to certain IP address and port
 *
 *  \param[in] socket         Socket Id retrieved from function NetSocket
 *  \param[in] name           Defines IP address, port and family
 *  \param[in] namelen        Length of name (not used since IPv6 not supported)
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_MEM            Socket could not be bound
 * \retval #NET_SOCKET_E_ARG            Invalid Argument
 * \retval #NET_SOCKET_E_USE            Address already in use
 * \retval #NET_SOCKET_E_INPROGRESS     Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK             Successful. No error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketBind(sint32 socket, const NetSocketAddrType *name, NetSocketAddrLenType namelen);

/**
 * \brief Sends UDP packet based on input parameter
 *
 * \note UDP can transmit a maximum of 65535 bytes including headers. As headers are added by the stack, number of
 *       data bytes is accordingly lower.
 *
 *  \param[in] socket         Socket used for sending UDP packets
 *  \param[in] dataptr        Data which has to be sent out
 *  \param[in] size           Length of data [1 ... #UDP_BUFLEN_MAX (65400)]
 *  \param[in] to             Address where to send to
 *  \param[in] flags          Not used
 *  \param[in] tolen          Length of \p to
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_MEM        Out of Memory
 * \retval #NET_SOCKET_E_RTE        Could not find route to destination address
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK         Successful. No error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketSendTo(
    sint32 socket,
    const void *dataptr,
    uint16 size,
    sint32 flags,
    const NetSocketAddrType *to,
    NetSocketAddrLenType tolen);

/**
 * \brief Receives UDP packet from socket message box
 *
 * \note If provided dataptr is too small, remaining data in message box will be discared at this point.
 * \note Data pointer \p dataptr has to be aligned to 8 bytes.
 *
 * \note UDP can transmit a maximum of 65535 bytes including headers. As headers are removed by the stack, number of
 *       data bytes is accordingly lower.
 *
 *  \param[in]  socket         Socket used for receiving UDP packets
 *  \param[out] dataptr        Data which has been retrieved
 *  \param[in]  len            Length of provided data pointer \p dataptr [1 ... #UDP_BUFLEN_MAX (65400)]
 *  \param[in]  flags          Flags:
 *                               - #NET_SOCKET_BLOCK   Blocking on receive
 *                               - #NET_SOCKET_NOBLOCK Not blocking on receive
 *  \param[out] from           Address from where data has been received
 *  \param[out] fromlen        Length of \p from (not used, reserved for future use)
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval >=0                      Number of received bytes at layer 2. If retval > \p len, this is an indication
 *                                  that part of the received data was discarded.
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketReceiveFrom(
    sint32 socket,
    void *const dataptr,
    uint32 len,
    sint32 flags,
    NetSocketAddrType *const from,
    NetSocketAddrLenType *const fromlen);

/**
 * \brief Closes socket
 *
 * Releases resources.
 *
 *  \param[in] socket         Socket which should be closed
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG            Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS     Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK             Successful. No error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketClose(sint32 socket);

/**
 * \brief Forces socket to close
 *
 * Closes socket and sends reset. Releases resources.
 *
 *  \param[in] socket         Socket which should be closed
 *
 * \return sint32
 * \retval #NET_SOCKET_E_ARG            Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS     Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK             Successful. No error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketForceClose(sint32 socket);

/**
 * \brief Sets socket into listening state
 *
 * \param[in] socket         Socket which should be in listening state
 * \param[in] backlogs       Not supported
 *
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK         Successful. No error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketListen(sint32 socket, uint32 backlogs);

/**
 * \brief Accepts connection on server socket in listening state
 *
 * Checks if a client has established connection to server socket.
 * The first connection is retrieved socket is created and afterwards reflected in return value.
 *
 *  \param[in]  socket         Listening socket
 *  \param[out] from           Address client's address if connection had been established (optional)
 *  \param[out] fromlen        Length of \p from (not used, reserved for future use)
 *
 * \return sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval >=0                      Valid socket number, if no error occurred
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketAccept(sint32 socket, NetSocketAddrType *const from, NetSocketAddrLenType *const fromlen);

/**
 * \brief Receives TCP data
 *
 * \note Data pointer \p dataptr has to be aligned to 8 bytes
 *
 * Receives TCP data based on input parameter
 *
 *  \param[in]  socket         Socket used for receiving TCP packets
 *  \param[out] dataptr        Data which has been retrieved
 *  \param[in]  len            Length of provided data pointer \p dataptr [1 ... 65535]
 *  \param[in]  flags          Flags:
 *                               - #NET_SOCKET_BLOCK   Blocking on receive
 *                               - #NET_SOCKET_NOBLOCK Not blocking on receive
 *
 * \return sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_CLSD       Socket connection closed
 * \retval #NET_SOCKET_E_ABRT       Socket connection aborted
 * \retval #NET_SOCKET_E_RST        Socket connection reset
 *
 * \retval >=0                      Number of received bytes
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketReceive(sint32 socket, void *dataptr, uint32 len, sint32 flags);

/**
 * \brief Initiates a connection on a socket
 *
 * \note Blocks until server accepts connections, after 4 retries connection is aborted
 *
 *  \param[in] socket         Socket used for receiving TCP/UDP packets
 *  \param[in] to             Address where to connect to
 *  \param[in] tolen          Length of \p to
 *
 * \return sint32
 * \retval #NET_SOCKET_E_OK    Successful. Connection has been established.
 * \retval #NET_SOCKET_E_CLSD  Connection already closed on server/client side
 * \retval #NET_SOCKET_E_ABRT  Socket connection aborted
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketConnect(sint32 socket, const NetSocketAddrType *to, NetSocketAddrLenType tolen);

/**
 * \brief Sends TCP data
 *
 *  \param[in] socket         Socket used for sending TCP packets
 *  \param[in] dataptr        Data which has to be sent out
 *  \param[in] size           Length of data [1 ... 65535]
 *  \param[in] flags          Not used
 *
 * \return sint32
 * \retval #NET_SOCKET_E_ARG        Invalid Argument
 * \retval #NET_SOCKET_E_MEM        Out of Memory
 * \retval #NET_SOCKET_E_INPROGRESS Operation in progress (TcpIp Task not started)
 * \retval >=0                      Number of bytes which have been sent out
 *
 * \remark Re-entrant: [yes]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketSend(sint32 socket, const void *dataptr, uint16 size, sint32 flags);

/**
 * \brief Returns local IPv4 address of TCP/IP stack
 *
 *  \param[out] localAddr            Local IPv4 address
 *
 * \return sint32
 * \retval #NET_SOCKET_E_ARG         Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS  Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK          Successful.
 *
 * \remark Re-entrant: [no]
 * \remark Privilege level: [user-0-mode]
 */
sint32 NetSocketLocalAddrGet(NetSocketInAddrIpv4Type *localAddr);

/**
 * \brief Creates/allocates a network interface.
 *
 * Instantiates network interface based on input parameters.
 * This function is only for creation of virtual network interfaces for VLAN tagging. Therefore value 0 is not allowed
 * as VLAN ID, because this means no VLAN tagging.
 *
 *  \param[in] ipAddr         IP address of network interface
 *  \param[in] netMask        Mask for network interface
 *  \param[in] defGateway     Gateway for network interface
 *  \param[in] vlanId         VLAN ID for tagging frames on this interface [1 ... 4095]
 *  \param[in] vlanDei        Drop Eligible Indicator for tagging frames on this interface [0 ... 1]
 *  \param[in] vlanPrio       VLAN priority for tagging frames on this interface [0 ... 7]
 *
 * \return #sint32
 * \retval #NET_SOCKET_E_MEM            Network interface could not be created
 * \retval #NET_SOCKET_E_ARG            Invalid Argument
 * \retval #NET_SOCKET_E_INPROGRESS     Operation in progress (TcpIp Task not started)
 * \retval #NET_SOCKET_E_OK             Successful.
 */
sint32 NetSocketNetifCreate(
    uint32 ipAddr, uint32 netMask, uint32 defGateway, uint16 vlanId, uint8 vlanDei, uint8 vlanPrio);

#ifdef __cplusplus
}
#endif

#endif /* NET_SOCKET_H_FILE */
