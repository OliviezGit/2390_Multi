//**************************************************************************************************
/*!
@file       ItfBoardCenTtc23xx.h
@brief      CEN TTC23xx
@date       23.10.2020
@author     HYDAC/NJP
*/
//**************************************************************************************************

#ifndef __ITFBOARDCENTTC23XX__
  #define __ITFBOARDCENTTC23XX__

   #include <autoconfig.h>
   #include <ItfCoreBoardBasic.h>

   #ifdef COMPILER_SWITCH_FAM_TTC23XX


    #define COMPILER_SWITCH_BSP_DIAGSTATE_MACHINE
    #define COMPILER_SWITCH_FLASH_SETTING
    #define COMPILER_SWITCH_WAKE_UP_PIN
    #define COMPILER_SWITCH_WAKE_UP_CAN
    #define COMPILER_SWITCH_SSP_VAR
    #define COMPILER_SWITCH_EMERGENCY_STOP
    #define COMPILER_SWITCH_FORCE_FEATURE

    #define COMPILER_SWITCH_FORCED_SHUTDOWN

    //#define COMPILER_SWITCH_ETH_HEXFILE_FLASH

    #define COMPILER_SWITCH_INIT_WATCHDOG

    #define COMPILER_SWITCH_DB_LIST_64
    #define COMPILER_SWITCH_BLO_60_SIG_60

    #define COMPILER_SWITCH_LINBUS
#ifndef COMPILER_SWITCH_ECU_TTC2310
    #define COMPILER_SWITCH_ETHBUS
#endif

#ifdef COMPILER_SWITCH_TAR_HW
    #define COMPILER_SWITCH_SENT
#ifdef COMPILER_SWITCH_ECU_TTC2390
    #define COMPILER_SWITCH_LFS_FEATURE
#endif
#endif

    #define COMPILER_SWITCH_CANBUS
       #define _CS_CANBUS_4_

    //! Can Bus
    typedef enum
    {
        CAN_BUS0,          //!< CAN Bus 0
        CAN_BUS1,          //!< CAN Bus 1
        CAN_BUS2,          //!< CAN Bus 3
        CAN_BUS3,          //!< CAN Bus 4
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

        CBUS2_HWBUF_RCV0,    //!< 14 - Receive hardware buffer
        CBUS2_HWBUF_RCV1,    //!< 15 - Receive hardware buffer
        CBUS2_HWBUF_SND0,    //!< 16 - Send hardware buffer
        CBUS2_HWBUF_SND1,    //!< 17 - Send hardware buffer
        CBUS2_HWBUF_SND2,    //!< 18 - Send hardware buffer
        CBUS2_HWBUF_SND3,    //!< 19 - Send hardware buffer
        CBUS2_HWBUF_SND4,    //!< 20 - Send hardware buffer


        CBUS3_HWBUF_RCV0,    //!< 21 - Receive hardware buffer
        CBUS3_HWBUF_RCV1,    //!< 22 - Receive hardware buffer
        CBUS3_HWBUF_SND0,    //!< 23 - Send hardware buffer
        CBUS3_HWBUF_SND1,    //!< 24 - Send hardware buffer
        CBUS3_HWBUF_SND2,    //!< 25 - Send hardware buffer
        CBUS3_HWBUF_SND3,    //!< 26 - Send hardware buffer
        CBUS3_HWBUF_SND4,    //!< 27 - Send hardware buffer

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
        IDX_33,
        IDX_34,
        IDX_35,
        IDX_36,
        IDX_37,
        IDX_38,
        IDX_39,
        IDX_40,
        IDX_41,
        IDX_42,
        IDX_43,
        IDX_44,
        IDX_45,
        IDX_46,
        IDX_47,
        IDX_48,
        IDX_49,
        IDX_50,
        IDX_51,
        IDX_52,
        IDX_53,
        IDX_54,
        IDX_55,
        IDX_56,
        IDX_57,
        IDX_58,
        IDX_59,
        IDX_60,
        IDX_61,
        IDX_62,
        IDX_63,
        IDX_MAX
    };



    #define FIRST_OUTPUT_PIN  IDX_25                   //!< First output PIN
    #define FIRST_MULTI_PIN   IDX_25                   //!< First multiple PIN

    typedef enum
    {
        PIN_SYS = IDX_00,   //!< System pin
        // G01 - 5V ADC inputs (4 mode)
        PIN_BE4 = IDX_01,   //!< [00]
        PIN_BE3 = IDX_02,   //!< [01]
        PIN_BF4 = IDX_03,   //!< [02]
        PIN_BF3 = IDX_04,   //!< [03]
        PIN_BG4 = IDX_05,   //!< [04]
        PIN_BG3 = IDX_06,   //!< [05]
        PIN_BH4 = IDX_07,   //!< [06]
        PIN_BH3 = IDX_08,   //!< [07]
        /* TTC2310: 32V ADC inputs
           TTC2390: DOP LS outputs */
        PIN_AH1 = IDX_09,   //!< [00]
        PIN_AH2 = IDX_10,   //!< [01]
        PIN_AJ1 = IDX_11,   //!< [02]
        PIN_AJ2 = IDX_12,   //!< [03]
        // Timer/SENT inputs
        PIN_AA4 = IDX_13,   //!< [04]
        PIN_AA3 = IDX_14,   //!< [05]
        PIN_AB4 = IDX_15,   //!< [06]
        PIN_AB3 = IDX_16,   //!< [07]
        // Timer/CL inputs
        PIN_AC4 = IDX_17,   //!< [08]
        PIN_AC3 = IDX_18,   //!< [09]
        PIN_AD4 = IDX_19,   //!< [10]
        PIN_AD3 = IDX_20,   //!< [11]
        PIN_AE4 = IDX_21,   //!< [12]
        PIN_AE3 = IDX_22,   //!< [13]
        PIN_AF4 = IDX_23,   //!< [14]
        PIN_AF3 = IDX_24,   //!< [15]
        // PWM HS outputs (4A)
        PIN_BC1 = IDX_25,   //!< [00]
        PIN_BD1 = IDX_26,   //!< [01]
        PIN_BE1 = IDX_27,   //!< [02]
        PIN_BF1 = IDX_28,   //!< [03]
        PIN_BG1 = IDX_29,   //!< [04]
        PIN_BH1 = IDX_30,   //!< [05]
        PIN_BJ1 = IDX_31,   //!< [06]
        PIN_BK1 = IDX_32,   //!< [07]
        // PWM HS outputs (8A)
        PIN_AL1 = IDX_33,   //!< [08]
        PIN_AM1 = IDX_34,   //!< [09]
        // PWM LS outputs with timer feedback
        PIN_AA2 = IDX_35,
        PIN_AB2 = IDX_36,   //!< [11]
        PIN_AC2 = IDX_37,   //!< [00]
        PIN_AD2 = IDX_38,   //!< [01]
        // PWM LS outputs
        PIN_AE2 = IDX_39,   //!< [02]
        PIN_AF2 = IDX_40,   //!< [03]
        PIN_AG1 = IDX_41,   //!< [04]
        PIN_AG2 = IDX_42,   //!< [05]
        // DOP HS outputs
        PIN_BA1 = IDX_43,   //!< [06]
        PIN_BB1 = IDX_44,   //!< [07]
        PIN_AA1 = IDX_45,   //!< [08]
        PIN_AB1 = IDX_46,   //!< [09]
        PIN_AC1 = IDX_47,   //!< [10]
        PIN_AD1 = IDX_48,   //!< [11]
        PIN_AE1 = IDX_49,   //!< [12]
        PIN_AF1 = IDX_50,   //!< [13]
        // PVG/DOP outputs
        PIN_BA2 = IDX_51,   //!< [14]
        PIN_BB2 = IDX_52,   //!< [15]
        PIN_BC2 = IDX_53,   //!< [16]
        PIN_BD2 = IDX_54,   //!< [17]
        PIN_BE2 = IDX_55,   //!< [18]
        PIN_BF2 = IDX_56,   //!< [19]
        PIN_BG2 = IDX_57,   //!< [20]
        PIN_BH2 = IDX_58,   //!< [21]
        PIN_BJ2 = IDX_59,   //!< [22]
        PIN_BK2 = IDX_60,   //!< [23]
        // Emergency Shut-Off inputs
        PIN_AK1 = IDX_61,   //!< [61]
        PIN_AK2 = IDX_62,   //!< [62]
        // Emergency Shut-Off outputs
        PIN_AK3 = IDX_63,   //!< [63]
        // Defines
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

        PINSUPPLY_S0,       //!< 1 - Voltage PIN supply sensor '0'
        PINSUPPLY_S1,       //!< 2 - Voltage PIN supply sensor '1'
        PINSUPPLY_S2        //!< 3 - Voltage PIN supply sensor '2'
    };

    //! System PINs, internal/sys pin table index
    #define PIN_SYS_K15_IDX        (0)      //!< 0 - K15
    #define PIN_SYS_WAKEUP_IDX     (1)      //!< 1 - Wake-Up
    #define PIN_SYS_SSW_A_IDX      (2)      //!< 2 - Safety Switch A
    #define PIN_SYS_SSW_B_IDX      (3)      //!< 3 - Safety Switch B
    #define PIN_SYS_S0_IDX         (4)      //!< 4 - Sensor Supply 0
    #define PIN_SYS_S1_IDX         (5)      //!< 5 - Sensor Supply 1
    #define PIN_SYS_S2_IDX         (6)      //!< 6 - Sensor Supply 2 (Variable)
    #define PIN_SYS_BAT_IDX        (7)      //!< 7 - BAT+ power
    #define PIN_SYS_BAT_CPU_IDX    (8)      //!< 8 - BAT+ CPU
    #define PIN_SYS_TEMP_IDX       (9)      //!< 9 - Temperature

    #define SYSPIN_MAX         10           //!< System PIN count

    //! System PINs, external, e.g. with PtcMst
    #define PIN_SYS_K15        (IDX_MAX+PIN_SYS_K15_IDX)        //!< 64 - K15
    #define PIN_SYS_WAKEUP     (IDX_MAX+PIN_SYS_WAKEUP_IDX)     //!< 65 - Wake-Up
    #define PIN_SYS_SSW_A      (IDX_MAX+PIN_SYS_SSW_A_IDX)      //!< 66 - Safety Switch A
    #define PIN_SYS_SSW_B      (IDX_MAX+PIN_SYS_SSW_B_IDX)      //!< 67 - Safety Switch B
    #define PIN_SYS_S0         (IDX_MAX+PIN_SYS_S0_IDX)         //!< 68 - Sensor Supply 0
    #define PIN_SYS_S1         (IDX_MAX+PIN_SYS_S1_IDX)         //!< 69 - Sensor Supply 1
    #define PIN_SYS_S2         (IDX_MAX+PIN_SYS_S2_IDX)         //!< 70 - Sensor Supply 2 (Variable)
    #define PIN_SYS_BAT        (IDX_MAX+PIN_SYS_BAT_IDX)        //!< 71 - BAT+ power
    #define PIN_SYS_BAT_CPU    (IDX_MAX+PIN_SYS_BAT_CPU_IDX)    //!< 72 - BAT+ CPU
    #define PIN_SYS_TEMP       (IDX_MAX+PIN_SYS_TEMP_IDX)       //!< 73 - Temperature

    #define PIN_SYS_START      PIN_SYS_K15      //!< System pins start
    #define PIN_SYS_END        PIN_SYS_TEMP     //!< System pins end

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
        PINTYP_DOU_LS    =  _PINTYP_DOU_LS,     //!< Type: [0/1]   Digital low-side output, TTC2310: not supported
        PINTYP_PWM       =  _PINTYP_PWM,        //!< Type: [duty]  PWM high-side output
        PINTYP_PWM_LS    =  _PINTYP_PWM_LS,     //!< Type: [duty]  PWM low-side output
        PINTYP_LED       =  _PINTYP_LED,        //!< Type: [0/1]   LED output
        PINTYP_PVG       =  _PINTYP_PVG,        //!< Type: [%/100] Percent of Ubat [1500..8500]
        PINTYP_VOU       =  _PINTYP_VOU,        //!< Type: [mV]    Voltage output
        PINTYP_EOU       =  _PINTYP_EOU         //!< Type: [duty]  Emergency shut-off output
    }EAppPinTyp;


   #endif // COMPILER_SWITCH_FAM_TTC23XX

#endif // __ITFBOARDCENTTC23XX__
