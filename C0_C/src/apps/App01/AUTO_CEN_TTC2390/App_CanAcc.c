//**************************************************************************************************
//! @crc        143588690
//! @file       App_CanAcc.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-07 13:53:19   HYDAC/HCP-CC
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
