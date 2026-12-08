//**************************************************************************************************
//! @crc        3108872349
//! @file       App_CanSigRec.h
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

#ifndef __APP_CAN_SIG_REC_H__
#define __APP_CAN_SIG_REC_H__

#include <ItfCoreCanSigRec.h>
#include <App_DefEnu.h>

typedef enum
{
    eCSR_Test_1                                             //!< eCSR_Test_1
} ECanSigRecMsg;

typedef struct
{
    const TCanSigRecRoot *cptRoot;                          //!< [POI] Root connection
    TBoolean boSignal;                                      //!< [[-]] new signal 
} TCanSigRecTest_1;

extern TCanSigRecTest_1 gCsr_tTest_1;

typedef struct
{
    TUint8 u8Signal;                                        //!< [[-]] new signal 
} TCanSigRecOldValTest_1;

typedef struct
{
    TCanSigRecInf     tCsrInfo_boSignal;
    TCanSigRecRng_u8  tCsrRng_boSignal;
} TCanSigRecVal_Test_1;

#endif // __APP_CAN_SIG_REC_H__ 

