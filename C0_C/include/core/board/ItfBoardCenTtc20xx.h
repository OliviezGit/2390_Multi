//**************************************************************************************************
/*!
@file       ItfBoardCenTtc20xx.h
@brief      CEN TTC20xx
@date       23.10.2020
@author     HYDAC/NJP
*/
//**************************************************************************************************

#ifndef __ITFBOARDCENTTC20XX__
  #define __ITFBOARDCENTTC20XX__

   #include <autoconfig.h>
   #include <ItfCoreBoardBasic.h>

   #ifdef COMPILER_SWITCH_FAM_TTC20XX


    #define COMPILER_SWITCH_BSP_DIAGSTATE_MACHINE
    #define COMPILER_SWITCH_FLASH_SETTING
    #define COMPILER_SWITCH_WAKE_UP_PIN
    #define COMPILER_SWITCH_WAKE_UP_CAN
    #define COMPILER_SWITCH_FORCE_FEATURE

    #define COMPILER_SWITCH_FORCED_SHUTDOWN

    //#define COMPILER_SWITCH_ETH_HEXFILE_FLASH

    #define COMPILER_SWITCH_INIT_WATCHDOG

    #define COMPILER_SWITCH_DB_LIST_64
    #define COMPILER_SWITCH_BLO_60_SIG_60

    #define COMPILER_SWITCH_LINBUS

#ifdef COMPILER_SWITCH_TAR_HW
    #define COMPILER_SWITCH_SENT
#endif

    #define COMPILER_SWITCH_CANBUS
       #define _CS_CANBUS_2_

    //! Can Bus
    typedef enum
    {
        CAN_BUS0,          //!< CAN Bus 0
        CAN_BUS1,          //!< CAN Bus 1
        CAN_BUS_MAX        //!< CAN Bus Max
    }ECanBus;

    //! CAN bit rate
    typedef enum
    {
        CAN_RATE_50K        = _CAN_RATE_50K,    //!<   50 kBaud
        CAN_RATE_100K       = _CAN_RATE_100K,   //!<  100 kBaud
        CAN_RATE_125K       = _CAN_RATE_125K,   //!<  125 kBaud
        CAN_RATE_250K       = _CAN_RATE_250K,   //!<  250 kBaud
        CAN_RATE_500K       = _CAN_RATE_500K,   //!<  500 kBaud
        CAN_RATE_667K       = _CAN_RATE_667K,   //!<  667 kBaud
        CAN_RATE_800K       = _CAN_RATE_800K,   //!<  800 kBaud
        CAN_RATE_1000K      = _CAN_RATE_1000K   //!< 1000 kBaud
    }EBitRate;


    //! CAN bus hardware buffer
    typedef enum
    {
        CBUS0_HWBUF_RCV0,    //!<  0 - Receive hardware buffer
        CBUS0_HWBUF_RCV1,    //!<  1 - Receive hardware buffer
        CBUS0_HWBUF_SND0,    //!<  2 - Send hardware buffer
        CBUS0_HWBUF_SND1,    //!<  3 - Send hardware buffer
        CBUS0_HWBUF_SND2,    //!<  4 - Send hardware buffer
        CBUS0_HWBUF_SND3,    //!<  5 - Send hardware buffer
        CBUS0_HWBUF_SND4,    //!<  6 - Send hardware buffer

        CBUS1_HWBUF_RCV0,    //!<  7 - Receive hardware buffer
        CBUS1_HWBUF_RCV1,    //!<  8 - Receive hardware buffer
        CBUS1_HWBUF_SND0,    //!<  9 - Send hardware buffer
        CBUS1_HWBUF_SND1,    //!< 10 - Send hardware buffer
        CBUS1_HWBUF_SND2,    //!< 11 - Send hardware buffer
        CBUS1_HWBUF_SND3,    //!< 12 - Send hardware buffer
        CBUS1_HWBUF_SND4,    //!< 13 - Send hardware buffer

        HWBUF_NA = 0xFF      //!<      No hardware buffer
    }ECBusHwBuf;

    enum
    {
        IDX_00,  // Dummy index
        IDX_01,
        IDX_02,
        IDX_03,
        IDX_04,
        IDX_05,
        IDX_06,
        IDX_07,
        IDX_08,
        IDX_09,
        IDX_10,
        IDX_11,
        IDX_12,
        IDX_13,
        IDX_14,
        IDX_15,
        IDX_16,
        IDX_17,
        IDX_18,
        IDX_19,
        IDX_20,
        IDX_21,
        IDX_22,
        IDX_23,
        IDX_24,
        IDX_25,
        IDX_26,
        IDX_27,
        IDX_28,
        IDX_29,
        IDX_30,
        IDX_31,
        IDX_32,
        IDX_MAX
    };



    #define FIRST_OUTPUT_PIN  IDX_17                   //!< First output PIN
    #define FIRST_MULTI_PIN   IDX_17                   //!< First multiple PIN

    typedef enum
    {
        PIN_SYS = IDX_00,   //!< System pin
        // G01 - 5V ADC inputs (4 mode)
        PIN_J4 = IDX_01,   //!< [00]
        PIN_H4 = IDX_02,   //!< [01]
        PIN_E4 = IDX_03,   //!< [02]
        PIN_D4 = IDX_04,   //!< [03]
        PIN_C4 = IDX_05,   //!< [04]
        PIN_B4 = IDX_06,   //!< [05]
        PIN_A3 = IDX_07,   //!< [06]
        PIN_A4 = IDX_08,   //!< [07]
        // 32V ADC inputs ( 2mode )
        PIN_L4 = IDX_09,   //!< [00]
        PIN_F3 = IDX_10,   //!< [01]
        // Timer/SENT inputs
        PIN_E3 = IDX_11,   //!< [04]
        PIN_D3 = IDX_12,   //!< [05]
        PIN_C3 = IDX_13,   //!< [06]
        PIN_B3 = IDX_14,   //!< [07]
        // Timer/CL inputs
        PIN_G4 = IDX_15,   //!< [08]
        PIN_F4 = IDX_16,   //!< [09]
        // PWM HS outputs (4A+CM+FM)
        PIN_K1 = IDX_17,   //!< [00]
        PIN_J1 = IDX_18,   //!< [01]
        PIN_H1 = IDX_19,   //!< [02]
        PIN_G1 = IDX_20,   //!< [03]
        PIN_F1 = IDX_21,   //!< [04]
        PIN_E1 = IDX_22,   //!< [05]
        PIN_D1 = IDX_23,   //!< [06]
        PIN_C1 = IDX_24,   //!< [07]
        // DOP HS outputs (4A+CS/LPO)
        PIN_K2 = IDX_25,   //!< [08]
        PIN_J2 = IDX_26,   //!< [09]
        PIN_H2 = IDX_27,
        PIN_G2 = IDX_28,   //!< [11]
        PIN_F2 = IDX_29,   //!< [00]
        PIN_E2 = IDX_30,   //!< [01]
        // PWM LS outputs(4A+CM+FM)
        PIN_A1 = IDX_31,   //!< [02]
        PIN_B1 = IDX_32,   //!< [03]
        PIN_MAX = IDX_MAX,
        PIN_NA
    }EPin;

    //! Voltage reference types
    enum
    {
        PINRSL_NA,          //!< 0 - Voltage variable: Not available
        PINRSL_5V,          //!< 1 - Voltage variable: 5V Ref
        PINRSL_32V          //!< 2 - Voltage variable: 32V Ref
    };

    //! PIN supply
    enum
    {
        PINSUPPLY_NA,       //!< 0 - No sensor voltage PIN supply
        PINSUPPLY_S0        //!< 1 - Voltage PIN supply sensor '0'
    };


    //! System PINs, internal/sys pin table index
    #define PIN_SYS_K15_IDX        (0)      //!< 0 - K15
    #define PIN_SYS_WAKEUP_IDX     (1)      //!< 1 - Wake-Up
    #define PIN_SYS_SSW_A_IDX      (2)      //!< 2 - Safety Switch A
    #define PIN_SYS_S0_IDX         (3)      //!< 3 - Sensor Supply 0
    #define PIN_SYS_BAT_IDX        (4)      //!< 4 - BAT+ power
    #define PIN_SYS_BAT_CPU_IDX    (5)      //!< 5 - BAT+ CPU
    #define PIN_SYS_TEMP_IDX       (6)      //!< 6 - Temperature

    //! System PINs, external, e.g. with PtcMst
    #define PIN_SYS_K15        (IDX_MAX+PIN_SYS_K15_IDX)        //!< 33 - K15
    #define PIN_SYS_WAKEUP     (IDX_MAX+PIN_SYS_WAKEUP_IDX)     //!< 34 - Wake-Up
    #define PIN_SYS_SSW_A      (IDX_MAX+PIN_SYS_SSW_A_IDX)      //!< 35 - Safety Switch A
    #define PIN_SYS_S0         (IDX_MAX+PIN_SYS_S0_IDX)         //!< 36 - Sensor Supply 0
    #define PIN_SYS_BAT        (IDX_MAX+PIN_SYS_BAT_IDX)        //!< 37 - BAT+ power
    #define PIN_SYS_BAT_CPU    (IDX_MAX+PIN_SYS_BAT_CPU_IDX)    //!< 38 - BAT+ CPU
    #define PIN_SYS_TEMP       (IDX_MAX+PIN_SYS_TEMP_IDX)       //!< 39 - Temperature


    #define PIN_SYS_START      PIN_SYS_K15      //!< System pins start
    #define PIN_SYS_END        PIN_SYS_TEMP     //!< System pins end

    #define SYSPIN_MAX         7                //!< System PIN

    #define PIN_OVER_ALL       (IDX_MAX + SYSPIN_MAX)   //!< All PINs

    //! PIN general configuration types from PDT
    typedef enum
    {
        PINTYP_NA        =  _PINTYP_NA,         //!< Type: [-]     Not available
        PINTYP_DIN       =  _PINTYP_DIN,        //!< Type: [0/1]   Digital input
        PINTYP_VIN       =  _PINTYP_VIN,        //!< Type: [mV]    Voltage input
        PINTYP_RES       =  _PINTYP_RES,        //!< Type: [Ohm]   Resistive configuration
        PINTYP_CIN       =  _PINTYP_CIN,        //!< Type: [µA]    Current input
        PINTYP_CNT       =  _PINTYP_CNT,        //!< Type: [cnt]   Counter input
        PINTYP_CPX       =  _PINTYP_CPX,        //!< Type: [STU]   Complex input
        PINTYP_INC       =  _PINTYP_INC,        //!< Type: [cnt]   Incremental input with 2 pins
        PINTYP_DOU       =  _PINTYP_DOU,        //!< Type: [0/1]   Digital high-side output
        PINTYP_DOU_LS    =  _PINTYP_DOU_LS,     //!< Type: [0/1]   Digital low-side output - not supported
        PINTYP_PWM       =  _PINTYP_PWM,        //!< Type: [duty]  PWM high-side output
        PINTYP_PWM_LS    =  _PINTYP_PWM_LS,     //!< Type: [duty]  PWM low-side output
        PINTYP_LED       =  _PINTYP_LED,        //!< Type: [0/1]   LED output
        PINTYP_PVG       =  _PINTYP_PVG,        //!< Type: [%/100] Percent of Ubat [1500..8500]
        PINTYP_VOU       =  _PINTYP_VOU         //!< Type: [mV]    Voltage output
    }EAppPinTyp;


   #endif // COMPILER_SWITCH_FAM_TTC20XX

#endif // __ITFBOARDCENTTC20XX__
