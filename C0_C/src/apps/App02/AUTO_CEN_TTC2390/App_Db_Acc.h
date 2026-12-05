//**************************************************************************************************
//! @crc        490143209
//! @file       App_Db_Acc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 18:54:56   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef __APP_DB_ACC_H__
    #define __APP_DB_ACC_H__

#include <ItfTypes.h>
#include <ItfCoreDb.h>
#include <App_DefEnu.h>

//RAM interface ----------------------------------------------------------------------------

#include <App_DefEnu.h>
typedef struct
{
    TDbListRoot tListRoot;
    TUint8 u8NewVariable;                                    //!< [[custom]] 
    TUint8 u8NewVariable_1;                                  //!< [[custom]] 
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
    TUint8 u8NewVariable_3;                                  //!< [[custom]] 
    EEEnum01 eNewVariable_4;                                 //!< [[custom]] 
    TFloat32 af32NewVariable_5[8];                           //!< [[custom]] 
}TDbNvParamGeneral_1;

//extern List Access ----------------------------------------------------------------------------

extern TDbNvParamGeneral_1 gDbSync_tNvParamGeneral_1;

#endif
