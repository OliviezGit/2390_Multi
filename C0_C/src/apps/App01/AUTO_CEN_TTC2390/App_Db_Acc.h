//**************************************************************************************************
//! @crc        2960661120
//! @file       App_Db_Acc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-07 13:41:12   HYDAC/HCP-CC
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

//extern List Access ----------------------------------------------------------------------------

extern TDbNvParamGeneral_2 gDbSync_tNvParamGeneral_2;
extern TDbNvParamGeneral_2_2 gDbSync_tNvParamGeneral_2_2;
extern TDbRamDatasetStatusApp02 gDbSync_tRamDatasetStatusApp02;

#endif
