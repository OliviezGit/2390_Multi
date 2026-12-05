//**************************************************************************************************
//! @crc        3828435947
//! @file       Sys_PtcAcc.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 20:06:22   HYDAC/HCP-CC
//**************************************************************************************************

#include <Sys_PtcAcc.h>
// Global array with access information of all protocols
const TAppPtcAcc g_atPtcAppAccess[INST_PTC_MAX] =
{
    { "DMX", INST_APP_APP01_DMX_PTCDMX, APP_APP01, ACC_APP_APP01 },
    { "UDS", INST_APP_APP01_UDS_PTCUDS, APP_APP01, ACC_APP_APP01 },
};
