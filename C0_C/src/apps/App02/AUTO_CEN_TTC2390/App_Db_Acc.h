//**************************************************************************************************
//! @crc        2043017878
//! @file       App_Db_Acc.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-06 18:44:46   HYDAC/HCP-CC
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
    TUint32 u32RevisionLastIntFlashParamStored;              //!< [[-]] Last applied DST revision
    TUint8 au8DST_Arquus_Pn[16];                             //!< [[PN]] DataSet PartNumber (Set by dst hex file at download)
    TUint8 u8NewVariable_1;                                  //!< [[custom]] 
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
    TUint8 u8NewVariable_3;                                  //!< [[custom]] 
    EEEnum01 eNewVariable_4;                                 //!< [[custom]] 
    TFloat32 af32NewVariable_5[8];                           //!< [[custom]] 
}TDbNvParamGeneral_1;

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

//extern List Access ----------------------------------------------------------------------------

extern TDbNvParamGeneral_1 gDbSync_tNvParamGeneral_1;
extern TDbRamSharedParameters gDbSync_tRamSharedParameters;

#endif
