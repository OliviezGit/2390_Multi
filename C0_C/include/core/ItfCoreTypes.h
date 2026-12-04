//**************************************************************************************************
/*!
@file       ItfCoreTypes.h
@brief      Core types interface
@date       11.07.2023
@author     HYDAC
*/
//**************************************************************************************************

#ifndef __ITFCORETYPES__
    #define __ITFCORETYPES__

    #include <autoconfig.h>

    #include <ItfTypes.h>
    #include <ItfCoreBoard.h>

// DEFINES & ENUMS  ================================================================================

    //! Main phases
    typedef enum
    {
        MAIN_SAFETY_PRE_START,               //!<   0 Core pre start up ("Core Safety Init", "App. Safety Init" and the "Core Pre Start")
        MAIN_APP_PRE_START,                  //!<   1 Application pre start phase (read/write fix pins/ fix-ADC/DAC blocks)
        MAIN_CORE_CAN_PREPARE,               //!<   2 Core prepare the can (CBUS)
        MAIN_CORE_COM_READY,                 //!<   3 Core basic communication is ready (CBUS/RS/Ethernet)
        MAIN_CORE_START_UP,                  //!<   4 Core start up phase (load basic blocks, version info, faults, db option list's, opt pins in process)
        MAIN_APP_START_UP,                   //!<   5 Application start up phase
        MAIN_CORE_INIT,                      //!<   6 Core init phase (load extended blocks, other db lists)
        MAIN_APP_INIT,                       //!<   7 Application init phase
        MAIN_APP_RUN,                        //!<   8 Application run phase
        MAIN_APP_SHUT_DOWN,                  //!<   9 Application shut down phase
        MAIN_CORE_SHUT_DOWN,                 //!<  10 Core shut down phase
        MAIN_CORE_EXIT,                      //!<  11 Core exit (only for the simulation)
        MAIN_CORE_DEBUG                      //!<  12 Core debug phase
        #ifdef COMPILER_SWITCH_MAIN_CORE_EMC_BREAK
        ,MAIN_CORE_EMC_BREAK = 0xFF          //!< 255 Core emergency break
        #endif
    }EMainPhase;

    //! Access level
    typedef enum
    {
        ACC_UNDEF,                           //!< 00 undefined - n access

        // 8 Level single access
        ACC_DEVELOPMENT,                     //!< 01 Access Level IDE development:   'For each fault' & for the db access
        ACC_ENGINEERING,                     //!< 02 Access Level Engineering:       'For each fault' & for the db access
        ACC_INTEGRATOR,                      //!< 03 Access Level System integrator: 'For each fault' & for the db access
        ACC_OEM,                             //!< 04 Access Level OEM:               'For each fault' & for the db access
        ACC_SERVICE,                         //!< 05 Access Level Service:           'For each fault' & for the db access
        ACC_PRODUCTION,                      //!< 06 Access Level Production:        'For each fault' & for the db access
        ACC_DEALER,                          //!< 07 Access Level Dealer:            'For each fault' & for the db access
        ACC_CUSTOMER,                        //!< 08 Access Level Customer:          'For each fault' & for the db access

        // 3 Level ecu access
        ACC_ECU_DEV,                         //!< 09 Access Level Development:       'For one ECU' - a need for the 'fault development' list
                                             //!                                      Full db access
        ACC_ECU_ENG,                         //!< 10 Access Level Engineering:       'For one ECU' - a need for the 'fault event' list
                                             //!                                      Full db access
        ACC_ECU_CUS                          //!< 11 Access Level Customer:          'For one ECU'
                                             //!                                      Full db access
    }EAccLevel;

    //! Library block (process) status options
    typedef enum
    {
        BLO_RELEASE,                 //!< library block is working (standard functionality)
        BLO_LOCKED,                  //!< library block is locked  (not functioning, but in RAM available, in+outs frozen)
        BLO_FREEZE_INP,              //!< library block inputs  are frozen
        BLO_FREEZE_OUT,              //!< library block outputs are frozen
        BLO_NOT_INIT,                //!< library block not initialized
        BLO_NA = 0xFF                //!< library block is not applicable (no RAM for state variables allocated)
    }EBloStatus;

    //! Time statistic
    typedef struct
    {
        TUint32    u32Average;               //!< [µs]  Set by task entry, by exit task, calc. difference
        TUint32    u32LastTime;              //!< [µs]  Processing time in last cycle
        TUint32    u32MinTime;               //!< [µs]  Minimum time
        TUint32    u32MaxTime;               //!< [µs]  Maximum time
#ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX
        TUint32    u32CoreLoad;              //!< [1/10 %] Load of cpu core running the app
#endif
        EMainPhase eMaxTimePhase;            //!< [ENU] Show the phase that set the maximum time
        TUint16    u16Overload;              //!< [-]   Task overload counter
        TBoolean   boReset;                  //!< [-]   Reset values
        TBoolean   boSysTimeDeviation;       //!< [-]   Time measurement for statistics deviates from u32CoreGetTime() value?[only TTC2xxx]
    }TTimStatistic;


    //! Error Mode Filter
    typedef enum
    {
        ERR_FILTER_ALL,                     //!< 0 - give active and deactive faults
        ERR_FILTER_ACTIV,                   //!< 1 - give only the active faults
        ERR_FILTER_DEACTIV                  //!< 2 - give only the deactive faults
    }EErrFilterMode;

    //! Error signal
    typedef enum
    {
        ERR_SIG_OFF,                         //! Error signal Off
        ERR_SIG_ON,                          //! Error signal ON (Sold)
        ERR_SIG_FLA_SLOW,                    //! Error signal flash slow
        ERR_SIG_FLA_FAST                     //! Error signal flash fast
    }EErrSig;

    //! Application input error-sub-vector
    typedef struct
    {
        TUint32  u32SetCondBits;             //!< [DEF] - Required error set condition register
        TUint32  u32RelCondBits;             //!< [DEF] - Required error clear condition register
    }TCoreErrInp;

    //! Application input interface to the "HCP core library"
    typedef struct
    {
        // Error
        TBoolean    boEngineOn;              //!< [DEF] - Set engine status (FALSE/TRUE) in HCP-LIB
        TCoreErrInp tErrInp;                 //!< [STR] - Application error input
    }TCoreInp;

    //! Application input error-sub-vector
    typedef struct
    {
        EErrSig  eCat1Whi;                   //!< [ENU] - Protect lamp               (DE: Überwachungsfunktion)
        EErrSig  eCat2Yel;                   //!< [ENU] - Yellow warning lamp        (DE: Gelbe Warnlampe)
        EErrSig  eCat3Amb;                   //!< [ENU] - Amber warning lamp         (DE: Gelbe Warnlampe)
        EErrSig  eCat4Red;                   //!< [ENU] - Red stop lamp              (DE: Rote Stoplampe)
        EErrSig  eCat5Mal;                   //!< [ENU] - Malfunction Indicator lamp (DE: Lampe Fehlfunktion)
        TUint64  u64DispOutBits;             //!< [BIT] - Customer specific display output
    }TErrSignal;

    //! Application output error-sub-vector
    typedef struct
    {
        TUint64    u64RestModeBits;           //!< [BIT] - Restricted mode   - register (64Bits)
        TUint64    u64ExtGroupBits;           //!< [BIT] - Excluded group    - register (64Bits)
        TUint32    u32SetCondBits;            //!< [BIT] - Set condition     - register (32Bits)
        TUint32    u32RelCondBits;            //!< [BIT] - Release condition - register (32Bits)
        TErrSignal tSigCat;                   //!< [STR] - Error signal lamp connection
    }TCoreErrOut;


    //! Application output interface to the "HCP Core Library"
    typedef struct
    {
        // Error
        TCoreErrOut tErrOut;                    //!< [STU] - Error output vector
    }TCoreOut;

    //! Scaling the block init loop steps to optimizing the run up phase
    typedef struct
    {
        TUint8 u8Basic;                         //!< [NUM] - Basic blocks    [STD_STU_DB, STD_STU_EXC, STD_BLO_SIL, STD_BLO_ERR, STD_BLO_FLA, STD_STU_CREC, STD_BLO_CSND]
        TUint8 u8Can;                           //!< [NUM] - Can blocks      [STD_BLO_CBUS, STD_BLO_CBUF]
        TUint8 u8Extended;                      //!< [NUM] - Extended blocks [Costumer-Blocks]
    }TBloLoopStep;

    //! block update option
    typedef enum
    {
         UPD_NOTHING,                           //!< 0 - no update of configuration
         UPD_CONFIG,                            //!< 1 - update from the project configuration parameter struct
         UPD_PARAM                              //!< 2 - update from the ram parameter struct
    }EUpdate;

    //! input behavior on erroneous input value
    typedef enum
    {
        INPBEH_ERR_TO_OUT,                      //!< 0 - set output to ERROR(no block/sig calculation)
        INPBEH_FREEZE_INP,                      //!< 1 - freeze last valid input value
        INPBEH_PAR_TO_INP                       //!< 2 - set input to predefined parameter value
    }EInpBeh;

    //! Block error behavior control
    typedef struct
    {
        TUint16  u16SetErrBitOn;                //!< [NUM] Set the Error Bit to 'ON'
        TUint16  u16SetErrBitOff;               //!< [NUM] Set the Error Bit to 'OFF'
    }TBehErrCntl;

    //! Block error behavior status [status & control]
    typedef struct
    {
        TUint16  u16ErrSta;                     //!< [BIT] present 'Extern' error status   ==> RM, NVMEM-List
                                                //!<                              ( FALSE: INACTIVE, INACTIVE_SC, INACTIVE_EX )
                                                //!<                              ( TRUE:    ACTIVE,   ACTIVE_RC,   ACTIVE_EX )
        TUint16  u16ErrEveDetect;               //!< [BIT] present 'Extern' error detected - event flag
        TUint16  u16ErrEveDelete;               //!< [BIT] present 'Extern' error deleted  - event flag
        TUint16  u16ErrReqSta;                  //!< [BIT] present 'Intern' error status
                                                //!<                              ( FALSE: INACTIVE,   ACTIVE_RC,   ACTIVE_EX ) error intern = INACTIVE but externally held ACTIVE by RC or EX
                                                //!<                              ( TRUE:    ACTIVE, INACTIVE_SC, INACTIVE_EX ) error intern = ACTIVE but externally held INACTIVE by SC or EX
        TUint16  u16ErrBypassRestore;           //!< [BIT] error status change after the 'restore process' [load the fault list and restore the error element]  (see boCoreErrElementsRestored())
                                                //!<       the bit is only '1' if the error is load from the nvmem list, with an active status
                                                //!<       => the error element status is active (the u16ErrBypassRestore will never clear)
        TUint16  u16ErrBypassChange;            //!< [BIT] error status change by eCoreSetErrCodeChaStatus(..)( e.g. protocol (MST))
                                                //!<       the bit is '1' if error element is forced with the function eCoreSetErrCodeChaStatus().
                                                //!<       the bit is '0' if error element isn't forced.  The force is reset after
                                                //!<       the function vEleErrSetBloFaultCode() is called.
    }TBehErrSta;

    //! Block error behavior, for Db-lists header, factory setting block and Sil blocks
    typedef struct
    {
        TBehErrSta  tErrSta;                    //!< Block error behavior status
        TBehErrCntl tErrCntl;                   //!< Block error behavior control
    }TBehErr;


    //! Bsp Fault Record
    typedef struct
    {
        TUint32       u32EngineTimeSec;         //!< [Sec] Engine-Time - [136,19 years]
        TBoolean      boWatchDog;               //!< [DEF] Watchdog
        TUint8        u8ErrCodeRec;             //!< [NUM] Error Code Number
        TDiaErrorCode tErrCode;                 //!< [STU] Error Code Bsp-Values
    }TBspFaultRec;

    //! License type
    typedef enum
    {
        LIC_HYDAC_ECU  = 1,                    //!< 1 - Ecu licence
        LIC_HYDAC_BLO,                         //!< 2 - Block licence
        LIC_HYDAC_SIG,                         //!< 3 - Signal licence
        LIC_HYDAC_PTC,                         //!< 4 - Protocol licence
        LIC_HYDAC_SUB,                         //!< 5 - Subsystem licence
        LIC_HYDAC_OPT                          //!< 6 - Option licence
    }ELicType;

#endif // __ITFCORETYPES__
