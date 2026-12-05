//**************************************************************************************************
//! @crc        3550723554
//! @file       Sys_CanAcc.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 20:06:22   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreCan.h>
#include <Sys_AppAcc.h>

	const TCanBusAccess gCan_catAppAcc[CAN_BUS_MAX] = 
{
	//  eCanBus, i8AppMaster,   u32AppAccess
    { CAN_BUS0, APP_APP01, ACC_APP_APP02 }, // CAN_BUS_A
    { CAN_BUS1, APP_NA, ACC_APP_NA }, // Not configured
    { CAN_BUS2, APP_NA, ACC_APP_NA }, // Not configured
    { CAN_BUS3, APP_NA, ACC_APP_NA }, // Not configured
};

//numrxfifos 1
//rxfifosize 32
//canmsgsize: sizeof(TCanMsg) = 16
//fifoappstructsize: sizeof(TMCFifoClient) = 4
//configuredapps:  2
//maxoverhead = fifoappstructsize * numrxfifos * configuredapps
//memory_size = canmsgsize * allrxfifosize + maxoverhead
#ifdef COMPILER_SWITCH_TAR_HW
DEF_SYM(CANTASK_BUFFER_MEMORY_SIZE, 520);
#endif //COMPILER_SWITCH_TAR_HW
