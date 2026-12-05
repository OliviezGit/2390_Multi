//**************************************************************************************************
//! @crc        1474709187
//! @file       App_Db.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:31:50   HYDAC/HCP-CC
//**************************************************************************************************

#include <ItfCoreDb.h>
#include <App_Db.h>
#include <App_AppAcc.h>

//RAM for DB-List's-------------------------------------------------------------------------------

TDbNvParamGeneral_2 gDb_tNvParamGeneral_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{0,(TVoid*)&gDb_catList[0],{NULL,0},DB_STAMP}}, //!< tListRoot
    0U,                                                     //!< u32CrcLastIntFlashParamStored
    0U,                                                     //!< u32RevisionLastIntFlashParamStored
    21,                                                     //!< u8NewVariable_2
    21,                                                     //!< u8NewVariable_3
    21,                                                     //!< u8NewVariable_4
    21,                                                     //!< u8NewVariable_5
    21                                                      //!< u8NewVariable_6
};

TDbNvParamGeneral_2_2 gDb_tNvParamGeneral_2_2 =
{
    {DB_LIST_DFLT,{{{0,0,0,0,0,0},{0,0}},{0,FALSE,0,0,FALSE,FALSE,FALSE},{0,0,0,0,0,0}},{1,(TVoid*)&gDb_catList[1],{NULL,0},DB_STAMP}}, //!< tListRoot
    22,                                                     //!< u8NewVariable
    22,                                                     //!< u8NewVariable_1
    22,                                                     //!< u8NewVariable_2
    22,                                                     //!< u8NewVariable_3
    GE_EEnum01_3,                                           //!< eNewVariable_4
    BI2_ON,                                                 //!< bi2NewVariable_5
    22,                                                     //!< u8NewVariable_6
    GE_EEnum02_1                                            //!< eNewVariable_7
};

//List Set-Struct---------------------------------------------------------------------------------

const TDbSetNvParamGeneral_2 gDb_ctSetNvParamGeneral_2=
{
    {0xffff, 12, TUINT32, DB_VAR},                          //!< tInf_CrcLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_CrcLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_CrcLastIntFlashParamStored
    {0xffff, 13, TUINT32, DB_VAR},                          //!< tInf_RevisionLastIntFlashParamStored
    {U32_MIN, U32_MAX},                                     //!< au32Rng_RevisionLastIntFlashParamStored[2]
    0U,                                                     //!< u32Def_RevisionLastIntFlashParamStored
    {0xffff, 14, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    21,                                                     //!< u8Def_NewVariable_2
    {0xffff, 15, TUINT8, DB_VAR},                           //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    21,                                                     //!< u8Def_NewVariable_3
    {0xffff, 16, TUINT8, DB_VAR},                           //!< tInf_NewVariable_4
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_4[2]
    21,                                                     //!< u8Def_NewVariable_4
    {0xffff, 17, TUINT8, DB_VAR},                           //!< tInf_NewVariable_5
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_5[2]
    21,                                                     //!< u8Def_NewVariable_5
    {0xffff, 18, TUINT8, DB_VAR},                           //!< tInf_NewVariable_6
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_6[2]
    21                                                      //!< u8Def_NewVariable_6
};

const TDbSetNvParamGeneral_2_2 gDb_ctSetNvParamGeneral_2_2=
{
    {0xffff, 19, TUINT8, DB_VAR},                           //!< tInf_NewVariable
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable[2]
    22,                                                     //!< u8Def_NewVariable
    {0xffff, 20, TUINT8, DB_VAR},                           //!< tInf_NewVariable_1
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_1[2]
    22,                                                     //!< u8Def_NewVariable_1
    {0xffff, 21, TUINT8, DB_VAR},                           //!< tInf_NewVariable_2
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_2[2]
    22,                                                     //!< u8Def_NewVariable_2
    {0xffff, 22, TUINT8, DB_VAR},                           //!< tInf_NewVariable_3
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_3[2]
    22,                                                     //!< u8Def_NewVariable_3
    {0xffff, 23, EEENUM01_TYPE, DB_VAR},                    //!< tInf_NewVariable_4
    {GE_EEnum01_0, GE_EEnum01_3},                           //!< aeRng_NewVariable_4[2]
    GE_EEnum01_3,                                           //!< eDef_NewVariable_4
    {0xffff, 24, TBIT2, DB_VAR},                            //!< tInf_NewVariable_5
    {BI2_MIN, BI2_MAX},                                     //!< abi2Rng_NewVariable_5[2]
    BI2_ON,                                                 //!< bi2Def_NewVariable_5
    {0xffff, 25, TUINT8, DB_VAR},                           //!< tInf_NewVariable_6
    {U8_MIN, U8_MAX},                                       //!< au8Rng_NewVariable_6[2]
    22,                                                     //!< u8Def_NewVariable_6
    {0xffff, 26, EEENUM02_TYPE, DB_VAR},                    //!< tInf_NewVariable_7
    {GE_EEnum02_0, GE_EEnum02_6},                           //!< aeRng_NewVariable_7[2]
    GE_EEnum02_1                                            //!< eDef_NewVariable_7
};

// LIST-TABEL ------------------------------------------------------------------------------------


const TDbVarTabNvm gDb_catVarTabNvParamGeneral_2[7] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_2.tInf_CrcLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2.u32CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.u32Def_CrcLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.au32Rng_CrcLastIntFlashParamStored[0], 2012, 0},
    { &gDb_ctSetNvParamGeneral_2.tInf_RevisionLastIntFlashParamStored, (TVoid*)&gDb_tNvParamGeneral_2.u32RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.u32Def_RevisionLastIntFlashParamStored, (TVoid*)&gDb_ctSetNvParamGeneral_2.au32Rng_RevisionLastIntFlashParamStored[0], 2016, 1},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_2[0], 2020, 2},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_3[0], 2021, 3},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_4[0], 2022, 4},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_5[0], 2023, 5},
    { &gDb_ctSetNvParamGeneral_2.tInf_NewVariable_6, (TVoid*)&gDb_tNvParamGeneral_2.u8NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2.u8Def_NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2.au8Rng_NewVariable_6[0], 2024, 6}
};

const TDbVarTabNvm gDb_catVarTabNvParamGeneral_2_2[8] =
{    //!< *cptInf *vpVal *cvpDataRang *cvpDataDef cu16Adr cu16ValuePos
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable[0], 3012, 0},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_1, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_1, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_1[0], 3013, 1},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_2, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_2, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_2[0], 3014, 2},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_3, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_3, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_3[0], 3015, 3},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_4, (TVoid*)&gDb_tNvParamGeneral_2_2.eNewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.eDef_NewVariable_4, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.aeRng_NewVariable_4[0], 3016, 4},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_5, (TVoid*)&gDb_tNvParamGeneral_2_2.bi2NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.bi2Def_NewVariable_5, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.abi2Rng_NewVariable_5[0], 3018, 5},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_6, (TVoid*)&gDb_tNvParamGeneral_2_2.u8NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.u8Def_NewVariable_6, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.au8Rng_NewVariable_6[0], 3019, 6},
    { &gDb_ctSetNvParamGeneral_2_2.tInf_NewVariable_7, (TVoid*)&gDb_tNvParamGeneral_2_2.eNewVariable_7, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.eDef_NewVariable_7, (TVoid*)&gDb_ctSetNvParamGeneral_2_2.aeRng_NewVariable_7[0], 3020, 7}
};

// Database Entry --------------------------------------------------------------------------------

const TDbRoot gDb_ctRoot = 
{
    2,                                                      //u8VersMajor - [NUM] Database Versionnumber Major
    1,                                                      //u8VerMinor - [NUM] Database Versionnumber Minor
    421323831U,                                             //u32DbmCheckNo - [NUM] Database Check-Number
    2,                                                      //u8ListMax - [NUM] Count of Lists
    &gDb_catList[0]                                         //pctListTab - [STC] Pointer to the first list entry
};

// Database List's -------------------------------------------------------------------------------

const TDbList gDb_catList[2] = 
{
    {
    //!< ** General List Setting
        "NvParamGeneral_2",                                 //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        0,                                                  //!< u8ListIdx - List Index
        7,                                                  //!< u16VarMax - [NUM] Max Variable
        7,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        13,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        142U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_2.tListRoot,                   //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        TRUE,                                               //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_2[0],                  //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        2000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1060,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1061,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    },
    {
    //!< ** General List Setting
        "NvParamGeneral_2_2",                               //!< achName[16]
        DB_NVM_PAR,                                         //!< u8ListClass - [DEF] RAM/NVMEM
        DB_NVMEM,                                           //!< u8ListType  - [DEF] RAM/NVMEM
        1,                                                  //!< u8ListIdx - List Index
        8,                                                  //!< u16VarMax - [NUM] Max Variable
        8,                                                  //!< u16NumValues - [NUM] Number of addressable values in list(counting each array value)
        10,                                                 //!< u16ShadowBytes - [NUM] need Shadow RAM in Byte
        145U,                                               //!< u32Password - [NUM] DbList unique key
        ACC_APP_ALL,                                        //!< u32AccessControl - [FLA] access control mask
        &gDb_tNvParamGeneral_2_2.tListRoot,                 //!< cptListRoot - [NUM] ListRoot
    //!< ** RAM General Setting
        NULL,                                               //!< cptRamVarTab - [STC] Pointer of RAM
        DB_SINGLE,                                          //!< u8RamMode - [DEF] Single/Double
        FALSE,                                              //!< boRamCrc - [DEF] with CRC
    //!< ** NVMEM General Setting
        &gDb_catVarTabNvParamGeneral_2_2[0],                //!< cptNvmVarTab - [STC] Pointer of NVMEM
        1,                                                  //!< u8NvmDfltSet;             - [NUM] Count of Maximal Default Sets
        0,                                                  //!< u16NvmDfltParamIdx;       - [NUM] Dflt Param Idx for the Default Sets
        0,                                                  //!< u16NvmFlashParamIdx;      - [NUM] Flash Param Idx for the Flash Sets
        1,                                                  //!< u8NvmLoadDfltSetChaParIdx - [NUM] Dflt Param Idx has change - load that default set
        1,                                                  //!< u8NvmLoadDfltSetFoundErr  - [NUM] List Error is there - load that default set
        TRUE,                                               //!< boNvmLoadFlashChaParIdx   - [NUM] Flash Param Idx has change - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashFoundErr    - [NUM] List Error is there - load that Flash Setting
        TRUE,                                               //!< boNvmLoadFlashChaFlaSet   - [NUM] Flash Setting has change - load that Flash Setting
        TRUE,                                               //!< boNvmValueRangeCheck   - [NUM] List Range Check
        DB_SINGLE,                                          //!< u8NvmNvmListMode - [DEF] Single/Double
        TRUE,                                               //!< boNvmCrc - [DEF] with CRC
        3000,                                               //!< u16NvmAutoStartAdr - [NUM] Autostart Adr
        0,                                                  //!< u16NvmDoubleStartAdr - [NUM] - List Double Start Adr
    //!< ** Error (RAM/NvMem)
        { //!< List Error definition
            { //!< RAM Error
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Load
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1062,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!< NVMEM Store
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                0xAAAA,                                     //!< u16ErrAccLevel
                1063,                                       //!< u32ErrNum
                FMI_31_CONDITION_EXISTS,                    //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            },
            { //!<  NVMEM Backup
                ERR_TYPE_ERROR,                             //!< u8ErrType
                ERR_CAT0_NOT,                               //!< u8ErrCat
                ACC_ALL_NO,                                 //!< u16ErrAccLevel
                0,                                          //!< u32ErrNum
                FMI_NONE,                                   //!< u8ErrMode
                FMIEX_NONE,                                 //!< u8ErrModeExt
                RM_NONE                                     //!< u8ErrRmi
            }
        }
    }
};

