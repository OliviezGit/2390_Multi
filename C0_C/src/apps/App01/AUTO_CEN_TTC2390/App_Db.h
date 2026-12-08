//**************************************************************************************************
//! @crc        3835917097
//! @file       App_Db.h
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
    TUint32 u32CrcLastIntFlashParamStored;                   //!< [[-]] Last applied DST CRC32
    TUint32 u32RevisionLastIntFlashParamStored;              //!< [[-]] Last applied DST revision
    TUint8 au8NewVariable[7];                                //!< [[custom]] 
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
    TInt16 i16RetValReadParameters;                          //!< [[-]] Return value of the function eReadParametersIntFlash
    TUint16 u16IndexParamValueInvalid;                       //!< [[-]] Index (from Excel table) of the first parameter whose buffer val
    TBoolean boIntFlashParamCopied;                          //!< [[-]] Dataset parameters copied to RAM
    TBoolean boIoDdiBrblExists;                              //!< [[-]] BRBL successfully validated
    TInt16 i16RetValSwitchToBootloader;                      //!< [[-]] Bootloader switch request return value
    TBoolean boUdsBrblReady;                                 //!< [[-]] BRBL keys and UDS callbacks initialized
    TInt16 i16RetValBrblValidate;                            //!< [[-]] Return value of BRBL validation
    TInt16 i16RetValBrblKeyRead;                             //!< [[-]] Return value of BRBL secret key loading
    TInt16 i16RetValUdsCallbacks;                            //!< [[-]] Return value of UDS callback registration
    TUint8 u8CurrentLevelAccess;                             //!< [[-]] Current unlocked UDS security level
    TInt16 i16RetValPtcUdsConfigureBootloaderSwitch;         //!< [[-]] Bootloader switch configuration result
    TUint8 u8CurrentDiagSession;                             //!< [[-]] Current active UDS diagnostic session
}TDbRamReturnValues;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 au8TTC_ECU_ProdCode[31];                          //!< [[-]] ECU manufacturer production code
    TUint8 au8TTC_ECU_Serial_Number[31];                     //!< [[-]] ECU manufacturer serial number
    TUint8 au8TTC_ECU_BootLoaderDateVersion[16];             //!< [[-]] ECU bootloader date and version
    TUint8 au8Ecu_Mnemonic[16];                              //!< [[-]] ECU mnemonic read from BRBL
    TUint8 au8Ecu_Hardware_PN[16];                           //!< [[-]] ECU hardware part number from BRBL
    TUint8 au8Ecu_BL_PN[16];                                 //!< [[-]] Bootloader part number from BRBL
    TUint8 au8Ecu_Brbl_PN[16];                               //!< [[-]] BRBL configuration part number
    TUint8 au8APDB_ApplicationDateVersion[16];               //!< [[-]] APDB application date and version
    TUint8 au8Ecu_MSW_PN[16];                                //!< [[-]] Main software part number
    TUint16 u16UdsResponseCodeReadDIDHard;                   //!< [[-]] Hardware DID read response code
    TUint16 u16UdsResponseCodeReadDIDBL;                     //!< [[-]] Bootloader DID read response code
    TUint16 u16UdsResponseCodeReadDIDBRBL;                   //!< [[-]] BRBL DID read response code
    TUint16 u16DataLenHardware;                              //!< [[-]] Hardware identification data length
    TUint16 u16DataLenBL;                                    //!< [[-]] Bootloader identification data length
    TUint16 u16DataLenBRBL;                                  //!< [[-]] BRBL identification data length
}TDbRam_ReleaseInfo;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 au8EcuTrapInfo[20];                               //!< [[-]] Last ECU trap information DID 0xFD10
}TDbRamEcuDiagnostic;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 u8LifeByteAppTestStart;                           //!< [[-]] LifeByteApp1TestStart
    TUint8 u8LifeByteAppFixInit;                             //!< [[-]] LifeByteApp1FixInit
    TUint8 u8LifeByteAppSafetyInit;                          //!< [[-]] LifeByteApp1SafetyInit
    TUint8 u8LifeByteAppPreStart;                            //!< [[-]] LifeByteApp1PreStart
    TUint8 u8LifeByteAppStartUp;                             //!< [[-]] LifeByteApp1StartUp
    TUint8 u8LifeByteSetAppVersion;                          //!< [[-]] LifeByteSetApp1Version
    TUint8 u8LifeByteGetVersionInfo;                         //!< [[-]] LifeByteGetVersionInfoApp1
    TUint8 u8LifeByteAppInit;                                //!< [[-]] LifeByteApp1Init
    TUint8 u8LifeByteAppRun;                                 //!< [[-]] LifeByteApp1Run
    TUint8 u8LifeByteAppShutDown;                            //!< [[-]] LifeByteApp1ShutDown
    TUint8 u8LifeByteAppTestEnd;                             //!< [[-]] LifeByteApp1TestEnd
}TDbRamGeneralApp1_1;

typedef struct
{
    TDbListRoot tListRoot;
    TUint8 u8NewVariable;                                    //!< [[custom]] 
    TUint8 u8NewVariable_1;                                  //!< [[custom]] 
    TUint8 u8NewVariable_2;                                  //!< [[custom]] 
    TUint8 u8NewVariable_3;                                  //!< [[custom]] 
    TUint8 u8NewVariable_4;                                  //!< [[custom]] 
}TDbRamGeneralApp1_2;

// constant values -------------------------------------------------------------------------------

typedef struct
{
    TDbVarInf  tInf_CrcLastIntFlashParamStored;
    TUint32 au32Rng_CrcLastIntFlashParamStored[2];
    TUint32 u32Def_CrcLastIntFlashParamStored;
    TDbVarInf  tInf_RevisionLastIntFlashParamStored;
    TUint32 au32Rng_RevisionLastIntFlashParamStored[2];
    TUint32 u32Def_RevisionLastIntFlashParamStored;
    TDbVarInf  tInf_DST_Arquus_Pn;
    TUint8 aau8Rng_DST_Arquus_Pn[16][2];
    TUint8 au8Def_DST_Arquus_Pn[16];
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
    TDbVarInf  tInf_CrcLastIntFlashParamStored;
    TUint32 au32Rng_CrcLastIntFlashParamStored[2];
    TUint32 u32Def_CrcLastIntFlashParamStored;
    TDbVarInf  tInf_RevisionLastIntFlashParamStored;
    TUint32 au32Rng_RevisionLastIntFlashParamStored[2];
    TUint32 u32Def_RevisionLastIntFlashParamStored;
    TDbVarInf  tInf_NewVariable;
    TUint8 aau8Rng_NewVariable[7][2];
    TUint8 au8Def_NewVariable[7];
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
    TDbVarInf  tInf_RetValReadParameters;
    TInt16 ai16Rng_RetValReadParameters[2];
    TInt16 i16Def_RetValReadParameters;
    TDbVarInf  tInf_IndexParamValueInvalid;
    TUint16 au16Rng_IndexParamValueInvalid[2];
    TUint16 u16Def_IndexParamValueInvalid;
    TDbVarInf  tInf_IntFlashParamCopied;
    TBoolean aboRng_IntFlashParamCopied[2];
    TBoolean boDef_IntFlashParamCopied;
    TDbVarInf  tInf_IoDdiBrblExists;
    TBoolean aboRng_IoDdiBrblExists[2];
    TBoolean boDef_IoDdiBrblExists;
    TDbVarInf  tInf_RetValSwitchToBootloader;
    TInt16 ai16Rng_RetValSwitchToBootloader[2];
    TInt16 i16Def_RetValSwitchToBootloader;
    TDbVarInf  tInf_UdsBrblReady;
    TBoolean aboRng_UdsBrblReady[2];
    TBoolean boDef_UdsBrblReady;
    TDbVarInf  tInf_RetValBrblValidate;
    TInt16 ai16Rng_RetValBrblValidate[2];
    TInt16 i16Def_RetValBrblValidate;
    TDbVarInf  tInf_RetValBrblKeyRead;
    TInt16 ai16Rng_RetValBrblKeyRead[2];
    TInt16 i16Def_RetValBrblKeyRead;
    TDbVarInf  tInf_RetValUdsCallbacks;
    TInt16 ai16Rng_RetValUdsCallbacks[2];
    TInt16 i16Def_RetValUdsCallbacks;
    TDbVarInf  tInf_CurrentLevelAccess;
    TUint8 au8Rng_CurrentLevelAccess[2];
    TUint8 u8Def_CurrentLevelAccess;
    TDbVarInf  tInf_RetValPtcUdsConfigureBootloaderSwitch;
    TInt16 ai16Rng_RetValPtcUdsConfigureBootloaderSwitch[2];
    TInt16 i16Def_RetValPtcUdsConfigureBootloaderSwitch;
    TDbVarInf  tInf_CurrentDiagSession;
    TUint8 au8Rng_CurrentDiagSession[2];
    TUint8 u8Def_CurrentDiagSession;
}TDbSetRamReturnValues;

typedef struct
{
    TDbVarInf  tInf_TTC_ECU_ProdCode;
    TUint8 aau8Rng_TTC_ECU_ProdCode[31][2];
    TUint8 au8Def_TTC_ECU_ProdCode[31];
    TDbVarInf  tInf_TTC_ECU_Serial_Number;
    TUint8 aau8Rng_TTC_ECU_Serial_Number[31][2];
    TUint8 au8Def_TTC_ECU_Serial_Number[31];
    TDbVarInf  tInf_TTC_ECU_BootLoaderDateVersion;
    TUint8 aau8Rng_TTC_ECU_BootLoaderDateVersion[16][2];
    TUint8 au8Def_TTC_ECU_BootLoaderDateVersion[16];
    TDbVarInf  tInf_Ecu_Mnemonic;
    TUint8 aau8Rng_Ecu_Mnemonic[16][2];
    TUint8 au8Def_Ecu_Mnemonic[16];
    TDbVarInf  tInf_Ecu_Hardware_PN;
    TUint8 aau8Rng_Ecu_Hardware_PN[16][2];
    TUint8 au8Def_Ecu_Hardware_PN[16];
    TDbVarInf  tInf_Ecu_BL_PN;
    TUint8 aau8Rng_Ecu_BL_PN[16][2];
    TUint8 au8Def_Ecu_BL_PN[16];
    TDbVarInf  tInf_Ecu_Brbl_PN;
    TUint8 aau8Rng_Ecu_Brbl_PN[16][2];
    TUint8 au8Def_Ecu_Brbl_PN[16];
    TDbVarInf  tInf_APDB_ApplicationDateVersion;
    TUint8 aau8Rng_APDB_ApplicationDateVersion[16][2];
    TUint8 au8Def_APDB_ApplicationDateVersion[16];
    TDbVarInf  tInf_Ecu_MSW_PN;
    TUint8 aau8Rng_Ecu_MSW_PN[16][2];
    TUint8 au8Def_Ecu_MSW_PN[16];
    TDbVarInf  tInf_UdsResponseCodeReadDIDHard;
    TUint16 au16Rng_UdsResponseCodeReadDIDHard[2];
    TUint16 u16Def_UdsResponseCodeReadDIDHard;
    TDbVarInf  tInf_UdsResponseCodeReadDIDBL;
    TUint16 au16Rng_UdsResponseCodeReadDIDBL[2];
    TUint16 u16Def_UdsResponseCodeReadDIDBL;
    TDbVarInf  tInf_UdsResponseCodeReadDIDBRBL;
    TUint16 au16Rng_UdsResponseCodeReadDIDBRBL[2];
    TUint16 u16Def_UdsResponseCodeReadDIDBRBL;
    TDbVarInf  tInf_DataLenHardware;
    TUint16 au16Rng_DataLenHardware[2];
    TUint16 u16Def_DataLenHardware;
    TDbVarInf  tInf_DataLenBL;
    TUint16 au16Rng_DataLenBL[2];
    TUint16 u16Def_DataLenBL;
    TDbVarInf  tInf_DataLenBRBL;
    TUint16 au16Rng_DataLenBRBL[2];
    TUint16 u16Def_DataLenBRBL;
}TDbSetRam_ReleaseInfo;

typedef struct
{
    TDbVarInf  tInf_EcuTrapInfo;
    TUint8 aau8Rng_EcuTrapInfo[20][2];
    TUint8 au8Def_EcuTrapInfo[20];
}TDbSetRamEcuDiagnostic;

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
}TDbSetRamGeneralApp1_1;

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
    TUint8 au8Rng_NewVariable_4[2];
    TUint8 u8Def_NewVariable_4;
}TDbSetRamGeneralApp1_2;

//extern List Access ----------------------------------------------------------------------------
extern TDbNvParamGeneral_1 gDb_tNvParamGeneral_1;
extern TDbNvParamGeneral_1_1 gDb_tNvParamGeneral_1_1;
extern TDbRamSharedParameters gDb_tRamSharedParameters;
extern TDbRamReturnValues gDb_tRamReturnValues;
extern TDbRam_ReleaseInfo gDb_tRam_ReleaseInfo;
extern TDbRamEcuDiagnostic gDb_tRamEcuDiagnostic;
extern TDbRamGeneralApp1_1 gDb_tRamGeneralApp1_1;
extern TDbRamGeneralApp1_2 gDb_tRamGeneralApp1_2;

#endif // __APP_DB_H__
