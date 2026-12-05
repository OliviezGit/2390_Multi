//**************************************************************************************************
//! @crc        167211080
//! @file       App_Db.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:31:50   HYDAC/HCP-CC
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
    TUint32 u32CrcLastIntFlashParamStored;                   //!< [[-]] Last applied DST CRC32
    TUint32 u32RevisionLastIntFlashParamStored;              //!< [[-]] Last applied DST revision
    TUint8 au8DST_Arquus_Pn[16];                             //!< [[PN]] DataSet PartNumber (Set by dst hex file at download)
    EEEnum02 eNewVariable_4;                                 //!< [[custom]] 
    TUint8 u8NewVariable_5;                                  //!< [[custom]] 
}TDbNvParamGeneral_1_1;

typedef struct
{
    TDbListRoot tListRoot;
    TBoolean boDatasetValid;                                 //!< [[-]] Local dataset validity
    TUint32 u32DatasetVersion;                               //!< [[-]] Local dataset revision
    TUint8 au8DatasetPairSHA256_1[16];                       //!< [[-]] Dataset pair SHA256 bytes 0-15
    TUint8 au8DatasetPairSHA256_2[16];                       //!< [[-]] Dataset pair SHA256 bytes 16-31
    TUint8 u8DatasetLifecycleRequest;                        //!< [[-]] Annonce App01: 0=NONE 1=SHUTDOWN 2=WARM
    TUint8 u8DatasetLifecycleAck;                            //!< [[-]] Acquit App01 annonce App02 (0..1)
}TDbRamSharedParameters;

typedef struct
{
    TDbListRoot tListRoot;
    TBoolean boDatasetValid;                                 //!< [[-]] Local dataset validity
    TInt32 i32DatasetVersion;                                //!< [[-]] Local dataset revision
    TUint8 u8DatasetPairSHA256_1;                            //!< [[-]] Dataset pair SHA256 bytes 0-15
    TUint8 u8DatasetPairSHA256_2;                            //!< [[-]] Dataset pair SHA256 bytes 16-31
    TUint8 u8DatasetStatus;                                  //!< [[-]] Etat bloc App02 (EDatasetStatus)
    TUint8 u8DatasetSyncState;                               //!< [[-]] Etat synchro paire (EDatasetSyncState)
    TUint8 u8DatasetLifecycleRequest;                        //!< [[-]] Annonce App02: 0=NONE 1=SHUTDOWN
    TUint8 u8DatasetLifecycleAck;                            //!< [[-]] Acquit App02 annonce App01 (0..2)
}TDbRamDatasetStatusApp02;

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
    TDbVarInf  tInf_CrcLastIntFlashParamStored;
    TUint32 au32Rng_CrcLastIntFlashParamStored[2];
    TUint32 u32Def_CrcLastIntFlashParamStored;
    TDbVarInf  tInf_RevisionLastIntFlashParamStored;
    TUint32 au32Rng_RevisionLastIntFlashParamStored[2];
    TUint32 u32Def_RevisionLastIntFlashParamStored;
    TDbVarInf  tInf_DST_Arquus_Pn;
    TUint8 aau8Rng_DST_Arquus_Pn[16][2];
    TUint8 au8Def_DST_Arquus_Pn[16];
    TDbVarInf  tInf_NewVariable_4;
    EEEnum02 aeRng_NewVariable_4[2];
    EEEnum02 eDef_NewVariable_4;
    TDbVarInf  tInf_NewVariable_5;
    TUint8 au8Rng_NewVariable_5[2];
    TUint8 u8Def_NewVariable_5;
}TDbSetNvParamGeneral_1_1;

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
    TDbVarInf  tInf_DatasetLifecycleRequest;
    TUint8 au8Rng_DatasetLifecycleRequest[2];
    TUint8 u8Def_DatasetLifecycleRequest;
    TDbVarInf  tInf_DatasetLifecycleAck;
    TUint8 au8Rng_DatasetLifecycleAck[2];
    TUint8 u8Def_DatasetLifecycleAck;
}TDbSetRamSharedParameters;

typedef struct
{
    TDbVarInf  tInf_DatasetValid;
    TBoolean aboRng_DatasetValid[2];
    TBoolean boDef_DatasetValid;
    TDbVarInf  tInf_DatasetVersion;
    TInt32 ai32Rng_DatasetVersion[2];
    TInt32 i32Def_DatasetVersion;
    TDbVarInf  tInf_DatasetPairSHA256_1;
    TUint8 au8Rng_DatasetPairSHA256_1[2];
    TUint8 u8Def_DatasetPairSHA256_1;
    TDbVarInf  tInf_DatasetPairSHA256_2;
    TUint8 au8Rng_DatasetPairSHA256_2[2];
    TUint8 u8Def_DatasetPairSHA256_2;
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

//extern List Access ----------------------------------------------------------------------------
extern TDbNvParamGeneral_1 gDb_tNvParamGeneral_1;
extern TDbNvParamGeneral_1_1 gDb_tNvParamGeneral_1_1;
extern TDbRamSharedParameters gDb_tRamSharedParameters;
extern TDbRamDatasetStatusApp02 gDb_tRamDatasetStatusApp02;

#endif // __APP_DB_H__
