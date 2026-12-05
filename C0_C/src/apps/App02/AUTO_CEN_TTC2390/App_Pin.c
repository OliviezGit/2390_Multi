//**************************************************************************************************
//! @crc        2466998021
//! @file       App_Pin.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:59:24   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreBoard.h>
#include <App_Pin.h>
#include <App_AppAcc.h>

const TAppPin gPin_catApp[PIN_MAX] = 
{
    // Idx  Pin    Map-Opt       Pin Type        Safety        Res Pos          Pin-Thr Low       Pin-Thr Hig       Pin-PWM FB-Idx     Pin-Pwm Freq,        App Master,   App Access
    {   0,    0,  PIN_FIX,      PINTYP_NA,      CIO_NA,    PINRES_CFG_NA,                0,                0,                0,                0,           APP_NA,       ACC_APP_NA },
    {   1, PIN_BE4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   2, PIN_BE3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   3, PIN_BF4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   4, PIN_BF3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   5, PIN_BG4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   6, PIN_BG3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   7, PIN_BH4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   8, PIN_BH3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {   9, PIN_AH1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  10, PIN_AH2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  11, PIN_AJ1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  12, PIN_AJ2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  13, PIN_AA4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  14, PIN_AA3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  15, PIN_AB4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  16, PIN_AB3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  17, PIN_AC4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  18, PIN_AC3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  19, PIN_AD4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  20, PIN_AD3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  21, PIN_AE4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  22, PIN_AE3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  23, PIN_AF4,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  24, PIN_AF3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  25, PIN_BC1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  26, PIN_BD1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  27, PIN_BE1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  28, PIN_BF1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  29, PIN_BG1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  30, PIN_BH1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  31, PIN_BJ1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  32, PIN_BK1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  33, PIN_AL1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  34, PIN_AM1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  35, PIN_AA2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  36, PIN_AB2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  37, PIN_AC2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  38, PIN_AD2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  39, PIN_AE2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  40, PIN_AF2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  41, PIN_AG1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  42, PIN_AG2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  43, PIN_BA1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  44, PIN_BB1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  45, PIN_AA1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  46, PIN_AB1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  47, PIN_AC1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  48, PIN_AD1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  49, PIN_AE1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  50, PIN_AF1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  51, PIN_BA2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  52, PIN_BB2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  53, PIN_BC2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  54, PIN_BD2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  55, PIN_BE2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  56, PIN_BF2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  57, PIN_BG2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  58, PIN_BH2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  59, PIN_BJ2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  60, PIN_BK2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  61, PIN_AK1,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  62, PIN_AK2,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA},
    {  63, PIN_AK3,  PIN_FIX,      PINTYP_NA,      CIO_NA,        PINRES_NA,      PINTHR_DFLT,      PINTHR_DFLT,     PINSUPPLY_NA,           CFG_NA,        APP_APP01,     ACC_APP_NA}
};

const TSysPinCfg gPin_catSys[SYSPIN_MAX] =
{
//   Idx,            Pin,       App Master,      App Access
    {  0,     PIN_SYS_K15,        APP_APP01,     ACC_APP_NA},
    {  1,  PIN_SYS_WAKEUP,        APP_APP01,     ACC_APP_NA},
    {  2,   PIN_SYS_SSW_A,        APP_APP01,     ACC_APP_NA},
    {  3,   PIN_SYS_SSW_B,        APP_APP01,     ACC_APP_NA},
    {  4,      PIN_SYS_S0,        APP_APP01,     ACC_APP_NA},
    {  5,      PIN_SYS_S1,        APP_APP01,     ACC_APP_NA},
    {  6,      PIN_SYS_S2,        APP_APP01,     ACC_APP_NA},
    {  7,     PIN_SYS_BAT,        APP_APP01,     ACC_APP_NA},
    {  8, PIN_SYS_BAT_CPU,        APP_APP01,     ACC_APP_NA},
    {  9,    PIN_SYS_TEMP,        APP_APP01,     ACC_APP_NA}
};

#ifdef COMPILER_SWITCH_TAR_PC

    TAppPinDftVal gPin_tSim =
    {
        {
                  0,                                        //!< Idx: 0
                  0,                                        //!< Idx: 1
                  0,                                        //!< Idx: 2
                  0,                                        //!< Idx: 3
                  0,                                        //!< Idx: 4
                  0,                                        //!< Idx: 5
                  0,                                        //!< Idx: 6
                  0,                                        //!< Idx: 7
                  0,                                        //!< Idx: 8
                  0,                                        //!< Idx: 9
                  0,                                        //!< Idx: 10
                  0,                                        //!< Idx: 11
                  0,                                        //!< Idx: 12
                  0,                                        //!< Idx: 13
                  0,                                        //!< Idx: 14
                  0,                                        //!< Idx: 15
                  0,                                        //!< Idx: 16
                  0,                                        //!< Idx: 17
                  0,                                        //!< Idx: 18
                  0,                                        //!< Idx: 19
                  0,                                        //!< Idx: 20
                  0,                                        //!< Idx: 21
                  0,                                        //!< Idx: 22
                  0,                                        //!< Idx: 23
                  0,                                        //!< Idx: 24
                  0,                                        //!< Idx: 25
                  0,                                        //!< Idx: 26
                  0,                                        //!< Idx: 27
                  0,                                        //!< Idx: 28
                  0,                                        //!< Idx: 29
                  0,                                        //!< Idx: 30
                  0,                                        //!< Idx: 31
                  0,                                        //!< Idx: 32
                  0,                                        //!< Idx: 33
                  0,                                        //!< Idx: 34
                  0,                                        //!< Idx: 35
                  0,                                        //!< Idx: 36
                  0,                                        //!< Idx: 37
                  0,                                        //!< Idx: 38
                  0,                                        //!< Idx: 39
                  0,                                        //!< Idx: 40
                  0,                                        //!< Idx: 41
                  0,                                        //!< Idx: 42
                  0,                                        //!< Idx: 43
                  0,                                        //!< Idx: 44
                  0,                                        //!< Idx: 45
                  0,                                        //!< Idx: 46
                  0,                                        //!< Idx: 47
                  0,                                        //!< Idx: 48
                  0,                                        //!< Idx: 49
                  0,                                        //!< Idx: 50
                  0,                                        //!< Idx: 51
                  0,                                        //!< Idx: 52
                  0,                                        //!< Idx: 53
                  0,                                        //!< Idx: 54
                  0,                                        //!< Idx: 55
                  0,                                        //!< Idx: 56
                  0,                                        //!< Idx: 57
                  0,                                        //!< Idx: 58
                  0,                                        //!< Idx: 59
                  0,                                        //!< Idx: 60
                  0,                                        //!< Idx: 61
                  0,                                        //!< Idx: 62
                  0,                                        //!< Idx: 63
                  1,                                        //!< Idx: 64
                  1,                                        //!< Idx: 65
                  1,                                        //!< Idx: 66
                  1,                                        //!< Idx: 67
               5000,                                        //!< Idx: 68
               5000,                                        //!< Idx: 69
               5000,                                        //!< Idx: 70
              12000,                                        //!< Idx: 71
              12000,                                        //!< Idx: 72
                300                                         //!< Idx: 73
        }
    };

    const TPinInfo gPinInfo_ctAppPin =
    {
        gPin_catApp,
        gPin_catSys,
        NULL,
        &gPin_tSim
    };

#else

    const TPinInfo gPinInfo_ctAppPin =
    {
        gPin_catApp,
        gPin_catSys,
        NULL,
        NULL
    };

#endif // COMPILER_SWITCH_TAR_PC

