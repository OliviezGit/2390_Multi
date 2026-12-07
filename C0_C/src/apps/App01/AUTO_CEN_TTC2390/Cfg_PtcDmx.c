//**************************************************************************************************
//! @crc        2664926833
//! @file       Cfg_PtcDmx.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Pattern    2.3.5.0
//! @Subpattern 0.0.4
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-07 15:41:08   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfPtcDmx.h>
#include <ItfBloCBuf.h>
#include <Cfg_CBuf.h>

// GLOBAL VARIABLES ================================================================================
//Software Module Name: SWMain
TPtcDmx gPtc_tDmxPtcDmxCfg = 
{
    "PtcDmx",                                               //achName                - DMx Display-Information-String
    TRUE,                                                   //boDmxActiv             - DMx Protocol active
    CBUS0_HWBUF_SND0,                                       //u8DmxSndHwBufNo        - DMx CAN send buffer position connection link
    CBUS0_HWBUF_RCV0,                                       //u8DmxRcvHwBufNo        - DMx CAN receive buffer position connection link [DEF: HW-BUF]
    0x18,                                                   //u8DmxPrioRevPage       - DMx priority & Rev & Page  
    0x1C,                                                   //u8DmxPrioRevPageTp     - DMx priority & Rev & Page  for Transport Layer(CM)
    0xFE,                                                   //u8DmxPf                - DMx PDU Format          
    0x11,                                                   //u8DmxSa                - DMx Source Address
    0x20,                                                   //u8DmxDa                - DMx Destination Address
    DM_DTC_VER4,                                            //u8DmxDtcVersion        - DMx DTC Mapping Version
    100,                                                    //u16DmxTimeout          - DM14-DM16 Memory Access Timeout ms
    DATA_MOTOROLA,                                          //eDmxEndian             - DM14-DM16 Endian Format
    // atSpnMap - SPN Mapping
    { 
        { 0, 0, 0, 0 },                                     //u32Span[0], u8ListIdx[0], u8VarIdx[0], u8VarArrIdx[0] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[1], u8ListIdx[1], u8VarIdx[1], u8VarArrIdx[1] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[2], u8ListIdx[2], u8VarIdx[2], u8VarArrIdx[2] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[3], u8ListIdx[3], u8VarIdx[3], u8VarArrIdx[3] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[4], u8ListIdx[4], u8VarIdx[4], u8VarArrIdx[4] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[5], u8ListIdx[5], u8VarIdx[5], u8VarArrIdx[5] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[6], u8ListIdx[6], u8VarIdx[6], u8VarArrIdx[6] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[7], u8ListIdx[7], u8VarIdx[7], u8VarArrIdx[7] - SPN to DB-List mapping
        { 0, 0, 0, 0 },                                     //u32Span[8], u8ListIdx[8], u8VarIdx[8], u8VarArrIdx[8] - SPN to DB-List mapping
        { 0, 0, 0, 0 }                                      //u32Span[9], u8ListIdx[9], u8VarIdx[9], u8VarArrIdx[9] - SPN to DB-List mapping
    },
    // Error [0-0]  
    { // TErrCfgFea
        { //ErrTag[0] - DMx protocol error [DM_PTC_DMX_OVERFLOW]
            54,                                             //u32ErrNum              - [num] Error Number
            FMI_31_CONDITION_EXISTS,                        //u8ErrMode              - [enu] Failure Mode Indicator
            FMIEX_NONE,                                     //u8ErrModeExt           - [def] Extended Failure Mode Indicator
            ACC_ALL_CL1,                                    //u16ErrAccLevel         - [def] Failure Access Level
            ERR_TYPE_ERROR,                                 //u8ErrType              - [enu] Error Type
            ERR_CAT3_AMB,                                   //u8ErrCat               - [enu] Error Category ( Lamp Type )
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
