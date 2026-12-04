/**
 * \file TtCanCfg.h
 *
 * \brief ECU specific definitions for CAN.
 *
 * Copyright (c) TTControl. All rights reserved. Confidential and proprietary.
 */

#ifndef TT_CAN_CFG_H_FILE
#define TT_CAN_CFG_H_FILE

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/

/**
 * \tracehead{10958879, Specification}
 * \brief CAN module clock configuration in MHz.
 */
#define TT_CAN_CLOCK 80U

/**
 * \tracehead{10958881, Specification}
 * \section tt_can_interfaces CAN interfaces.
 * \name
 *
 * These are the value definitions for #TtCanIfcType.
 * \{ */
#define TT_CAN_IFC_0   0U
#define TT_CAN_IFC_1   1U
#define TT_CAN_IFC_2   2U
#define TT_CAN_IFC_3   3U
#define TT_CAN_IFC_MAX 4U
/** \} */

// clang-format off
/**
 * \tracehead{10958883, Specification}
 * \section tt_can_baudrates_classic Predefined baud rates for classical CAN and the CAN FD arbitration phase.
 * \name
 * \{ */
#define TT_CAN_BAUDRATE_50   {.brp =  40U, .sjw = 5U, .tseg1 = 34U, .tseg2 = 5U} //!<   50 kBit/s, sampling point 87.5%
#define TT_CAN_BAUDRATE_100  {.brp =  20U, .sjw = 5U, .tseg1 = 34U, .tseg2 = 5U} //!<  100 kBit/s, sampling point 87.5%
#define TT_CAN_BAUDRATE_125  {.brp =  16U, .sjw = 5U, .tseg1 = 34U, .tseg2 = 5U} //!<  125 kBit/s, sampling point 87.5%
#define TT_CAN_BAUDRATE_250  {.brp =   8U, .sjw = 5U, .tseg1 = 34U, .tseg2 = 5U} //!<  250 kBit/s, sampling point 87.5%
#define TT_CAN_BAUDRATE_500  {.brp =   5U, .sjw = 4U, .tseg1 = 27U, .tseg2 = 4U} //!<  500 kBit/s, sampling point 87.5%
#define TT_CAN_BAUDRATE_800  {.brp =   4U, .sjw = 3U, .tseg1 = 21U, .tseg2 = 3U} //!<  800 kBit/s, sampling point 88.0%
#define TT_CAN_BAUDRATE_1000 {.brp =   5U, .sjw = 2U, .tseg1 = 13U, .tseg2 = 2U} //!< 1000 kBit/s, sampling point 87.5%
/** \} */

/**
 * \tracehead{10958885, Specification}
 * \section tt_can_baudrates_fd_data Predefined baud rates for the CAN FD data phase.
 * \name
 * \{ */
#define TT_CAN_FD_BAUDRATE_1000 {.brp = 5U, .sjw = 2U, .tseg1 = 13U, .tseg2 = 2U} //!< 1000 kBit/s, sampling point 87.5%
#define TT_CAN_FD_BAUDRATE_2000 {.brp = 5U, .sjw = 1U, .tseg1 =  6U, .tseg2 = 1U} //!< 2000 kBit/s, sampling point 87.5%
/** \} */
// clang-format on

#ifdef __cplusplus
}
#endif

#endif /* TT_CAN_CFG_H_FILE */
