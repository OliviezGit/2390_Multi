//**************************************************************************************************
//! @crc        3085032687
//! @file       Cfg_PtcUds.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Pattern    3.0.2.0
//! @Subpattern 0.0.4
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-06 18:44:46   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreEcu.h>
#include <ItfPtcUds.h>

// GLOBAL VARIABLES ================================================================================
//Software Module Name: SWMain
TPtcUds gPtc_tUdsPtcUdsCfg = 
{
    "PtcUds",                                               //achName                - UDS Display-Information-String
    TRUE,                                                   //boUdsActiv             - UDS Protocol active
    UDS_FIX_REQ,                                            //eUdsReqestMode         - UDS Request Mode setting
    CBUS0_HWBUF_SND0,                                       //u8UdsSndSwBufNo        - CAN send buffer Position connection link [DEF: SW-BUF]
    CBUS0_HWBUF_RCV0,                                       //u8UdsRcvHwBufNo        - CAN receive buffer Position connection link [DEF: HW-BUF]
    TRUE,                                                   //boUdsCanExt            - Extended CAN ID
    0x18DA,                                                 //u16UdsPhyStartAdr      - Phys. Start Address
    0xF4,                                                   //u8UdsPhyTaAdr          - Phys. Target Address
    0x11,                                                   //u8UdsPhySaAdr          - Phys. Source Address 
    0x22,                                                   //u8UdsPhyRaAdr          - Phys. Remote Address
    0x18DB,                                                 //u16UdsFuncStartAdr     - Func. Start Address 
    0xF4,                                                   //u8UdsFuncTaAdr         - Func. Target Address
    0x33,                                                   //u8UdsFuncSaAdr         - Func. Source Address
    0x22,                                                   //u8UdsFuncRaAdr         - Func. Remote Address
    DATA_MOTOROLA,                                          //u8UdsDatIdForm         - Read/Write Data Identifier
    DATA_MOTOROLA,                                          //u8UdsDatValForm        - Read/Write Data Values
    DATA_MOTOROLA,                                          //u8UdsSevValForm        - Other Service Values
    2,                                                      //u8UdsVersion           - UDS Version Setting
    DATA_INTEL,                                             //eDtcFormat             - UDS DTC Format
    256,                                                    //u16BufInLen            - UDS Request Message Maximum Length
    256,                                                    //u16BufOutLen           - UDS Response Message Maximum Length
    0xCC,                                                   //u8UdsFillByte          - CAN fill byte
    // Security level mapping
    {//mapping from uds security level to match access level
        { 0, ACC_CUSTOMER },                                //u8UdsSecurityLevel[0],u8UdsMappedAccessLevel[0]
        { 0, ACC_DEALER },                                  //u8UdsSecurityLevel[1],u8UdsMappedAccessLevel[1]
        { 0, ACC_PRODUCTION },                              //u8UdsSecurityLevel[2],u8UdsMappedAccessLevel[2]
        { 0, ACC_SERVICE },                                 //u8UdsSecurityLevel[3],u8UdsMappedAccessLevel[3]
        { 0, ACC_OEM },                                     //u8UdsSecurityLevel[4],u8UdsMappedAccessLevel[4]
        { 0, ACC_INTEGRATOR },                              //u8UdsSecurityLevel[5],u8UdsMappedAccessLevel[5]
        { 0, ACC_ENGINEERING },                             //u8UdsSecurityLevel[6],u8UdsMappedAccessLevel[6]
        { 0, ACC_DEVELOPMENT }                              //u8UdsSecurityLevel[7],u8UdsMappedAccessLevel[7]
    },
    // Error [0-0]
    { // TErrCfgFea
        { //ErrTag[0] - UDS protocol error [DM_COM_PTC_UDS]
            55,                                             //u32ErrNum              - [num] Error Number
            FMI_31_CONDITION_EXISTS,                        //u8ErrMode              - [enu] Failure Mode Indicator
            FMIEX_NONE,                                     //u8ErrModeExt           - [def] Extended Failure Mode Indicator
            ACC_ALL_CL1,                                    //u16ErrAccLevel         - [def] Failure Access Level
            ERR_TYPE_ERROR,                                 //u8ErrType              - [enu] Error Type
            ERR_CAT0_NOT,                                   //u8ErrCat               - [enu] Error Category ( Lamp Type )
            ERR_STORE_ALL,                                  //u8ErrStore             - [enu] Error Store Behavior
            EG_NONE,                                        //u8ExcludeGroup         - [def] Error Exclude Group
            SC_NONE,                                        //u8SetCond              - [def] Set Condition - allows to activate an error detection
            0,                                              //u32TimeDetect          - [ms]  Error Detection ( Debounce ) Time
            FALSE,                                          //boDetectDboAfterSc     - [boo] Start debounce timer after a valid set condition
            RC_NONE,                                        //u8ReleaCond            - [def] Release Condition - allows an error to be released ( removed )
            0,                                              //u32TimeReset           - [ms]  Error Release ( Debounce ) Time
            FALSE,                                          //boResetDboAfterRc      - [boo] Start debounce timer after a valid release condition 
            RM_NONE,                                        //u8RestrictMode         - [def] Restricted Mode
            INF_NONE,                                       //u8InfoVarIdx           - [num] Array Index of Error Information Page
            TRUE,                                           //boCustList             - [boo] Memorized in a Customer List
            DIS_NONE                                        //u8DisplayOutput        - [def] Display Output ( Error Output Interface )
        }
    }
};
