//**************************************************************************************************
//! @crc        2516784702
//! @file       App_Db.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:10:43   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef __APP_DB_H__
#define __APP_DB_H__

#include <ItfTypes.h>
#include <ItfCoreDb.h>

#include <App_DefEnu.h>

//RAM interface ----------------------------------------------------------------------------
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

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 au8NewVariable[7];                                //!< [[custom]] 
    TInt8 i8NewVariable_1;                                   //!< [[custom]] 
    TBit2 bi2NewVariable_2;                                  //!< [[custom]] 
    TBit2 bi2NewVariable_3;                                  //!< [[custom]] 
    EEEnum02 eNewVariable_4;                                 //!< [[custom]] 
    TUint8 u8NewVariable_5;                                  //!< [[custom]] 
}TDbNvParamGeneral_1_1;

// constant values -------------------------------------------------------------------------------

typedef struct
{
    TDbVarInf  tInf_NewVariable;
    TUint8 au8Rng_NewVariable[2];
    TUint8 u8Def_NewVariable;
    TDbVarInf  tInf_NewVariable_1;
    TUint8 au8Rng_NewVariable_1[2];
    TUint8 u8Def_NewVariable_1;
    TDbVarInf  tInf_NewVariable_2;
    TUint8 au8Rng_NewVariable_2[2];
    TUint8 u8Def_NewVariable_2;
    TDbVarInf  tInf_NewVariable_3;
    TUint8 au8Rng_NewVariable_3[2];
    TUint8 u8Def_NewVariable_3;
    TDbVarInf  tInf_NewVariable_4;
    EEEnum01 aeRng_NewVariable_4[2];
    EEEnum01 eDef_NewVariable_4;
    TDbVarInf  tInf_NewVariable_5;
    TFloat32 aaf32Rng_NewVariable_5[8][2];
    TFloat32 af32Def_NewVariable_5[8];
}TDbSetNvParamGeneral_1;

typedef struct
{
    TDbVarInf  tInf_NewVariable;
    TUint8 aau8Rng_NewVariable[7][2];
    TUint8 au8Def_NewVariable[7];
    TDbVarInf  tInf_NewVariable_1;
    TInt8 ai8Rng_NewVariable_1[2];
    TInt8 i8Def_NewVariable_1;
    TDbVarInf  tInf_NewVariable_2;
    TBit2 abi2Rng_NewVariable_2[2];
    TBit2 bi2Def_NewVariable_2;
    TDbVarInf  tInf_NewVariable_3;
    TBit2 abi2Rng_NewVariable_3[2];
    TBit2 bi2Def_NewVariable_3;
    TDbVarInf  tInf_NewVariable_4;
    EEEnum02 aeRng_NewVariable_4[2];
    EEEnum02 eDef_NewVariable_4;
    TDbVarInf  tInf_NewVariable_5;
    TUint8 au8Rng_NewVariable_5[2];
    TUint8 u8Def_NewVariable_5;
}TDbSetNvParamGeneral_1_1;

//extern List Access ----------------------------------------------------------------------------
extern TDbNvParamGeneral_1 gDb_tNvParamGeneral_1;
extern TDbNvParamGeneral_1_1 gDb_tNvParamGeneral_1_1;

#endif // __APP_DB_H__
