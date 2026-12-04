//**************************************************************************************************
/*!
@file       ItfCoreApp.h
@brief      Application configuration interface
@date       05.05.2022
@author     HYDAC
*/
//**************************************************************************************************

#ifndef __ITFCOREAPP__
    #define __ITFCOREAPP__

    #include <ItfBasEleErrCfg.h>
    #include <ItfTypes.h>
    #include <ItfCoreTypes.h>
    
    #ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX

    //! Task priority
    enum
    {
        PRI_CRIT    = 0, //!< critical priority
        PRI_HIGH    = 1, //!< high priority
        PRI_NORMAL  = 2, //!< normal priority
        PRI_LOW     = 3  //!< low priority
    };

    //! Application Safety levels
    #define SAF_QM      0 //!< Quality Management
    #define SAF_PLA     1 //!< Performance level a
    #define SAF_PLB     2 //!< Performance level b
    #define SAF_PLC     3 //!< Performance level c
    #define SAF_PLD     4 //!< Performance level d

    //! Bitmask defines
    #define ALL_BITS_8      0xFF
    #define ALL_BITS_16     0xFFFF
    #define ALL_BITS_32     0xFFFFFFFF
    #define ALL_BITS_64     0xFFFFFFFFFFFFFFFF

    //! string lengths
    #define APP_NAME_STR_LEN          (32+1)        //!< app name string length(+1=0 termination)
    #define APP_DATE_STR_16           (16+1)        //!< Date space xxxx.xx.xx  ( effective 10 + more 6)
    #define APP_TIME_STR_16           (16+1)        //!< Time space xx:xx:xx    ( effective  8 + more 6)


    //! Pin Set Mode
    #define PIN_SET_IMMEDIATE    0      //!< Set each pin immediately
    #define PIN_SET_COLLECT      1      //!< Collect all pin setters and set them together at end of cycle

    //! application id related constants
    #define APP_ID_NA           -1            //!< invalid app id


    //! watchdog reaction in case of execution violation
    typedef enum
    {
        WDT_REACTION_SAFESTATE, //!< trigger safestate if WDT detects timing violation, DM_APP_TASK_WDT will be set
        WDT_REACTION_RESET,     //!< trigger immediate reset if WDT detects timing violation
        WDT_REACTION_NONE,      //!< no special reaction, further checks disabled, DM_APP_TASK_WDT will be set
        WDT_REACTION_INACTIVE   //!< WDT for app will not be registered/active
    } EAppWdtReaction;

    //! Application task Watchdog configuration
    typedef struct
    {
        TUint16         u16MaxTime;     //!< [ms] max allowed run time for the app cycle
                                        //!< - U16_MAX(DFLT)            : (cycle time+1),
                                        //!< - 0                        :  WD disabled,
                                        //!< - [cycle time,U16_MAX-1]   :  use given time
                                        //!< - other                    : invalid setting
        TUint16         u16MinTime;     //!< [ms] min run time for the match app cycle
                                        //!< - U16_MAX(DFLT)            : (cycle time-1)
                                        //!< - 0                        : min time monitoring disabled
                                        //!< - [1,cycle time-1]         : use given time
                                        //!< - other                    : invalid setting
        TUint16         u16InitTime;    //!< [ms] first time after which WD must be serviced/is first checked after vAppFixInit
                                        //!< - 0(DFLT)                  : wd check/servicing starts in configured eStartPhase
                                        //!< - others                   : use given time
        EMainPhase      eStartPhase;    //!< match phase in which servicing is started, (DFLT: MAIN_APP_INIT)
        EAppWdtReaction eBehavior;      //!< reaction to detected execution timing violation(DFTL:WDT_REACTION_SAFESTATE) ,
                                        //!< if WDT is active, DM_APP_TASK_WDT will be set in case of timing violations
    } TAppWdtConfig;


    //! application fault mode
    typedef enum
    {
        FAULT_MODE_ECU,                       //!< For one ecu (3 Level)
        FAULT_MODE_SINGLE                     //!< For each fault (8 Level)
    }EFaultMode;

    //! Application runtime configuration structure
    typedef struct
    {
        TUint8  u8Partition;    //!< [NUM] Partition (CPU Core)
        TUint16 u16CycleTime;   //!< [ms]  Cycle time
        TUint16 u16ExeMaxTime;  //!< [ms]  max. execution time, max time the task is allowed to spent during one cycle. \n
                                //!< This time includes event/msg-handler.
                                //!< This time does not account for preemptive multitasking,
                                //!< e.g. if higher priority tasks are pausing the execution
                                //!< this time will still count towards MaxExeTime for the paused task. \n
                                //!< An execution time overrun triggers DM_APP_WCET_ERR
        TUint16 u16Offset;      //!< [ms]  Offset time
        TUint16 u16WdtMaxTime;  //!< [ms]  Watchdog setting - max allowed time per cycle
        EAppWdtReaction eWdtReaction; //!< [ENU] Watchdog reaction if timings are violated
        TUint8  u8Prio;         //!< [DEF] Task priority
        TUint8  u8SafetyLevel;  //!< [DEF] Safety level
    } TAppSetting;

    //! application error register masks for global error register handling
    typedef struct
    {
        TUint64 u64DisplayOutput;   //!< Display output
        TUint32 u32ReleaCond;       //!< Error release condition
        TUint32 u32SetCond;         //!< Error set condition
        TUint64 u64RestrictMode;    //!< Restricted mode
    } TAppErrReg;

    //! application version structure
    typedef struct
    {
        TUint8  u8Major;                    //!< Major software version number
        TUint8  u8Minor;                    //!< Minor software version number
        TUint8  u8Index;                    //!< Software version index
        TUint8  u8DbParIdx;                 //!< Database parameter index
        TUint8  u8FlaParIdx;                //!< Factory flash data index
        TUint16 u16DevStp;                  //!< Software development step
        TChar   achDate[APP_DATE_STR_16];   //!< Creation date
        TChar   achTime[APP_TIME_STR_16];   //!< Creation time
    } TAppVersion;

    //! Fault stack options
    typedef struct
    {
        TUint8     u8ParmIdx;                 //!< [NUM] If a parameter was changed -> format the error stack
        EFaultMode eFaultMode;                //!< [DEF] Fault Mode
        TBoolean   boFaultDoubleMode;         //!< [DEF] Fault/Event store double mode
        TBoolean   boEventStore;              //!< [DEF] Change store event
        TUint16    u16StoreTime;              //!< [sec] Delta time between two stores
        TBoolean   boRestartDeactive;         //!< [DEF] After restart Ecu all faults not active
        TUint16    u16DelCustomer;            //!< [h]   Customer: Delete fault stack (0 no delete)      (maximum about 7 years)
        TUint16    u16DelEngineer;            //!< [h]   Engineer: Delete fault/event stack (0 no delete)(maximum about 7 years)
    } TAppFault;

    //! Application configuration structure
    typedef struct
    {
        TChar       achName[APP_NAME_STR_LEN];  //!< name of application
        TInt8       i8MasterId;                 //!< unique application identifier
        TUint32     u32AccessId;                //!< unique application identifier for access rights
        TAppSetting tSetting;                   //!< general application settings
        TAppErrReg  tErrReg;                    //!< global error register settings(mask)
        TBoolean    boSupervisor;               //!< is supervisor application (max. 1 app)
        TBoolean    boPartitionApp;             //!< is partition application (=1/Part.)
        TBoolean    boDiagnoseApp;              //!< is diagnose app (SIL error blocks)
        TUint8      u8AppNetworkNumber;         //!< application number in network

        // NvMem Address Range
        TUint32     u32NvmAddressStart;         //!< assigned start address
        TUint32     u32NvmSize;                 //!< size in bytes

        // Flash Setting Address Range
        TUint32     u32FlaAddressStart;         //!< start of app reserved flash memory, currently unused
        TUint32     u32FlaSize;                 //!< size of app reserved flash memory, currently unused

        // IO Manager settings
        TUint8      u8PinSetMode;               //!< pin set mode

        TUint16     u16DiagTime;                //!< App diagnostic time
        TAppFault   tFault;                     //!< fault stack - error-list

        TErrCfgFea  atErrFea[7];                //!< error settings
    } TAppCfg;


    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the App network number
    //! @return     App network number
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreGetAppNetworkNumber( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Give the application configuration field (pointer of gApp_tCfg)
    //! @return     With the first vCoreMain() call is the pointer valid. [In the vAppFixInit() the function return NULL )
    //--------------------------------------------------------------------------------------------------
    extern TAppCfg* ptCoreAppCfg( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief  Return app identifier of executing task, see \ref EAppId
    //! @return     app id
    //--------------------------------------------------------------------------------------------------
    extern TInt8 i8CoreTaskGetAppId( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief  Check if app task is prioritized, uses prioritized messaging?
    //! @return TRUE = prioritized messages used, FALSE = normal messages used
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCorePrioritizedTask( TVoid );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Get App Watchdog status
    //! @retval     R_OKAY             - ok, WD registered, no execution time violations
    //! @retval     R_NOT_REGISTRY     - task not registered with WDT
    //! @retval     R_MAXIMUM   - max time violated
    //! @retval     R_MINIMUM   - min time violated
    //! @retval     R_PHASE     - time for first service call too late
    //! @retval     R_UNKNOWN   - unknown BSP error
    //! @retval     R_CONFIG    - WDT monitoring not configured
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreAppWdtGetStatus( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Overwrite default Watchdog configuration for application
    //! @details    Actual watchdog init happens after vAppFixInit, this implies that softreset does not reset WD settings/start.\n
    //!             Watchdog servicing happens automatically at the start of each match app cycle(if active).\n
    //!             Watchdog handling Currently only supported on lockstep cores.
    //! @pre        Call in vAppFixInit
    //! @param[in]  cptWdConfig - watchdog configuration
    //! @retval     R_OKAY          - ok, settings will be applied
    //! @retval     R_NULL_POINTER  - cptWdConfig==NULL
    //! @retval     R_PARAMETER     - invalid timing/phase setting
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreAppWdtSetConfig( const TAppWdtConfig* const cptWdConfig );

    #endif // COMPILER_SWITCH_PLATFORM_TTC2XXX


    extern TAppCfg gApp_tCfg; //!< basic app config

#endif // __ITFCOREAPP__
