/**
 * \file TtCan.h
 *
 * \brief Common definitions for CAN.
 *
 * \section tt_can_fd_hints Recommendations for CAN FD
 *
 * The following is a selection of the recommendations from the *CAN Newsletter 01/2018*, published by the CAN in
 * Automation (CiA).
 *
 * ## Use the same baud rate prescaler (BRP) for the arbitration and data phase. ##
 *
 * Having the same BRP leads to identical time quanta \e Tq values in both phases. This prevents transforming existing
 * quantization errors into phase errors during the bit rate switching inside the CAN FD data frame.
 *
 * ## Choose the lowest possible baud rate prescaler (BRP) value. ##
 *
 * Lowering the value for the BRP leads to shorter \e Tq, which has several advantages:
 * - The size of the synchronization segment is shorter, which reduces the quantization error.
 * - The receiving node can synchronize more accurately to the transmitting node, which increases robustness.
 * - The resolution for the bit time increases: Having a higher resolution allows an accurate setting for the sampling
 *   point (see also the next hint for the sampling point configuration)
 *
 * ## Configure all CAN FD nodes to use the same sampling point for the arbitration and data phases. ##
 *
 * For a single CAN FD node, the sampling point of the arbitration and data phases can be configured to
 * different values without any impact on robustness. For different CAN FD nodes, however, having different sampling
 * points reduces robustness:
 *
 * - This leads to different lengths of the bit rate switch bits and CRC delimiter bits in the nodes
 * - A phase error is introduced by the bit rate switching.
 *
 * ## Choose the largest possible Synchronization Jump Width (SJW). ##
 *
 * A large SJW value for the arbitration phase allows the CAN node to resynchronize quickly to the transmitting node.
 * A large SJW value for the data phase maximizes the CAN clock tolerance. Notice that the SJW is limited by the size
 * of the second phase segment \e Phase_Seg2 and thus the configuration value for \e tseg2 in #TtCanBaudrateType.
 *
 * ## Pick your sample point. ##
 *
 * If the sampling point in the arbitration phase is at the very far end of the bit time, the maximum possible network
 * length can be achieved. Sampling earlier reduces the achievable network length but increases robustness. The
 * sampling point setting is application specific and depends on the protocol and system, e.g., automotive applications
 * may choose a sampling point lower than _80_ % to increase robustness, whereas the default sampling point for CANopen
 * applications is at _87.5_ %.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_CAN_H_FILE
#define TT_CAN_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtCanCfg.h"
#include "TtPtypes.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * CAN interface definitions
 **********************************************************************************************************************/

/**
 * \brief CAN interface type.
 *
 * The allowed values are listed in section \ref tt_can_interfaces
 */
typedef uint8 TtCanIfcType;

/**
 * \brief CAN baud rate type.
 *
 * This data structure contains the bit timing parameters that determine the used CAN baud rate.
 *
 * The nominal bit time is calculated according to the following formula:
 *
 * _Nominal_CAN_Bit_Time [Tq] = 1 + Prop_Seg + Phase_Seg1 + Phase_Seg2_
 *
 * Note that the CAN standard uses a fixed \e Sync_Seg of _1_ time quanta (Tq). The other segments are encompassed by
 * the fields of this data structure as follows:
 * - \e tseg1 = _Prop_Seg + Phase_Seg1_
 * - \e tseg2 = _Phase_Seg2_
 *
 * \note The sum of _tseg1 + tseg2_ must be in the range [3, 48] Tq. Thus, the application may use a total of [4, 49] Tq
 * to configure the bit timing.
 *
 * \note The synchronization jump width \e sjw must be smaller than or equal to \e tseg2.
 *
 * The resulting baud rate can be calculated as follows:
 *
 * _Baud_Rate [Bit/s] = CAN_Clock / Nominal_CAN_Bit_Time_
 *
 * Taking into account the fields of this data structure, the formula can be transformed as follows:
 *
 * _Baud_Rate [Bit/s] = (#TT_CAN_CLOCK / brp) / (1 + tseg1 + tseg2) = #TT_CAN_CLOCK / (brp * (1 + tseg1 + tseg2))_
 *
 * Baud rates for classical CAN and the CAN FD arbitration phase
 * =============================================================
 *
 * Both, classical CAN and CAN FD support a maximum baud rate of _1000_ kBit/s for bus arbitration. The following ranges
 * are allowed for the bit timing parameters:
 * - \e brp ... [1, 512]
 * - \e sjw ... [1, 128] Tq
 * - \e tseg1 ... [2, 255] Tq
 * - \e tseg2 ... [2, 128] Tq
 *
 * For predefined bit timings with the default sampling point for CANopen applications, refer to
 * \ref tt_can_baudrates_classic
 *
 * Baud rates for the CAN FD data phase
 * ====================================
 *
 * CAN FD supports a maximum baud rate of _2000_ kBit/s for the data phase. The following ranges are allowed for the
 * bit timing parameters:
 * - \e brp ... [1, 32]
 * - \e sjw ... [1, 16] Tq
 * - \e tseg1 ... [2, 32] Tq
 * - \e tseg2 ... [1, 16] Tq
 *
 * For predefined bit timings with the default sampling point for CANopen applications, refer to
 * \ref tt_can_baudrates_fd_data
 *
 * \note The baud rate for the CAN FD data phase must be higher than or equal to the baud rate used for the arbitration
 *       phase.
 */
typedef struct
{
    uint16 brp;  /**< Clock prescaler applied to #TT_CAN_CLOCK. */
    uint8 sjw;   /**< Synchronization jump width [Tq]. */
    uint8 tseg1; /**< Number of Tq to use for _Prop_Seg + Phase_Seg1_. */
    uint8 tseg2; /**< Number of Tq to use for _Phase_Seg2_. */
} TtCanBaudrateType;

/**
 * \brief CAN operation mode type.
 *
 * After the initialization of a CAN interface, the CAN interface is set into normal operation mode. In normal operation
 * mode, valid CAN frames are received and acknowledged, and the transmission CAN frames is possible.
 *
 * The restricted operation mode restricts the normal operation mode such that the transmission of CAN frames is not
 * possible anymore. The receive behavior in restricted operation mode is the same as in the normal operation mode.
 *
 * In listen only mode, the transmission of dominant bits is not possible. Hence, valid CAN frames are \b not
 * acknowledged by the CAN interface and the transmission of CAN frames is not possible. However, it is still possible
 * to receive CAN frames. The listen only mode can thus be used to analyze the traffic on a CAN bus without affecting
 * it.
 */
typedef enum
{
    E_TT_CAN_OP_MODE_NORMAL,      /**< Normal operation mode. */
    E_TT_CAN_OP_MODE_LISTEN_ONLY, /**< Listen only operation mode. */
    E_TT_CAN_OP_MODE_RESTRICTED   /**< Restricted operation mode. */
} TtCanOpModeType;

/***********************************************************************************************************************
 * CAN message definitions
 **********************************************************************************************************************/

/**
 * \brief CAN ID format type.
 *
 * This subtype is used in #TtCanMsgType. The allowed values are listed in section \ref tt_can_id_formats
 */
typedef uint8 TtCanIdFormatType;

/**
 * \section tt_can_id_formats CAN ID formats.
 * \name
 *
 * These are the value definitions for #TtCanIdFormatType.
 * \{ */
#define TT_CAN_FORMAT_STD        (0x00U)                          /**< Classical CAN standard format. */
#define TT_CAN_FORMAT_EXT        (0x01U)                          /**< Classical CAN extended format. */
#define TT_CAN_FORMAT_FD_STD     (0x02U | (TT_CAN_FORMAT_STD))    /**< CAN FD standard format. */
#define TT_CAN_FORMAT_FD_EXT     (0x02U | (TT_CAN_FORMAT_EXT))    /**< CAN FD extended format. */
#define TT_CAN_FORMAT_FD_BRS_STD (0x04U | (TT_CAN_FORMAT_FD_STD)) /**< CAN FD std. format with bit rate switching. */
#define TT_CAN_FORMAT_FD_BRS_EXT (0x04U | (TT_CAN_FORMAT_FD_EXT)) /**< CAN FD ext. format with bit rate switching. */
/** \} */

/**
 * \brief CAN ID type.
 *
 * \note This type is currently only used for information stored in the branding block (see #TtDdiUdsOnCanIdsType).
 */
typedef struct
{
    uint32 id;                /**< CAN ID, see \ref tt_can_id_limits */
    TtCanIdFormatType format; /**< CAN ID format, one of \ref tt_can_id_formats */
} TtCanIdType;

/**
 * \section tt_can_id_limits Limits for CAN IDs.
 * \name
 *
 * These limits apply to the \e id field of both #TtCanIdType and #TtCanMsgType.
 * \{ */
#define TT_CAN_STD_ID_MAX 0x7FFU      /**< Maximum ID allowed for \e standard CAN IDs. */
#define TT_CAN_EXT_ID_MAX 0x1FFFFFFFU /**< Maximum ID allowed for \e extended CAN IDs. */
/** \} */

/**
 * \brief CAN Data Length Code (DLC) type.
 *
 * This subtype is used in #TtCanMsgType. The allowed values are listed in section \ref tt_can_dlcs
 */
typedef uint8 TtCanDlcType;

/**
 * \section tt_can_dlcs CAN DLCs.
 * \name
 *
 * These are the value definitions for #TtCanDlcType.
 * \{ */
#define TT_CAN_DLC_0  0U  /**< 0 data bytes. */
#define TT_CAN_DLC_1  1U  /**< 1 data bytes. */
#define TT_CAN_DLC_2  2U  /**< 2 data bytes. */
#define TT_CAN_DLC_3  3U  /**< 3 data bytes. */
#define TT_CAN_DLC_4  4U  /**< 4 data bytes. */
#define TT_CAN_DLC_5  5U  /**< 5 data bytes. */
#define TT_CAN_DLC_6  6U  /**< 6 data bytes. */
#define TT_CAN_DLC_7  7U  /**< 7 data bytes. */
#define TT_CAN_DLC_8  8U  /**< 8 data bytes. */
#define TT_CAN_DLC_12 9U  /**< 12 data bytes, note that value is 9 but represents 12 bytes. */
#define TT_CAN_DLC_16 10U /**< 16 data bytes, note that value is 10 but represents 16 bytes. */
#define TT_CAN_DLC_20 11U /**< 20 data bytes, note that value is 11 but represents 20 bytes. */
#define TT_CAN_DLC_24 12U /**< 24 data bytes, note that value is 12 but represents 24 bytes. */
#define TT_CAN_DLC_32 13U /**< 32 data bytes, note that value is 13 but represents 32 bytes. */
#define TT_CAN_DLC_48 14U /**< 48 data bytes, note that value is 14 but represents 48 bytes. */
#define TT_CAN_DLC_64 15U /**< 64 data bytes, note that value is 15 but represents 64 bytes. */
/** \} */

/**
 * \brief CAN message base type.
 *
 * This type is used for passing messages with varying data length to the CAN API functions.
 *
 * \note The layout of this type matches the structure of a CAN message in the memory of the MCU. This allows efficient
 *       transfers of the data from the reserved memory area of the MCU to the user application.
 *
 * ## ID
 *
 * The field \e id contains the CAN ID of the message. The \ref tt_can_id_limits "maximum CAN ID" depends on the CAN
 * message's format defined by the \e format field.
 *
 * ## Format
 *
 * The field \e format determines the CAN message's \ref tt_can_id_formats "frame format".
 *
 * \note The frame format must match the CAN interface's configured frame mode (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * ## Data length
 *
 * The field \e dlc holds the \ref tt_can_dlcs "data length code" of the CAN message and thus determines the CAN
 * message's payload length, i.e., the number of data bytes that are stored in the field \e d. Depending on the CAN
 * message's format, the maximum allowed data length varies:
 * - For classical CAN messages, up to _8_ data bytes may be stored.
 * - For CAN FD messages, up to _64_ data bytes may be stored.
 *
 * \attention This type **must not be used to allocate memory** for actual message buffers or FIFOs. The explicit
 *            message types _TtCanMsg[size]Type_ must be used.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[];                /**< Variable sized array element. */
} TtCanMsgType;

/**
 * \brief CAN message type for messages with up to \b 8 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _8_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[8];               /**< Data. */
} TtCanMsg8Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg8Type) - sizeof(TtCanMsgType) == 8UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 12 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _12_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_12.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[12];              /**< Data. */
} TtCanMsg12Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg12Type) - sizeof(TtCanMsgType) == 12UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 16 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _16_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_16.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[16];              /**< Data. */
} TtCanMsg16Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg16Type) - sizeof(TtCanMsgType) == 16UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 20 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _20_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_20.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[20];              /**< Data. */
} TtCanMsg20Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg20Type) - sizeof(TtCanMsgType) == 20UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 24 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _24_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_24.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[24];              /**< Data. */
} TtCanMsg24Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg24Type) - sizeof(TtCanMsgType) == 24UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 32 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _32_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_32.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[32];              /**< Data. */
} TtCanMsg32Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg32Type) - sizeof(TtCanMsgType) == 32UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 48 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _48_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_48.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[48];              /**< Data. */
} TtCanMsg48Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg48Type) - sizeof(TtCanMsgType) == 48UL, "Invalid configuration for TtCanMsgType");

/**
 * \brief CAN message type for messages with up to \b 64 bytes of payload.
 *
 * This type can be used to allocate memory for CAN message(s) with up to _64_ bytes of payload.
 *
 * Data objects of this type may be passed to the API functions of the \e Can subsystem wherever an argument of type
 * #TtCanMsgType is expected.
 *
 * \note This type can only be used for CAN interfaces that have been configured for CAN FD (see #TtCanNodeCfgType and
 *       #TtCanFrameModeType).
 *
 * \attention This type can only be used if the #TtCanDataFieldSizeType of the CAN node has been configured for at
 *            least #E_TT_CAN_DATA_FIELD_SIZE_64.
 */
typedef struct
{
    uint32 id;                /**< CAN ID. */
    TtCanIdFormatType format; /**< CAN frame format. */
    TtCanDlcType dlc;         /**< Number of valid data bytes in \e d. */
    uint16 ts;                /**< Timestamp for received CAN messages. Not supported (TTC2000-495). */
    uint8 d[64];              /**< Data. */
} TtCanMsg64Type;

TT_STATIC_ASSERT(sizeof(TtCanMsg64Type) - sizeof(TtCanMsgType) == 64UL, "Invalid configuration for TtCanMsgType");

/***********************************************************************************************************************
 * CAN FIFO definitions
 **********************************************************************************************************************/

/**
 * \section tt_can_rx_fifo_ids CAN RX FIFO IDs.
 * \name
 * \{ */
#define TT_CAN_RX_FIFO_ID_0   0U /**< RX FIFO 0. */
#define TT_CAN_RX_FIFO_ID_1   1U /**< RX FIFO 1. */
#define TT_CAN_RX_FIFO_ID_MAX 2U
/** \} */

/**
 * \brief CAN RX FIFO mode type.
 *
 * The RX FIFO mode determines the RX FIFO's behavior while the FIFO is full, i.e., no more free element is available to
 * store a newly received CAN message.
 */
typedef enum
{
    E_TT_CAN_RX_FIFO_MODE_BLOCKING,  /**< The new message gets dropped and the RX FIFO remains unchanged. */
    E_TT_CAN_RX_FIFO_MODE_OVERWRITE, /**< To store the new message, the oldest message in the RX FIFO gets dropped. */
} TtCanRxFifoModeType;

/**
 * \brief CAN TX FIFO mode type.
 *
 * The TX FIFO mode determines the TX FIFO's behavior while the FIFO is not empty, i.e., at least one CAN message is
 * waiting for its transmission.
 */
typedef enum
{
    E_TT_CAN_TX_FIFO_MODE_FIFO,  /**< Send the message that has least recently been added to the TX FIFO. */
    E_TT_CAN_TX_FIFO_MODE_QUEUE, /**< Send the message with the lowest CAN ID. */
} TtCanTxFifoModeType;

/***********************************************************************************************************************
 * CAN filter definitions
 **********************************************************************************************************************/

/**
 * \brief CAN filter type.
 *
 * This subtype is used in #TtCanFifoFilterCfgType.
 */
typedef enum
{
    E_TT_CAN_FILTER_TYPE_RANGE,   /**< The filter accepts a range of CAN IDs. */
    E_TT_CAN_FILTER_TYPE_DUALID,  /**< The filter accepts exactly two CAN IDs. */
    E_TT_CAN_FILTER_TYPE_CLASSIC, /**< The filter accepts masked CAN IDs. */
    E_TT_CAN_FILTER_TYPE_NONE     /**< Invalid. */
} TtCanFilterType;

/**
 * \brief CAN buffer filter configuration type.
 *
 * \note CAN RX buffers only support filtering for exact IDs. Only if the CAN ID of a received message matches \e canId,
 *       the message is written to the RX buffer identified by \e bufferId.
 */
typedef struct
{
    uint32 canId;   /**< CAN ID used for filter. */
    uint8 filterId; /**< Filter ID [0, MAX - 1], where MAX depends on _filt.{std|ext}.len_ in #TtCanNodeCfgType. */
    uint8 bufferId; /**< Buffer ID [0, MAX - 1], where MAX depends on _rx.buffer.len_ in #TtCanNodeCfgType. */
} TtCanBufferFilterCfgType;

/**
 * \brief CAN FIFO filter configuration type.
 *
 * This type is used for the activation of RX FIFO filters for CAN interfaces. Whenever a new message is received, the
 * active filters are applied one by one in increasing order until a filter accepts the message or all active filters
 * have been applied. If the received message is accepted by a filter, the message is written to the RX FIFO identified
 * by the field \e fifoId of the accepting filter. However, if no filter accepts the received message, the message gets
 * dropped.
 *
 * ## Filter type
 *
 * The field \e filterType determines the interpretation of the fields \e canId1 and \e canId2:
 * - #E_TT_CAN_FILTER_TYPE_RANGE:
 *       The fields \e canId1 and \e canId2 are interpreted as lower and upper limit of a range. A received message is
 *       accepted if the message's CAN ID lies in the range [_canId1_, _canId2_].
 * - #E_TT_CAN_FILTER_TYPE_DUALID:
 *       The fields \e canId1 and \e canId2 are interpreted as single CAN IDs. A received message is accepted if the
 *       message's CAN ID either matches \e canId1 or \e canId2.
 * - #E_TT_CAN_FILTER_TYPE_CLASSIC:
 *       The field \e canId1 is interpreted as a masked CAN ID whereas the field \e canId2 is interpreted as a bit mask.
 *       A received message is accepted if the message's CAN ID masked by \e canId2 matches \e canId1.
 */
typedef struct
{
    uint32 canId1;  /**< CAN ID 1. */
    uint32 canId2;  /**< CAN ID 2. */
    uint8 filterId; /**< Filter ID [0, MAX - 1], where MAX depends on _filt.{std|ext}.len_ in #TtCanNodeCfgType. */
    TtCanFilterType filterType; /**< Filter type to be applied. */
    uint8 fifoId;               /**< RX FIFO ID, one of \ref tt_can_rx_fifo_ids */
} TtCanFifoFilterCfgType;

/***********************************************************************************************************************
 * CAN node configuration definitions
 **********************************************************************************************************************/

/**
 * \section tt_can_fifo_limits Limits for CAN FIFO and buffer elements.
 * \name
 *
 * These definitions specify the limits for the length configuration of FIFO and buffer elements in #TtCanNodeCfgType.
 * \{ */
#define TT_CAN_RX_FIFO_LEN_MAX 64U /**< Maximum number of elements in an RX FIFO. */
#define TT_CAN_RX_BUFFER_MAX   64U /**< Maximum number of elements configurable as RX buffers. */
#define TT_CAN_TX_ELEM_MAX     32U /**< Combined maximum number of elements for TX buffers and the TX FIFO. */
/** \} */

/**
 * \section tt_can_filter_limits Limits for CAN filter elements.
 * \name
 *
 * These definitions specify the limits for the length configuration of filter elements in #TtCanNodeCfgType.
 * \{ */
#define TT_CAN_FILTER_STD_MAX 128U /**< Maximum number of \e standard filter elements. */
#define TT_CAN_FILTER_EXT_MAX 64U  /**< Maximum number of \e extended filter elements. */
/** \} */

/**
 * \brief CAN frame mode type.
 *
 * This subtype is used to determine which types of CAN frames may be sent and received via a CAN interface. It is used
 * in #TtCanNodeCfgType.
 *
 * \note The CAN baud rate configuration must match the frame mode type, i.e., if CAN FD frames shall be sent/received
 *       via a CAN interface, then the baud rate for the CAN FD data phase must be set.
 *
 * \note For both, #E_TT_CAN_FRAME_MODE_FD_LONG and #E_TT_CAN_FRAME_MODE_FD_LONG_FAST, the CAN FD bit rate switching is
 *       enabled in RX direction.
 */
typedef enum
{
    E_TT_CAN_FRAME_MODE_STD,         /**< Classical CAN only. */
    E_TT_CAN_FRAME_MODE_FD_LONG,     /**< Classical CAN and CAN FD without bit rate switching in TX direction. */
    E_TT_CAN_FRAME_MODE_FD_LONG_FAST /**< Classical CAN and CAN FD with bit rate switching in TX direction. */
} TtCanFrameModeType;

/**
 * \brief CAN data field size type.
 *
 * This subtype is used to specify the maximum size of the data field of CAN messages for a CAN interface, i.e., the
 * maximum payload length a CAN interface is able to receive and transmit. It is used in #TtCanNodeCfgType.
 *
 * \note This configuration must match the maximum #TtCanMsgType used by the application and therefore also limits
 *       the maximum \ref tt_can_dlcs "DLC value" supported for incoming and outgoing CAN messages.
 */
typedef enum
{
    E_TT_CAN_DATA_FIELD_SIZE_8,  /**<  8 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_12, /**< 12 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_16, /**< 16 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_20, /**< 20 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_24, /**< 24 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_32, /**< 32 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_48, /**< 48 byte data field. */
    E_TT_CAN_DATA_FIELD_SIZE_64  /**< 64 byte data field. */
} TtCanDataFieldSizeType;

/**
 * \brief CAN node configuration type.
 *
 * Please use the provided spreadsheet \ref doc_ref "[FAM-CAN-CFG]" to verify the correct configuration of all CAN
 * interfaces. The CAN configuration functions return #TT_E_INVALID_PARAMETER for any invalid range or if the
 * configuration exceeds the available memory.
 */
typedef struct
{
    /** FIFO/buffer filter configuration. */
    struct
    {
        /** Standard CAN ID filter configuration. */
        struct
        {
            uint8 len; /**< Number of allocated standard CAN ID filter elements [0, #TT_CAN_FILTER_STD_MAX]. */
        } std;

        /** Extended CAN ID filter configuration. */
        struct
        {
            uint8 len; /**< Number of allocated extended CAN ID filter elements [0, #TT_CAN_FILTER_EXT_MAX]. */
        } ext;
    } filt;

    /** RX FIFO configuration. */
    struct
    {
        /** Configuration for RX FIFO 0. */
        struct
        {
            uint8 len; /**< Number of allocated messages in RX FIFO 0 in the range [0, #TT_CAN_RX_FIFO_LEN_MAX]. */
            TtCanDataFieldSizeType size; /**< Payload size of allocated messages. See #TtCanDataFieldSizeType. */
        } fifo0;

        /** Configuration for RX FIFO 1. */
        struct
        {
            uint8 len; /**< Number of allocated messages in RX FIFO 1 in the range [0, #TT_CAN_RX_FIFO_LEN_MAX]. */
            TtCanDataFieldSizeType size; /**< Payload size of allocated messages. See #TtCanDataFieldSizeType. */
        } fifo1;

        /** RX buffer configuration. */
        struct
        {
            uint8 len;                   /**< Number of allocated RX buffers in the range [0, #TT_CAN_RX_BUFFER_MAX]. */
            TtCanDataFieldSizeType size; /**< Payload size of allocated RX buffers. See #TtCanDataFieldSizeType. */
        } buffer;
    } rx;

    /** TX FIFO configuration. */
    struct
    {
        uint8 len; /**< Number of allocated TX FIFO messages and TX buffers in the range [0, #TT_CAN_TX_ELEM_MAX]. */
        TtCanDataFieldSizeType size; /**< Payload size of allocated messages/TX buffers. See #TtCanDataFieldSizeType. */
    } tx;

    TtCanFrameModeType frameMode; /**< Supported CAN frame format(s). See #TtCanFrameModeType. */
} TtCanNodeCfgType;

/**
 * \brief Default CAN node configuration for classical CAN.
 *
 * This default CAN node configuration may be used for applications based on classical CAN. It uses the overall
 * maximum for the allocated filter elements, FIFO messages and buffers.
 */
#define TT_CAN_NODE_CFG_DEFAULT                                                                 \
    {                                                                                           \
        .filt = {.std = {.len = TT_CAN_FILTER_STD_MAX}, .ext = {.len = TT_CAN_FILTER_EXT_MAX}}, \
        .rx =                                                                                   \
            {                                                                                   \
                .fifo0  = {.len = TT_CAN_RX_FIFO_LEN_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_8},  \
                .fifo1  = {.len = TT_CAN_RX_FIFO_LEN_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_8},  \
                .buffer = {.len = TT_CAN_RX_BUFFER_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_8},    \
            },                                                                                  \
        .tx =                                                                                   \
            {                                                                                   \
                .len  = TT_CAN_TX_ELEM_MAX,                                                     \
                .size = E_TT_CAN_DATA_FIELD_SIZE_8,                                             \
            },                                                                                  \
        .frameMode = E_TT_CAN_FRAME_MODE_STD,                                                   \
    }

/**
 * \brief Default CAN node configuration for CAN FD.
 *
 * This default CAN node configuration may be used for applications based on CAN FD with bit rate switching. It uses
 * the overall maximum for the allocated filter elements, FIFO messages and buffers.
 */
#define TT_CAN_NODE_CFG_DEFAULT_FD                                                              \
    {                                                                                           \
        .filt = {.std = {.len = TT_CAN_FILTER_STD_MAX}, .ext = {.len = TT_CAN_FILTER_EXT_MAX}}, \
        .rx =                                                                                   \
            {                                                                                   \
                .fifo0  = {.len = TT_CAN_RX_FIFO_LEN_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_64}, \
                .fifo1  = {.len = TT_CAN_RX_FIFO_LEN_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_64}, \
                .buffer = {.len = TT_CAN_RX_BUFFER_MAX, .size = E_TT_CAN_DATA_FIELD_SIZE_64},   \
            },                                                                                  \
        .tx =                                                                                   \
            {                                                                                   \
                .len  = TT_CAN_TX_ELEM_MAX,                                                     \
                .size = E_TT_CAN_DATA_FIELD_SIZE_64,                                            \
            },                                                                                  \
        .frameMode = E_TT_CAN_FRAME_MODE_FD_LONG_FAST,                                          \
    }

#ifdef __cplusplus
}
#endif

#endif /* TT_CAN_H_FILE */
