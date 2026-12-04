//**************************************************************************************************
/*!
@file       ItfBoardCenTtc27xx.h
@brief      CEN TTC27xx
@date       17.01.2025
@author     HYDAC Software GmbH
*/
//**************************************************************************************************

#ifndef __ITFBOARDCENTTC27XX__
  #define __ITFBOARDCENTTC27XX__

   #include <autoconfig.h>
   #include <ItfCoreBoardBasic.h>

   #ifdef COMPILER_SWITCH_FAM_TTC27XX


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
    #define COMPILER_SWITCH_ETHBUS

#ifdef COMPILER_SWITCH_TAR_HW
    #define COMPILER_SWITCH_SENT
    #define COMPILER_SWITCH_LFS_FEATURE
#endif

    #define COMPILER_SWITCH_CANBUS
       #define _CS_CANBUS_8_

    //! Can Bus
    typedef enum
    {
        CAN_BUS0    = 0,          //!< CAN Bus 0
        CAN_BUS1    = 1,          //!< CAN Bus 1
        CAN_BUS2    = 2,          //!< CAN Bus 2
        CAN_BUS3    = 3,          //!< CAN Bus 3
        CAN_BUS4    = 4,          //!< CAN Bus 4
        CAN_BUS5    = 5,          //!< CAN Bus 5
        CAN_BUS6    = 6,          //!< CAN Bus 6
        CAN_BUS7    = 7,          //!< CAN Bus 7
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

        CBUS4_HWBUF_RCV0,    //!< 28 - Receive hardware buffer
        CBUS4_HWBUF_RCV1,    //!< 29 - Receive hardware buffer
        CBUS4_HWBUF_SND0,    //!< 30 - Send hardware buffer
        CBUS4_HWBUF_SND1,    //!< 31 - Send hardware buffer
        CBUS4_HWBUF_SND2,    //!< 32 - Send hardware buffer
        CBUS4_HWBUF_SND3,    //!< 33 - Send hardware buffer
        CBUS4_HWBUF_SND4,    //!< 34 - Send hardware buffer

        CBUS5_HWBUF_RCV0,    //!< 35 - Receive hardware buffer
        CBUS5_HWBUF_RCV1,    //!< 36 - Receive hardware buffer
        CBUS5_HWBUF_SND0,    //!< 37 - Send hardware buffer
        CBUS5_HWBUF_SND1,    //!< 38 - Send hardware buffer
        CBUS5_HWBUF_SND2,    //!< 39 - Send hardware buffer
        CBUS5_HWBUF_SND3,    //!< 40 - Send hardware buffer
        CBUS5_HWBUF_SND4,    //!< 41 - Send hardware buffer

        CBUS6_HWBUF_RCV0,    //!< 42 - Receive hardware buffer
        CBUS6_HWBUF_RCV1,    //!< 43 - Receive hardware buffer
        CBUS6_HWBUF_SND0,    //!< 44 - Send hardware buffer
        CBUS6_HWBUF_SND1,    //!< 45 - Send hardware buffer
        CBUS6_HWBUF_SND2,    //!< 46 - Send hardware buffer
        CBUS6_HWBUF_SND3,    //!< 47 - Send hardware buffer
        CBUS6_HWBUF_SND4,    //!< 48 - Send hardware buffer

        CBUS7_HWBUF_RCV0,    //!< 49 - Receive hardware buffer
        CBUS7_HWBUF_RCV1,    //!< 50 - Receive hardware buffer
        CBUS7_HWBUF_SND0,    //!< 51 - Send hardware buffer
        CBUS7_HWBUF_SND1,    //!< 52 - Send hardware buffer
        CBUS7_HWBUF_SND2,    //!< 53 - Send hardware buffer
        CBUS7_HWBUF_SND3,    //!< 54 - Send hardware buffer
        CBUS7_HWBUF_SND4,    //!< 55 - Send hardware buffer

        HWBUF_NA = 0xFF      //!<       No hardware buffer
    }ECBusHwBuf;

    enum
    {
        IDX_000,  // Dummy index
        IDX_001,
        IDX_002,
        IDX_003,
        IDX_004,
        IDX_005,
        IDX_006,
        IDX_007,
        IDX_008,
        IDX_009,
        IDX_010,
        IDX_011,
        IDX_012,
        IDX_013,
        IDX_014,
        IDX_015,
        IDX_016,
        IDX_017,
        IDX_018,
        IDX_019,
        IDX_020,
        IDX_021,
        IDX_022,
        IDX_023,
        IDX_024,
        IDX_025,
        IDX_026,
        IDX_027,
        IDX_028,
        IDX_029,
        IDX_030,
        IDX_031,
        IDX_032,
        IDX_033,
        IDX_034,
        IDX_035,
        IDX_036,
        IDX_037,
        IDX_038,
        IDX_039,
        IDX_040,
        IDX_041,
        IDX_042,
        IDX_043,
        IDX_044,
        IDX_045,
        IDX_046,
        IDX_047,
        IDX_048,
        IDX_049,
        IDX_050,
        IDX_051,
        IDX_052,
        IDX_053,
        IDX_054,
        IDX_055,
        IDX_056,
        IDX_057,
        IDX_058,
        IDX_059,
        IDX_060,
        IDX_061,
        IDX_062,
        IDX_063,
        IDX_064,
        IDX_065,
        IDX_066,
        IDX_067,
        IDX_068,
        IDX_069,
        IDX_070,
        IDX_071,
        IDX_072,
        IDX_073,
        IDX_074,
        IDX_075,
        IDX_076,
        IDX_077,
        IDX_078,
        IDX_079,
        IDX_080,
        IDX_081,
        IDX_082,
        IDX_083,
        IDX_084,
        IDX_085,
        IDX_086,
        IDX_087,
        IDX_088,
        IDX_089,
        IDX_090,
        IDX_091,
        IDX_092,
        IDX_093,
        IDX_094,
        IDX_095,
        IDX_096,
        IDX_097,
        IDX_098,
        IDX_099,
        IDX_100,
        IDX_101,
        IDX_102,
        IDX_103,
        IDX_104,
        IDX_105,
        IDX_106,
        IDX_107,
        IDX_108,
        IDX_109,
        IDX_110,
        IDX_111,
        IDX_112,
        IDX_113,
        IDX_114,
        IDX_115,
        IDX_116,
        IDX_117,
        IDX_118,
        IDX_119,
        IDX_120,
        IDX_121,
        IDX_122,
        IDX_123,
        IDX_124,
        IDX_125,
        IDX_126,
        IDX_127,
        IDX_128,
        IDX_129,
        IDX_130,
        IDX_131,
        IDX_132,
        IDX_MAX
    };



    #define FIRST_OUTPUT_PIN    IDX_063                 //!< First output PIN
    #define FIRST_MULTI_PIN     IDX_063                 //!< First multiple PIN

    typedef enum
    {
        PIN_SYS = IDX_000,   //!< System pin
        // 5V ADC inputs (4 mode)
        PIN_BE4 = IDX_001,   //!< [001]
        PIN_BE3 = IDX_002,   //!< [002]
        PIN_BF4 = IDX_003,   //!< [003]
        PIN_BF3 = IDX_004,   //!< [004]
        PIN_BG4 = IDX_005,   //!< [005]
        PIN_BG3 = IDX_006,   //!< [006]
        PIN_BH4 = IDX_007,   //!< [007]
        PIN_BH3 = IDX_008,   //!< [008]
        PIN_CF3 = IDX_009,   //!< [009]
        PIN_CF4 = IDX_010,   //!< [010]
        PIN_CE4 = IDX_011,   //!< [011]
        PIN_CD4 = IDX_012,   //!< [012]
        PIN_CC4 = IDX_013,   //!< [013]
        PIN_CE3 = IDX_014,   //!< [014]
        PIN_CD3 = IDX_015,   //!< [015]
        PIN_CC3 = IDX_016,   //!< [016]
        PIN_DC3 = IDX_017,   //!< [017]
        PIN_DD3 = IDX_018,   //!< [018]
        PIN_DE3 = IDX_019,   //!< [019]
        PIN_DF3 = IDX_020,   //!< [020]
        PIN_DG3 = IDX_021,   //!< [021]
        PIN_DH3 = IDX_022,   //!< [022]
        PIN_DJ3 = IDX_023,   //!< [023]
        PIN_DK3 = IDX_024,   //!< [024]
        PIN_DG4 = IDX_025,   //!< [025]
        PIN_DH4 = IDX_026,   //!< [026]
        PIN_DJ4 = IDX_027,   //!< [027]
        PIN_DK4 = IDX_028,   //!< [028]
        PIN_CA4 = IDX_029,   //!< [029]
        PIN_CB4 = IDX_030,   //!< [030]
        PIN_CA3 = IDX_031,   //!< [031]
        PIN_CB3 = IDX_032,   //!< [032]
        // 32V ADC inputs (2 mode)
        PIN_DC4 = IDX_033,   //!< [033]
        PIN_DD4 = IDX_034,   //!< [034]
        PIN_DE4 = IDX_035,   //!< [035]
        PIN_DF4 = IDX_036,   //!< [036]
        PIN_DH2 = IDX_037,   //!< [037]
        PIN_DG2 = IDX_038,   //!< [038]
        PIN_CF2 = IDX_039,   //!< [039]
        PIN_CG2 = IDX_040,   //!< [040]
        PIN_CH2 = IDX_041,   //!< [041]
        PIN_CJ2 = IDX_042,   //!< [042]
        PIN_CG1 = IDX_043,   //!< [043]
        PIN_CH1 = IDX_044,   //!< [044]
        PIN_AK1 = IDX_045,   //!< [045]
        PIN_AK2 = IDX_046,   //!< [046]
        // Timer/SENT inputs
        PIN_AD4 = IDX_047,   //!< [047]
        PIN_AD3 = IDX_048,   //!< [048]
        PIN_AE4 = IDX_049,   //!< [049]
        PIN_AE3 = IDX_050,   //!< [050]
        PIN_DJ1 = IDX_051,   //!< [051]
        PIN_DH1 = IDX_052,   //!< [052]
        PIN_CK1 = IDX_053,   //!< [053]
        PIN_CJ1 = IDX_054,   //!< [054]
        // Timer inputs
        PIN_AF4 = IDX_055,   //!< [055]
        PIN_AF3 = IDX_056,   //!< [056]
        PIN_AG4 = IDX_057,   //!< [057]
        PIN_AG3 = IDX_058,   //!< [058]
        PIN_AH4 = IDX_059,   //!< [059]
        PIN_AH3 = IDX_060,   //!< [060]
        PIN_AJ4 = IDX_061,   //!< [061]
        PIN_AJ3 = IDX_062,   //!< [062]
        //PWM HS outputs (4A)
        PIN_AA1 = IDX_063,   //!< [063]
        PIN_AB1 = IDX_064,   //!< [064]
        PIN_AD1 = IDX_065,   //!< [065]
        PIN_AC1 = IDX_066,   //!< [066]
        PIN_AF1 = IDX_067,   //!< [067]
        PIN_AE1 = IDX_068,   //!< [068]
        PIN_CA1 = IDX_069,   //!< [069]
        PIN_CA2 = IDX_070,   //!< [070]
        PIN_CD1 = IDX_071,   //!< [071]
        PIN_CC1 = IDX_072,   //!< [072]
        PIN_CF1 = IDX_073,   //!< [073]
        PIN_CE1 = IDX_074,   //!< [074]
        PIN_CL2 = IDX_075,   //!< [075]
        PIN_CK2 = IDX_076,   //!< [076]
        PIN_BA1 = IDX_077,   //!< [077]
        PIN_AK3 = IDX_078,   //!< [078]
        PIN_BC1 = IDX_079,   //!< [079]
        PIN_BB1 = IDX_080,   //!< [080]
        PIN_BE1 = IDX_081,   //!< [081]
        PIN_BD1 = IDX_082,   //!< [082]
        PIN_BG1 = IDX_083,   //!< [083]
        PIN_BF1 = IDX_084,   //!< [084]
        PIN_BJ1 = IDX_085,   //!< [085]
        PIN_BH1 = IDX_086,   //!< [086]
        PIN_BL2 = IDX_087,   //!< [087]
        PIN_BK1 = IDX_088,   //!< [088]
        PIN_DD2 = IDX_089,   //!< [089]
        PIN_DC2 = IDX_090,   //!< [090]
        PIN_CB1 = IDX_091,   //!< [091]
        PIN_CB2 = IDX_092,   //!< [092]
        PIN_CD2 = IDX_093,   //!< [093]
        PIN_CC2 = IDX_094,   //!< [094]
        PIN_DB1 = IDX_095,   //!< [095]
        PIN_DA1 = IDX_096,   //!< [096]
        PIN_DD1 = IDX_097,   //!< [097]
        PIN_DC1 = IDX_098,   //!< [098]
        PIN_DF1 = IDX_099,   //!< [099]
        PIN_DE1 = IDX_100,   //!< [100]
        PIN_DL2 = IDX_101,   //!< [101]
        PIN_DK1 = IDX_102,   //!< [102]
        // PWM HS outputs (8A)
        PIN_AL1 = IDX_103,   //!< [103]
        PIN_AM1 = IDX_104,   //!< [104]
        PIN_DL1 = IDX_105,   //!< [105]
        PIN_DM1 = IDX_106,   //!< [106]
        PIN_CL1 = IDX_107,   //!< [107]
        PIN_CM1 = IDX_108,   //!< [108]
        // DOP HS outputs (4A)
        PIN_BB2 = IDX_109,   //!< [109]
        PIN_BA2 = IDX_110,   //!< [110]
        PIN_BD2 = IDX_111,   //!< [111]
        PIN_BC2 = IDX_112,   //!< [112]
        PIN_BF2 = IDX_113,   //!< [113]
        PIN_BE2 = IDX_114,   //!< [114]
        PIN_BH2 = IDX_115,   //!< [115]
        PIN_BG2 = IDX_116,   //!< [116]
        PIN_BK2 = IDX_117,   //!< [117]
        PIN_BJ2 = IDX_118,   //!< [118]
        PIN_BA3 = IDX_119,   //!< [119]
        PIN_AL2 = IDX_120,   //!< [120]
        // PWM/DOP LS 4A (+FM) outputs
        PIN_AJ2 = IDX_121,   //!< [121]
        PIN_AJ1 = IDX_122,   //!< [122]
        // PWM/DOP LS 4A output
        PIN_AB2 = IDX_123,   //!< [123]
        PIN_AA2 = IDX_124,   //!< [124]
        PIN_AC2 = IDX_125,   //!< [125]
        PIN_AD2 = IDX_126,   //!< [126]
        PIN_AE2 = IDX_127,   //!< [127]
        PIN_AF2 = IDX_128,   //!< [128]
        PIN_AG1 = IDX_129,   //!< [129]
        PIN_AG2 = IDX_130,   //!< [130]
        PIN_AH2 = IDX_131,   //!< [131]
        PIN_AH1 = IDX_132,   //!< [132]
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
        PINSUPPLY_S2,       //!< 3 - Voltage PIN supply sensor '2'
        PINSUPPLY_S3,       //!< 4 - Voltage PIN supply sensor '3'
        PINSUPPLY_S4        //!< 5 - Voltage PIN supply sensor '4'
    };

    //! System PINs, internal/sys pin table index
    #define PIN_SYS_K15_IDX        (0)      //!< 0 - K15
    #define PIN_SYS_WAKEUP_IDX     (1)      //!< 1 - Wake-Up
    #define PIN_SYS_SSW_A_IDX      (2)      //!< 2 - Safety Switch A
    #define PIN_SYS_SSW_B_IDX      (3)      //!< 3 - Safety Switch B
    #define PIN_SYS_SSW_C_IDX      (4)      //!< 4 - Safety Switch C
    #define PIN_SYS_S0_IDX         (5)      //!< 5 - Sensor Supply 0
    #define PIN_SYS_S1_IDX         (6)      //!< 6 - Sensor Supply 1
    #define PIN_SYS_S2_IDX         (7)      //!< 7 - Sensor Supply 2
    #define PIN_SYS_S3_IDX         (8)      //!< 8 - Sensor Supply 3
    #define PIN_SYS_S4_IDX         (9)      //!< 9 - Sensor Supply 4 (Variable)
    #define PIN_SYS_BAT_IDX        (10)     //!< 10 - BAT+ power
    #define PIN_SYS_BAT_CPU_IDX    (11)     //!< 11 - BAT+ CPU
    #define PIN_SYS_TEMP_IDX       (12)     //!< 12 - Temperature

    //! System PINs, external, e.g. with PtcMst
    #define PIN_SYS_K15        (IDX_MAX+PIN_SYS_K15_IDX)        //!< 133 - K15
    #define PIN_SYS_WAKEUP     (IDX_MAX+PIN_SYS_WAKEUP_IDX)     //!< 134 - Wake-Up
    #define PIN_SYS_SSW_A      (IDX_MAX+PIN_SYS_SSW_A_IDX)      //!< 135 - Safety Switch A
    #define PIN_SYS_SSW_B      (IDX_MAX+PIN_SYS_SSW_B_IDX)      //!< 136 - Safety Switch B
    #define PIN_SYS_SSW_C      (IDX_MAX+PIN_SYS_SSW_C_IDX)      //!< 137 - Safety Switch C
    #define PIN_SYS_S0         (IDX_MAX+PIN_SYS_S0_IDX)         //!< 138 - Sensor Supply 0
    #define PIN_SYS_S1         (IDX_MAX+PIN_SYS_S1_IDX)         //!< 139 - Sensor Supply 1
    #define PIN_SYS_S2         (IDX_MAX+PIN_SYS_S2_IDX)         //!< 140 - Sensor Supply 2
    #define PIN_SYS_S3         (IDX_MAX+PIN_SYS_S3_IDX)         //!< 141 - Sensor Supply 3
    #define PIN_SYS_S4         (IDX_MAX+PIN_SYS_S4_IDX)         //!< 142 - Sensor Supply 4 (Variable)
    #define PIN_SYS_BAT        (IDX_MAX+PIN_SYS_BAT_IDX)        //!< 143 - BAT+ power
    #define PIN_SYS_BAT_CPU    (IDX_MAX+PIN_SYS_BAT_CPU_IDX)    //!< 144 - BAT+ CPU
    #define PIN_SYS_TEMP       (IDX_MAX+PIN_SYS_TEMP_IDX)       //!< 145 - Temperature

    #define PIN_SYS_START      PIN_SYS_K15      //!< System pins start
    #define PIN_SYS_END        PIN_SYS_TEMP     //!< System pins end

    #define SYSPIN_MAX         13               //!< System PIN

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
        PINTYP_DOU_LS    =  _PINTYP_DOU_LS,     //!< Type: [0/1]   Digital low-side output
        PINTYP_PWM       =  _PINTYP_PWM,        //!< Type: [duty]  PWM high-side output
        PINTYP_PWM_LS    =  _PINTYP_PWM_LS,     //!< Type: [duty]  PWM low-side output
        PINTYP_LED       =  _PINTYP_LED,        //!< Type: [0/1]   LED output
        PINTYP_PVG       =  _PINTYP_PVG,        //!< Type: [%/100] Percent of Ubat [1500..8500]
        PINTYP_VOU       =  _PINTYP_VOU,        //!< Type: [mV]    Voltage output
        PINTYP_EOU       =  _PINTYP_EOU         //!< Type: [duty]  Emergency shut-off output
    }EAppPinTyp;


   #endif // COMPILER_SWITCH_FAM_TTC27XX

#endif // __ITFBOARDCENTTC27XX__
