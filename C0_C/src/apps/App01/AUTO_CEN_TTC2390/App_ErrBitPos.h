//**************************************************************************************************
//! @crc        2378241175
//! @file       App_ErrBitPos.h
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

#ifndef __APP_ERRBITPOS_H__
#define __APP_ERRBITPOS_H__


#define DM_APP01_DST_MISSING 0
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Dataset missing APP1 - SPN: 9000 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_MISSING 0
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset missing APP2 - SPN: 9008 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_SYNC_TIMEOUT 0
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Dataset synchronization timeout APP2 - SPN: 9016 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP01_TRAP_DETECTED 0
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Memory integrity trap APP1 - SPN: 9024 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_BRBL_INVALID 0
    //!< ErrBlockName: BrblUDSErr - Descr: BRBL missing or validation failed - SPN: 9032 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_APP01_DST_READ 1
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Dataset read error APP1 - SPN: 9001 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_READ 1
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset read error APP2 - SPN: 9009 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_SYNC_INVALID 1
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Dataset synchronization error APP2 - SPN: 9017 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_TRAP_DETECTED 1
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Memory integrity trap APP2 - SPN: 9025 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_BRBL_UDS_NOT_READY 1
    //!< ErrBlockName: BrblUDSErr - Descr: BRBL UDS security not ready - SPN: 9033 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_APP01_DST_CRC 2
    //!< ErrBlockName: DST_InvalidApp01Err - Descr:  Dataset CRC error APP1 - SPN: 9002 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_CRC 2
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset CRC error APP2 - SPN: 9010 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_SYNC_VERSION 2
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Dataset pair identity mismatch APP2 - SPN: 9018 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_ERR_02 2
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 2 - SPN: 9026 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_BRBL_UDS_CONFIG 2
    //!< ErrBlockName: BrblUDSErr - Descr: BRBL UDS configuration failed - SPN: 9034 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_APP01_DST_COMPAT 3
    //!< ErrBlockName: DST_InvalidApp01Err - Descr:  Dataset compatibility error APP1 - SPN: 9003 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_COMPAT 3
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset compatibility error APP2 - SPN: 9011 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_ERR_03 3
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Error bit 3 - SPN: 9019 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 3 - SPN: 9027 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: BrblUDSErr - Descr: Error bit 3 - SPN: 9035 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_APP01_DST_RANGE 4
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Dataset parameter range error APP1 - SPN: 9004 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_RANGE 4
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset parameter range error APP2 - SPN: 9012 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_ERR_04 4
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Error bit 4 - SPN: 9020 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 4 - SPN: 9028 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: BrblUDSErr - Descr: Error bit 4 - SPN: 9036 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_APP01_DST_STORE 5
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Dataset NvMem store error APP1 - SPN: 9005 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_APP02_DST_STORE 5
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Dataset NvMem store error APP2 - SPN: 9013 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
#define DM_ERR_05 5
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Error bit 5 - SPN: 9021 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 5 - SPN: 9029 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: BrblUDSErr - Descr: Error bit 5 - SPN: 9037 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_ERR_06 6
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Error bit 6 - SPN: 9006 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Error bit 6 - SPN: 9014 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Error bit 6 - SPN: 9022 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 6 - SPN: 9030 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: BrblUDSErr - Descr: Error bit 6 - SPN: 9038 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#define DM_ERR_07 7
    //!< ErrBlockName: DST_InvalidApp01Err - Descr: Error bit 7 - SPN: 9007 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: DST_Bank1_InvalidApp02Err - Descr: Error bit 7 - SPN: 9015 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: DST_Bank2_InvalidApp02Err - Descr: Error bit 7 - SPN: 9023 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: SYS_TrapApp01Err - Descr: Error bit 7 - SPN: 9031 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE
    //!< ErrBlockName: BrblUDSErr - Descr: Error bit 7 - SPN: 9039 - FMI: FMI_31_CONDITION_EXISTS - FMIExt: FMIEX_NONE


#endif // __APP_ERRBITPOS_H__

