//**************************************************************************************************
//! @crc        3093884117
//! @file       App_AppAcc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 21:12:59   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef _SYS_APPACC_
#define _SYS_APPACC_

// Access right defines
#define ACC_APP_ALL                              0xffffffff // Access for all apps
#define ACC_APP_NA                               0x00000000 // No access for any app
#define ACC_APP_APP01                            0x00000001 // Access for app "APP_APP01"
#define ACC_APP_APP02                            0x00000002 // Access for app "APP_APP02"

// Application enums
typedef enum
{
    APP_APP01,                                               // APP_APP01
    APP_APP02,                                               // APP_APP02
    APP_MAX,                                                 // App count in project
    APP_NA = -1                                              // Undefined app
} EAppId;

#endif
