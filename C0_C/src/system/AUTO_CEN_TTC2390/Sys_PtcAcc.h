//**************************************************************************************************
//! @crc        2848790753
//! @file       Sys_PtcAcc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-09 08:25:01   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef _SYS_PTCACC_
#define _SYS_PTCACC_

#include <ItfTypes.h>
#include <Sys_AppAcc.h>

// All protocol instances
typedef enum
{
    INST_APP_APP01_DMX_PTCDMX,
    INST_APP_APP01_UDS_PTCUDS,
    INST_PTC_MAX
} EPtcInst;

// Struct with information about master application and applications with access
typedef struct
{
	TChar       achPtcType[32]; // [STR] protocol type
	EPtcInst    ePtcInst;       // [ENU] protocol instance
	EAppId      eMaster;        // [ENU] Master application
	TUint32     u32Access;      // [DEF] Applications with access
} TAppPtcAcc;
extern const TAppPtcAcc g_atPtcAppAccess[INST_PTC_MAX]; 

#endif
