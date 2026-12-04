//**************************************************************************************************
/*!
@file           ItfBasErrCfg.h
@brief          Core error config interface
@date           03.06.2022
*/
//**************************************************************************************************

#ifndef __ITFBASERRCFG__
    #define __ITFBASERRCFG__

    #include <ItfTypes.h>

    // Error Array
    #define LIST_ERR_ROW_MAX    32           //!< Maximum Records in Error-List
    #define LIST_DEV_ROW_MAX    32           //!< Maximum Records in DevErr-List
    #define LIST_EVE_ROW_MAX    32           //!< Maximum Records in Event-List

    //! Error type categories
    typedef enum
    {
        ERR_TYPE_NA,                         //!< 0 -b00 not applicable
        ERR_TYPE_INFO,                       //!< 1 -b01 information
        ERR_TYPE_WARN,                       //!< 2 -b10 warning
        ERR_TYPE_ERROR                       //!< 3 -b11 error
    }EErrTyp;

    //  Failure access level                      CU DE PR SE   OE IN EN DE
                                             //!<
    #define ACC_ALL_NO          0x0000       //!< 00 00 00 00 | 00 00 00 00 - NO access to all level 
    #define ACC_ALL_RD          0x5555       //!< 01 01 01 01 | 01 01 01 01 - all levels are read only
    #define ACC_ALL_CL1         0xAAAA       //!< 10 10 10 10 | 10 10 10 10 - access to all level actions/clear costumer
    #define ACC_ALL_CL2         0xFFFF       //!< 11 11 11 11 | 11 11 11 11 - full access to all levels

    #define ACC_OEMNO_ENGRD     0x0004       //!< 00 00 00 00 | 00 00 01 00
    #define ACC_OEMRD_ENGCL1    0x0048       //!< 00 00 00 00 | 01 00 10 00
    #define ACC_OEMCL1_ENGCL2   0x008C       //!< 00 00 00 00 | 10 00 11 00
    #define ACC_OEMCL2_ENGNO    0x00C0       //!< 00 00 00 00 | 11 00 00 00

    //! Error Access Permission
    typedef enum
    {
        ERR_ACCPERM_NO,                      //!< 0 - No Access
        ERR_ACCPERM_RD,                      //!< 1 - Read and no clear                 / Custumer OccCount
        ERR_ACCPERM_CL1,                     //!< 2 - Read and clear in 'Clear Level 1' / Custumer OccCounte    / Clear the Custumer List
        ERR_ACCPERM_CL2                      //!< 3 - Read and clear in 'Clear Level 2' / Engineering OccCounte / Clear the Engineering List
    }EErrAccPerm;

    //! Error sub type categories
    typedef enum
    {
        ERR_CAT0_NOT,                        //!< 0  Error detection OFF
        ERR_CAT1_WHI,                        //!< 1  Messages on information level
        ERR_CAT2_YEL,                        //!< 2  Messages on warning level
        ERR_CAT3_AMB,                        //!< 3  Messages on warning level
        ERR_CAT4_RED,                        //!< 4  Messages on error level
        ERR_CAT5_MAL,                        //!< 5  Messages on critical error level
        ERR_CAT_MAX                          //!<    CAT Maximum count
    }EErrCat;

    //! Error store behavior
    typedef enum
    {
        ERR_STORE_NOT,                      //!< 0  not, error storing is off
        ERR_STORE_ACT,                      //!< 1  only active errors will be saved
        ERR_STORE_HIS,                      //!< 2  save error history list
        ERR_STORE_ALL                       //!< 3  save history and event list
    }EErrStore;

    //! Lamp notification for flash status
    typedef enum
    {
       ERR_FLA_OFF=1,                       //!< 1   No lamp flashing (Solid)
       ERR_FLA_SLOW,                        //!< 2   slow lamp flashing during memory flash
       ERR_FLA_FAST                         //!< 3   fast lamp flashing during memory flash
    }EErrFla;

    //! Error State
    typedef enum
    {
        ERR_STA_INACT,                      //!< 0 State 'Inactive'
        ERR_STA_INACT_SC,                   //!< 1 State 'Inactive Hold' form "set condition"
        ERR_STA_INACT_EX,                   //!< 2 State 'Inactive Hold' form "Exclude Group"
        ERR_STA_ACTIV,                      //!< 3 State 'Active'
        ERR_STA_ACTIV_RC,                   //!< 4 State 'Active Hold' from "reset condition"
        ERR_STA_ACTIV_EX                    //!< 5 State 'Active Hold' form "Exclude Group"
    }EErrSta;

    //! Single error number configuration
    typedef struct
    {
        //!< Error property definitions
        TUint32   u32ErrNum;                //!< [NUM] error number
        TUint8    u8ErrMode;                //!< [DEF] Failure mode indicator
        TUint8    u8ErrModeExt;             //!< [DEF] Failure mode indicator extended
        TUint16   u16ErrAccLevel;           //!< [DEF] Failure access level
        EErrTyp   eErrTyp;                  //!< [ENU] Type of categories
        EErrCat   eErrCat;                  //!< [DEF] Error category/lamp
        EErrStore eErrStore;                //!< [DEF] Error store behavior
        TUint8    u8ExcludeGroup;           //!< [DEF] Error excluded group
        //!< Error set properties
        TUint8    u8SetCond;                //!< [DEF] Error set condition [Bit Position 0-31]
        TUint32   u32TimeDetect;            //!< [ms]  Error detection debouncing
        TBoolean  boDetectDboAfterSc;       //!< [DEF] Error detection debouncing after valid set condition
        //!< Error reset properties
        TUint8    u8ReleaCond;              //!< [DEF] Error release condition [Bit Position 0-31]
        TUint32   u32TimeReset;             //!< [ms]  Error reset debouncing
        TBoolean  boResetDboAfterRc;        //!< [DEF] Error reset debouncing after valid release condition
        ///!< Error output properties
        TUint8    u8RestrictMode;           //!< [DEF] Restricted mode [Bit Position 0-63]
        TUint8    u8InfoVarIdx;             //!< [DEF] Error info page array index
        TBoolean  boCustList;               //!< [DEF] Memorized in customer list
        TUint8    u8DisplayOutput;          //!< [DEF] Customer specific display output
    } TErrCfgFea;

    //! Element error
    typedef struct
    {
        TVoid        *pvObj;                //!< [STU] - Pointer to the private object
        TUint16       u16Stamp;             //!< [NUM] - Block stamp 'A'xx,'E'  xx is the block ID
    } TEleErrAdr;

    //! Core error record
    typedef struct
    {
        const TErrCfgFea *cptCfg;            //!< [STU] Error configuration
        EErrSta           eErrSta;           //!< [ENU] Error status ( -> boErrStaTypeOfActiv() )
        TUint8            u8OccCount;        //!< [NUM] Occurrence counter
    }TCoreErrRec;

    //! Core error record
    typedef struct
    {
        TUint32           u32ErrCode;        //!< [NUM] Error code
        TUint32           u32FirstEngineSec; //!< [sec] First Engine Second
        TUint32           u32EngineSec;      //!< [sec] Engine Second
        TUint8            u8LinkIdx;         //!< [NUM] Index referring to extended fault data
    }TCoreErrRecExt;

    //! Core event record
    typedef struct
    {
        const     TErrCfgFea *cptCfg;       //!< [STU] Error configuration
        EErrSta   eErrSta;                  //!< [ENU] Attribute Flags
    } TCoreEveRec;

    //! Core event extended record
    typedef struct
    {
        TUint32   u32ErrCode;               //!< [NUM] Error code (packed format/unpacked in cptCfg)
        TUint32   u32EngineSec;             //!< [sec] Engine Seconds
        TUint32   u32DuraTimeMs;            //!< [ms]  Duration Time
        TUint16   u16TimeSet;               //!< [ms]  Timer to set Active
        TUint16   u16TimeClr;               //!< [ms]  Timer to set Inactive
    } TCoreEveRecExt;

    #define ERR_CNT_DFLT    0xFF            //!<  TRICK take the block error count

    // Error NONE Defines
    #define RM_NONE         0xFF            //!< No restricted mode
    #define SC_NONE         0xFF            //!< No set condition
    #define RC_NONE         0xFF            //!< No release condition
    #define EG_NONE         0xFF            //!< No excluded group
    #define INF_NONE        0xFF            //!< Error info page array index
    #define DIS_NONE        0xFF            //!< Display output (customer specific)
    #define FMI_NONE        0xFF            //!< FMI    (customer specific)
    #define FMIEX_NONE      0xFF            //!< FMI-EX (customer specific)

    #define ERR_RM_UPDATE   0x01            //!< [1] RM has changed
    #define ERR_SC_UPDATE   0x02            //!< [1] SC has changed
    #define ERR_RC_UPDATE   0x04            //!< [1] RC has changed
    #define ERR_EX_UPDATE   0x08            //!< [1] EX has changed

#endif // __ITFBASERRCFG__
