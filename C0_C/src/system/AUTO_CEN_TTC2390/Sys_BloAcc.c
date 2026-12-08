//**************************************************************************************************
//! @crc        3966664709
//! @file       Sys_BloAcc.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 21:12:59   HYDAC/HCP-CC
//**************************************************************************************************

#include <Sys_BloAcc.h>
	// Global array with access information of all blocks
const TAppBloAcc g_atBloAppAccess[INST_BLO_MAX] =
{
    { "CBUS", INST_APP_APP01_CBUS_CAN_BUS0, APP_APP01, ACC_APP_APP02 },
    { "ERR", INST_APP_APP01_ERR_DST_INVALIDAPP01ERR, APP_APP01, ACC_APP_NA },
    { "ERR", INST_APP_APP01_ERR_DST_BANK1_INVALIDAPP02ERR, APP_APP01, ACC_APP_NA },
    { "ERR", INST_APP_APP01_ERR_DST_BANK2_INVALIDAPP02ERR, APP_APP01, ACC_APP_NA },
    { "ERR", INST_APP_APP01_ERR_SYS_TRAPAPP01ERR, APP_APP01, ACC_APP_NA },
    { "ERR", INST_APP_APP01_ERR_BRBLUDSERR, APP_APP01, ACC_APP_NA },
    { "CSND", INST_APP_APP01_CSND_TEST_1, APP_APP01, ACC_APP_NA },
    { "SIL", INST_APP_APP01_SIL_ECU0_SAFETY, APP_APP01, ACC_APP_NA },
    { "SIL", INST_APP_APP01_SIL_ECU1_SAFETY, APP_APP01, ACC_APP_NA },
    { "SIL", INST_APP_APP01_SIL_ECUSIL, APP_APP01, ACC_APP_NA },
    { "SIL", INST_APP_APP01_SIL_SENSORSUPPLY, APP_APP01, ACC_APP_NA },
};
