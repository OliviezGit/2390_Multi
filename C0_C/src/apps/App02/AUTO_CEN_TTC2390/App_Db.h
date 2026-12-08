//**************************************************************************************************
//! @crc        2418430980
//! @file       App_Db.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 21:12:59   HYDAC/HCP-CC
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
    TUint32 u32CrcLastIntFlashParamStored;                   //!< [[-]] Last applied DST CRC32
    TUint32 u32RevisionLastIntFlashParamStored;              //!< [[custom]] Last applied DST revision
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
    TUint8 u8NewVariable_3;                                  //!< [[custom]] 
    TUint8 u8NewVariable_4;                                  //!< [[custom]] 
    TUint8 u8NewVariable_5;                                  //!< [[custom]] 
    TUint8 u8NewVariable_6;                                  //!< [[custom]] 
}TDbNvParamGeneral_2;

typedef struct
{
    TDbListRoot tListRoot;
    TUint32 u32CrcLastIntFlashParamStored;                   //!< [[-]] Last applied DST CRC32
    TUint32 u32RevisionLastIntFlashParamStored;              //!< [[-]] Last applied DST revision
    TUint8 u8NewVariable;                                    //!< [[custom]] 
    TUint8 u8NewVariable_1;                                  //!< [[custom]] 
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
    TUint8 u8NewVariable_3;                                  //!< [[custom]] 
    EEEnum01 eNewVariable_4;                                 //!< [[custom]] 
    TBit2 bi2NewVariable_5;                                  //!< [[custom]] 
    TUint8 u8NewVariable_6;                                  //!< [[custom]] 
    EEEnum02 eNewVariable_7;                                 //!< [[custom]] 
}TDbNvParamGeneral_2_2;

typedef struct
{
    TDbListRoot tListRoot;
    TBoolean boDatasetValid;                                 //!< [[-]] Local dataset validity
    TUint32 u32DatasetVersion;                               //!< [[-]] Local dataset revision
    TUint8 au8DatasetPairSHA256_1[16];                       //!< [[-]] Dataset pair SHA256 bytes 0-15
    TUint8 au8DatasetPairSHA256_2[16];                       //!< [[-]] Dataset pair SHA256 bytes 16-31
    TUint8 u8DatasetStatus;                                  //!< [[-]] Etat bloc App02 (EDatasetStatus)
    TUint8 u8DatasetSyncState;                               //!< [[-]] Etat synchro paire (EDatasetSyncState)
    TUint8 u8DatasetLifecycleRequest;                        //!< [[-]] Annonce App02: 0=NONE 1=SHUTDOWN
    TUint8 u8DatasetLifecycleAck;                            //!< [[-]] Acquit App02 annonce App01 (0..2)
}TDbRamDatasetStatusApp02;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 u8LifeByteAppTestStart;                           //!< [[-]] LifeByteApp2TestStart
    TUint8 u8LifeByteAppFixInit;                             //!< [[-]] LifeByteApp2FixInit
    TUint8 u8LifeByteAppSafetyInit;                          //!< [[-]] LifeByteApp2SafetyInit
    TUint8 u8LifeByteAppPreStart;                            //!< [[-]] LifeByteApp2PreStart
    TUint8 u8LifeByteAppStartUp;                             //!< [[-]] LifeByteApp2StartUp
    TUint8 u8LifeByteSetAppVersion;                          //!< [[-]] LifeByteSetApp2Version
    TUint8 u8LifeByteGetVersionInfo;                         //!< [[-]] LifeByteGetVersionInfoApp2
    TUint8 u8LifeByteAppInit;                                //!< [[-]] LifeByteApp2Init
    TUint8 u8LifeByteAppRun;                                 //!< [[-]] LifeByteApp2Run
    TUint8 u8LifeByteAppShutDown;                            //!< [[-]] LifeByteApp2ShutDown
    TUint8 u8LifeByteAppTestEnd;                             //!< [[-]] LifeByteApp2TestEnd
}TDbRamGeneralApp2_1;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 u8NewVariable;                                    //!< [[custom]] 
    TUint8 u8NewVariable_1;                                  //!< [[custom]] 
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
}TDbRamGeneralApp2_2;

// constant values -------------------------------------------------------------------------------

typedef struct
{
    TDbVarInf  tInf_CrcLastIntFlashParamStored;
    TUint32 au32Rng_CrcLastIntFlashParamStored[2];
    TUint32 u32Def_CrcLastIntFlashParamStored;
    TDbVarInf  tInf_RevisionLastIntFlashParamStored;
    TUint32 au32Rng_RevisionLastIntFlashParamStored[2];
    TUint32 u32Def_RevisionLastIntFlashParamStored;
    TDbVarInf  tInf_NewVariable_2;
    TUint8 au8Rng_NewVariable_2[2];
    TUint8 u8Def_NewVariable_2;
    TDbVarInf  tInf_NewVariable_3;
    TUint8 au8Rng_NewVariable_3[2];
    TUint8 u8Def_NewVariable_3;
    TDbVarInf  tInf_NewVariable_4;
    TUint8 au8Rng_NewVariable_4[2];
    TUint8 u8Def_NewVariable_4;
    TDbVarInf  tInf_NewVariable_5;
    TUint8 au8Rng_NewVariable_5[2];
    TUint8 u8Def_NewVariable_5;
    TDbVarInf  tInf_NewVariable_6;
    TUint8 au8Rng_NewVariable_6[2];
    TUint8 u8Def_NewVariable_6;
}TDbSetNvParamGeneral_2;

typedef struct
{
    TDbVarInf  tInf_CrcLastIntFlashParamStored;
    TUint32 au32Rng_CrcLastIntFlashParamStored[2];
    TUint32 u32Def_CrcLastIntFlashParamStored;
    TDbVarInf  tInf_RevisionLastIntFlashParamStored;
    TUint32 au32Rng_RevisionLastIntFlashParamStored[2];
    TUint32 u32Def_RevisionLastIntFlashParamStored;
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
    TBit2 abi2Rng_NewVariable_5[2];
    TBit2 bi2Def_NewVariable_5;
    TDbVarInf  tInf_NewVariable_6;
    TUint8 au8Rng_NewVariable_6[2];
    TUint8 u8Def_NewVariable_6;
    TDbVarInf  tInf_NewVariable_7;
    EEEnum02 aeRng_NewVariable_7[2];
    EEEnum02 eDef_NewVariable_7;
}TDbSetNvParamGeneral_2_2;

typedef struct
{
    TDbVarInf  tInf_DatasetValid;
    TBoolean aboRng_DatasetValid[2];
    TBoolean boDef_DatasetValid;
    TDbVarInf  tInf_DatasetVersion;
    TUint32 au32Rng_DatasetVersion[2];
    TUint32 u32Def_DatasetVersion;
    TDbVarInf  tInf_DatasetPairSHA256_1;
    TUint8 aau8Rng_DatasetPairSHA256_1[16][2];
    TUint8 au8Def_DatasetPairSHA256_1[16];
    TDbVarInf  tInf_DatasetPairSHA256_2;
    TUint8 aau8Rng_DatasetPairSHA256_2[16][2];
    TUint8 au8Def_DatasetPairSHA256_2[16];
    TDbVarInf  tInf_DatasetStatus;
    TUint8 au8Rng_DatasetStatus[2];
    TUint8 u8Def_DatasetStatus;
    TDbVarInf  tInf_DatasetSyncState;
    TUint8 au8Rng_DatasetSyncState[2];
    TUint8 u8Def_DatasetSyncState;
    TDbVarInf  tInf_DatasetLifecycleRequest;
    TUint8 au8Rng_DatasetLifecycleRequest[2];
    TUint8 u8Def_DatasetLifecycleRequest;
    TDbVarInf  tInf_DatasetLifecycleAck;
    TUint8 au8Rng_DatasetLifecycleAck[2];
    TUint8 u8Def_DatasetLifecycleAck;
}TDbSetRamDatasetStatusApp02;

typedef struct
{
    TDbVarInf  tInf_LifeByteAppTestStart;
    TUint8 au8Rng_LifeByteAppTestStart[2];
    TUint8 u8Def_LifeByteAppTestStart;
    TDbVarInf  tInf_LifeByteAppFixInit;
    TUint8 au8Rng_LifeByteAppFixInit[2];
    TUint8 u8Def_LifeByteAppFixInit;
    TDbVarInf  tInf_LifeByteAppSafetyInit;
    TUint8 au8Rng_LifeByteAppSafetyInit[2];
    TUint8 u8Def_LifeByteAppSafetyInit;
    TDbVarInf  tInf_LifeByteAppPreStart;
    TUint8 au8Rng_LifeByteAppPreStart[2];
    TUint8 u8Def_LifeByteAppPreStart;
    TDbVarInf  tInf_LifeByteAppStartUp;
    TUint8 au8Rng_LifeByteAppStartUp[2];
    TUint8 u8Def_LifeByteAppStartUp;
    TDbVarInf  tInf_LifeByteSetAppVersion;
    TUint8 au8Rng_LifeByteSetAppVersion[2];
    TUint8 u8Def_LifeByteSetAppVersion;
    TDbVarInf  tInf_LifeByteGetVersionInfo;
    TUint8 au8Rng_LifeByteGetVersionInfo[2];
    TUint8 u8Def_LifeByteGetVersionInfo;
    TDbVarInf  tInf_LifeByteAppInit;
    TUint8 au8Rng_LifeByteAppInit[2];
    TUint8 u8Def_LifeByteAppInit;
    TDbVarInf  tInf_LifeByteAppRun;
    TUint8 au8Rng_LifeByteAppRun[2];
    TUint8 u8Def_LifeByteAppRun;
    TDbVarInf  tInf_LifeByteAppShutDown;
    TUint8 au8Rng_LifeByteAppShutDown[2];
    TUint8 u8Def_LifeByteAppShutDown;
    TDbVarInf  tInf_LifeByteAppTestEnd;
    TUint8 au8Rng_LifeByteAppTestEnd[2];
    TUint8 u8Def_LifeByteAppTestEnd;
}TDbSetRamGeneralApp2_1;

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
}TDbSetRamGeneralApp2_2;

//extern List Access ----------------------------------------------------------------------------
extern TDbNvParamGeneral_2 gDb_tNvParamGeneral_2;
extern TDbNvParamGeneral_2_2 gDb_tNvParamGeneral_2_2;
extern TDbRamDatasetStatusApp02 gDb_tRamDatasetStatusApp02;
extern TDbRamGeneralApp2_1 gDb_tRamGeneralApp2_1;
extern TDbRamGeneralApp2_2 gDb_tRamGeneralApp2_2;

#endif // __APP_DB_H__
