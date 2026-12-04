/**
 * \file TtSent.h
 *
 * \brief Common definitions for Single Edge Nibble Transmission inputs (SENTs).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_SENT_H_FILE
#define TT_SENT_H_FILE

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
 * \name SENT view configuration array length.
 */
#define TT_SENT_VIEW_CFG_LEN 8U

/**
 * \name Minimum and maximum SENT frame length in nibbles.
 * \{ */
#define TT_SENT_FRAME_LEN_MIN 1U
#define TT_SENT_FRAME_LEN_MAX 8U
/** \} */

/**
 * \name Minimum and maximum SENT tick length in 1/10 microseconds.
 * \{ */
#define TT_SENT_TICK_LEN_MIN 30U
#define TT_SENT_TICK_LEN_MAX 900U
/** \} */

/**
 * \brief Maximum SPC pulse length in ticks.
 */
#define TT_SENT_SPC_PULSE_LEN_MAX 63U

/**
 * \brief SENT serial protocol configuration.
 *
 * The serial data of a SENT channel is updated depending on the protocol configuration:
 * - For the short serial protocol, i.e., #E_TT_SENT_SERIAL_MODE_SHORT, the serial data is available every 16 frames.
 * - For the enhanced serial protocol, i.e., #E_TT_SENT_SERIAL_MODE_ENH, the serial data is available every 18 frames.
 */
typedef enum
{
    E_TT_SENT_SERIAL_MODE_DIS = 0U, /**< No serial protocol. */
    E_TT_SENT_SERIAL_MODE_SHORT,    /**< Short serial protocol. */
    E_TT_SENT_SERIAL_MODE_ENH,      /**< Enhanced serial protocol. */
    E_TT_SENT_SERIAL_MODE_MAX       /**< Invalid serial mode configuration. */
} TtSentSerialModeType;

/**
 * \brief SENT configuration parameters.
 *
 * ## Frame length ##
 *
 * The field \e frameLen configures the length of a frame. The length is configured in nibbles and must be in the
 * range [#TT_SENT_FRAME_LEN_MIN, #TT_SENT_FRAME_LEN_MAX].
 *
 * ## Timing ##
 *
 * The field \e tickLen configures the length of a tick in 1/10 us, e.g., a value of 30 for \e tickLen configures
 * a tick length of 3 us. Range: [#TT_SENT_TICK_LEN_MIN, #TT_SENT_TICK_LEN_MAX].
 *
 * ## CRC parameters ##
 *
 * The following fields are used to configure the SENT CRC calculation.
 *
 * - \e stComIncCrc configures whether or not the status and communication nibble is included in the CRC calculation:
 *   In case the value is set to #TT_FALSE, the nibble is not included; for any other value it is.
 * - \e altCrc can be used to enable the alternative CRC mode:
 *      - #TT_FALSE disables the alternative CRC mode; the CRC calculation from \ref doc_ref "[SAE-J2716]" is used.
 *      - Any other value enables the alternative CRC calculation, e.g., as used by the hall sensor TLE4998.
 * - \e augCrc controls the CRC augmentation of the serial and fast data CRC with a zero nibble:
 *      - #TT_FALSE disables the augmentation; no zero nibble is added at the end of CRC calculation.
 *      - Any other value enables augmentation; a zero nibble is added at the end of CRC calculation.
 *
 * \note The CRC augmentation \e augCrc is always enabled for the enhanced serial protocol mode
 *       #E_TT_SENT_SERIAL_MODE_ENH protocol.
 *
 * ## Serial protocol configuration ##
 *
 * The field \e serialMode controls the serial protocol that is used. Accordingly, the \e SentSdGet function can only
 * provide data if the short or enhanced serial protocol is configured for \e serialMode.
 *
 * ## View configuration ##
 *
 * The field \e viewCfg determines the sorting of incoming nibbles. E.g., the value \e viewCfg[0] determines on which
 * position in the fast data the first received nibble is written to in the incoming SENT frame provided by the
 * \e SentFdGet function.
 *
 * ## SPC mode ##
 *
 * In SPC mode, a SENT slave sends out its data on each SPC master pulse. A value of #TT_FALSE for the field
 * \e spcEnable disables the SPC mode; any other value enables SPC mode.
 *
 * ## Pulse pause or SPC end pulse ##
 *
 * The field \e endPulse controls whether or not an end pulse after a frame is ignored: For a value of #TT_FALSE
 * the end pulse is \b not ignored, for any other value the pulse is ignored.
 *
 * \note An end pulse can be generated in SPC mode or as pause pulse. If this option is enabled, the first of two or
 *       more consecutive calibration pulses is ignored during synchronization or re-synchronization of the reception as
 *       it may be a pause pulse with a duration matching the calibration pulse range.
 *
 * ## Status sticky time ##
 *
 * The field \e statusStickyTime configures the time in ms for which a status persists until it is healed again.
 * The value must be within the range [0, #TT_STATUS_STICKY_TIME_MAX]. Please refer to \ref doc_ref "[FAM-SWM]" for
 * more information.
 */
typedef struct
{
    uint16 statusStickyTime;             /**< Time in milliseconds a status persists until it is healed. */
    uint16 tickLen;                      /**< Tick length. */
    uint8 frameLen;                      /**< Frame length. */
    boolean endPulse;                    /**< Ignore pause pulse or SPC end pulse. */
    TtSentSerialModeType serialMode;     /**< Serial protocol. */
    boolean stComIncCrc;                 /**< Flag to include additional nibbles in the CRC calculation. */
    boolean altCrc;                      /**< Enable alternative CRC mode. */
    boolean augCrc;                      /**< Augment CRC calculation with a zero nibble. */
    boolean spcEnable;                   /**< SPC mode. */
    uint8 viewCfg[TT_SENT_VIEW_CFG_LEN]; /**< View configuration. */
} TtSentCfgType;

/**
 * \brief SENT serial data type.
 */
typedef struct
{
    uint16 msgId; /**< Message ID. */
    uint16 data;  /**< Serial Data. */
} TtSentSdType;

#ifdef __cplusplus
}
#endif

#endif /* TT_SENT_H_FILE */
