//**************************************************************************************************
//! @crc        143588690
//! @file       App_CanAcc.c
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

#include <ItfCoreCan.h>
#include <App_AppAcc.h>

	const TCanBusAccess gCan_catAppAcc[CAN_BUS_MAX] = 
{
	//  eCanBus, i8AppMaster,   u32AppAccess
    { CAN_BUS0, APP_APP01, ACC_APP_APP02 }, // CAN_BUS_A
    { CAN_BUS1, APP_NA, ACC_APP_NA }, // Not configured
    { CAN_BUS2, APP_NA, ACC_APP_NA }, // Not configured
    { CAN_BUS3, APP_NA, ACC_APP_NA }, // Not configured
};
