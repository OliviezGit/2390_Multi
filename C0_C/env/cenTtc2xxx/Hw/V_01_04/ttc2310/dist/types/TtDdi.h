/**
 * \file TtDdi.h
 *
 * \brief Common definitions for the Device Data Interface (DDI).
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_DDI_H_FILE
#define TT_DDI_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "TtCan.h"

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \section tt_ddi_limits Maximum size for device data elements.
 * \name
 *
 * \note All string definitions specify the maximum length of the null-terminated string, i.e., the length of the data
 *       including the null character.
 * \{ */
#define TT_DDI_PRODUCTION_CODE_MAX 170U /**< Maximum length for the production code (string). */
#define TT_DDI_DEVICE_SERIAL_MAX   65U  /**< Maximum length for the device serial number (string). */
#define TT_DDI_MAC_ADDRESS_MAX     33U  /**< Maximum length for the MAC address (string). */
#define TT_DDI_CUST_STR_SIZE_MAX   129U /**< Maximum length for the custom string in the APDB. */
/** \} */

/**
 * \brief Maximum size of the DID data array in the #TtDdiUdsDidType.
 */
#define TT_DDI_UDS_DID_SIZE_MAX 16UL

/**
 * \brief Custom secret key type.
 *
 * Secret keys are stored encrypted in the secret key table inside the branding block. A secret key can store 16 bytes,
 * it is stored as four times four bytes for internal reasons.
 */
typedef struct
{
    uint32 secKey[4]; /**< Encrypted 128-bit key. */
} TtDdiSecKeyType;

/**
 * \brief Definition of a custom Data Identifier (DID) entry.
 *
 * A UDS DID is used to retrieve data from the ECU. This information is application specific and can therefore have
 * any type and different lengths. Custom DIDs are stored in the custom DID table inside the branding block and are
 * limited to at most #TT_DDI_UDS_DID_SIZE_MAX bytes of data. All DIDs are identified by a 16 bit number.
 */
typedef struct
{
    uint8 data[TT_DDI_UDS_DID_SIZE_MAX]; /**< DID data. */
    uint16 did;                          /**< Unique 16-bit data identifier. */
} TtDdiUdsDidType;

/**
 * \brief CAN configuration.
 *
 * \note The contents of the fields \e baudrate and \e baudrateFd must only be used if the corresponding \e hasX field
 *       indicates that the data exists. E.g., it is possible to only provide the ABRD (auto baud rate detection)
 *       parameters in the BRBL without specifying a baud rate.
 *
 * \note If field \e abrdTimeout holds a value other than 0 automatic baud rate detection is enabled. When automatic
 *       baud rate detection is enabled, the bootloader tries to detect the used baud rate on the CAN bus connected to
 *       interface \e ifc after reset. Hence, the ECU's worst case start-up time increases by the given listening
 *       window timeout \e abrdTimeout. The detected baud rate cannot be read by the application. If not required
 *       anymore, automatic baud rate detection must explicitly be disabled, i.e., automatic baud rate detection is
 *       \b not disabled by the bootloader after successfully detecting the CAN baud rate.
 */
typedef struct
{
    TtCanBaudrateType baudrate;   /**< Baud rate for classic CAN and the CAN FD arbitration phase. */
    TtCanBaudrateType baudrateFd; /**< Baud rate for the CAN FD data phase. */
    uint16 ifc;                   /**< The interface used for CAN communication. */
    uint16 abrdTimeout;           /**< Listening window timeout in ms. Any value other than 0 enables ABRD. */
    boolean hasBaudrate;          /**< The field \e baudrate contains valid data. */
    boolean hasBaudrateFd;        /**< The field \e baudrateFd contains valid data. */
} TtDdiCanCfgType;

/**
 * \brief CAN identifiers used for UDS communication.
 *
 * \note The contents of each field must only be used if the corresponding \e hasX field indicates that the data exists.
 *       E.g., \e hasRxId indicates that \e rxId has valid data.
 *
 * \attention At least one of the fields must contain a valid value, i.e., setting \e hasX to #TT_FALSE for all entries
 *            is not allowed.
 */
typedef struct
{
    TtCanIdType rxId;     /**< CAN identifier used for download direction (diagnostic tester -> target). */
    TtCanIdType txId;     /**< CAN identifier used for upload direction (target -> diagnostic tester). */
    TtCanIdType funcRxId; /**< Functional CAN identifier used for download direction (diagnostic tester -> target). */

    boolean hasRxId;     /**< The field \e rxId contains valid data. */
    boolean hasTxId;     /**< The field \e txId contains valid data. */
    boolean hasFuncRxId; /**< The field \e funcRxId contains valid data. */
} TtDdiUdsOnCanIdsType;

#ifdef __cplusplus
}
#endif

#endif /* TT_DDI_H_FILE */