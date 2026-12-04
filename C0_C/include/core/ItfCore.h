//**************************************************************************************************
/*!
@file       ItfCore.h
@brief      Core interface
@date       01.02.2011
@author     HYDAC/NJP
*/
//**************************************************************************************************

#ifndef __ITFCORE__
    #define __ITFCORE__

    #include <autoconfig.h>

    #include <ItfTypes.h>
    #include <ItfCoreLibTab.h>
    #include <ItfCoreVer.h>
    #include <ItfCoreEcu.h>
    #include <ItfCoreCan.h>
    #include <ItfCorePin.h>
    #include <ItfCoreApp.h>
    #include <ItfCoreTypes.h>
    #include <ItfCoreBoard.h>
    #include <App_ErrDefine.h>

// DEFINES & ENUMS  ================================================================================

    #define CORE_RCV_MSG_MAX    16           //!< Default receive message box

    #define ADC_KELVIN_OFFSET  273           //!< ADC_KEVIN

    #define OBJ_TYP_NAME_STR_LEN    (32+1)      //!< block[PRO,...] signal[RAMP,...] protocol[DM1...]  etc. (string length)
    #define OBJ_NAME_STR_LEN        (32+1)      //!< form obj configurator - instance name (block, signal)
    #define BLO_NAME_STR_LEN        (32+1)      //!< form obj configurator - instance name from block
    #define SIG_NAME_STR_LEN        (32+1)      //!< signal name           - instance name from signal
    #define PTC_NAME_STR_LEN        (32+1)      //!< protocol name         - instance name from protocol

    #define PIN_UNDEF 0                         //!< Pin undefined

    #define BSP_DIAG_MEM_REC_MAX     6          //!< MAX buffer for the BSP fault code


    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the main ecu phase
    //! @return     Application phase
    //--------------------------------------------------------------------------------------------------
    extern EMainPhase eCoreGetMainPhase( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the last working phase before the ecu jump into the 'debug phase'
    //!             If the ecu isn't in the debug phase, the function returns the current application phase
    //! @return     Application phase
    //--------------------------------------------------------------------------------------------------
    extern EMainPhase eCoreDebugGetLastWorkingPhase( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the last working phase before the ecu jump into the 'debug phase'
    //!             If the ecu isn't in the debug phase, the function returns the current internal phase
    //! @return     Internal phase
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreDebugGetLastWorkingInternPhase( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Go to the debug phase - The setting is soft reset stable.
    //!     Call this Fct in:     Last valid application phase
    //!        vAppTestStart      -> MAIN_CORE_START_UP
    //!        vAppFixInit        -> MAIN_CORE_START_UP
    //!        vAppSafetyInit     -> MAIN_CORE_START_UP
    //!        eAppPreStart       -> MAIN_CORE_START_UP
    //!        eAppStartUp             -> MAIN_APP_START_UP
    //!        vSetAppVersion     -> MAIN_CORE_INIT
    //!        vGetVersionInfo    -> MAIN_CORE_INIT
    //!        eAppInit                -> MAIN_APP_INIT
    //!        vAppRun                 -> MAIN_APP_RUN
    //!        eAppShutDown            -> MAIN_APP_SHUT_DOWN
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreGoToDebugPhase( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      The ecu will freeze after the error/event fault load process. Must call before MAIN_APP_INIT
    //!             The ecu will never came into the MAIN_APP_INIT phase.
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreEcuFreeze( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set a user function to be executed at MATCH exit phase(ECU_EXIT/MAIN_CORE_EXIT)
    //! @note       By using that function all possible transitions must be tested.\n
    //!             The setting is soft reset stable.
    //! @warning    There can only be one exit callback function, therefore calling this function will overwrite an existing one!\n
    //!             The user should ensure that there will be no conflicts.
    //!
    //! @param[in] pfvExit( ) - (Dflt=NULL)  Call back function
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreExitCbFct( TVoid(*pfvExit)( TBoolean boSoftReset ) );

    //--------------------------------------------------------------------------------------------------
    //! @brief      vCoreDebugCbFct
    //!             NOTE: This function manipulates the match reaction in the debug phase
    //!                   By using this function all possible transitions must be tested
    //!                   The setting is soft reset stable..
    //!  @param[in] pfvDebug            - (Dflt=NULL)  Call back function - this function will be called in the debug phase
    //!  @param[in] boNoEcuPowOut       - (Dflt=FALSE) Stop that all power outputs will be switched to off, if the debug phase is active
    //!  @param[in] boNoCRcvCSndAction  - (Dflt=FALSE) Stop turning off the CRcv/CSnd process (only possible, if the app is over the MAIN_CORE_START_UP phase)
    //!  @param[in] boNoDebugPrintOut   - (Dflt=FALSE) Stop the "## DEBUG-PHASE[x] ##" - report text
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreDebugCbFct( TVoid(*pfvDebug)( TVoid ), TBoolean boNoEcuPowOut, TBoolean boNoCanStop, TBoolean boNoDebugPrintOut );

    //--------------------------------------------------------------------------------------------------
    //! @brief     Get the Environment Type ( "HW" for the real target application or
    //!                                       "PC-Thread"/"PC-While" for the simulation application )
    //!
    //!            "PC-Thread" is the default mode for the simulation with single core versions.
    //!            "PC-While" is the default mode for the simulation with multi core versions. PC-Thread not supported
    //!            For "PC-While" must call vCoreSimAppCodeCallInMainFct() in the vAppFixInit()-Function
    //!
    //! @return    Pointer of the Environment Type String
    //--------------------------------------------------------------------------------------------------
    extern const TChar *cpchCoreEnvType( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu Type ("TTC30H" or "TTC30SH" ...)
    //! @return     Pointer of the Ecu Type String
    //--------------------------------------------------------------------------------------------------
    extern const TChar *cpchCoreEcuType( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Main Start
    //! @param[in]  ptAppCfg - Application configuration pointer
    //! @param[in]  ptVerInf - Version information pointer
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreMainStart( TAppCfg *ptAppCfg,  TVerInf *ptVerInf );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Function vAppAutoLibTable
    //! @param[in]  ptPtr   - Init object field
    //! @param[in]  u16Cnt  - Field elements
    //! @note
    //!         TInt32 main( TVoid )
    //!         {
    //!             vCoreMainStart( &gEcu_tSys, &gVer_tInf );
    //!             vCoreLibTabAdding( g_atObjTab, g_u16ObjTabMax );  // must call since the R2019B
    //!             vCoreTestStart( vAppTestStart );
    //!             ...
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreLibTabAdding( TObjTab *ptPtr, TUint16 u16Cnt );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Core Simulation Start Function
    //! @param[in]  pfvAppTestStart - Application Test Start function pointer - start immediately
    //! @param[in]  pfvAppTestEnd   - Application Test End function pointer   - start if the vCoreTestEnd() function is call
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreTestStart( TVoid (*pfvAppTestStart)( TVoid ), TVoid (*pfvAppTestEnd)( TVoid ) );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Call in the 'Start Test Function'?
    //! @retval     TRUE := YES
    //! @retval     FALSE:= NO
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreTestStartFctActive( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Core Init Function
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreFixInit( TVoid (*pfvAppFixInit)( TVoid ));

    //--------------------------------------------------------------------------------------------------
    //! @brief      Call in 'Fix Init Function'?
    //! @retval     TRUE := YES
    //! @retval     FALSE:= NO
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreFixInitFctActive( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Core Simulation End Function
    //!             This function calls pfvAppTestEnd, which is shifted from vCoreTestEnd to vCoreTestStart
    //!             due to a limitation in simulation threat mode. In version <=07-06-01-00, vAppTestEnd was
    //!             fixed to be called at the end, making it impossible to change test libraries without recompiling.
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreTestEnd( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Call in 'Test End Function'?
    //! @retval     TRUE := YES
    //! @retval     FALSE:= NO
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreTestEndFctActive( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief     Core Main Function
    //! @param[out] pePhase              - [show]   show phase
    //! @param[in]  pfvRegistry          - [single] Registry of new objects
    //! @param[in]  pfvCoreLibTable      - [single] Announce availability of auto generated library objects
    //! @param[in]  pfvAppSafetyPinInit  - [single] Application "Safety Pin Init"
    //! @param[in]  eAppPreStart         - [cyclic] Application "Pre Start" (for fast app reactions - fixed input pins available)
    //! @param[in]  pfeAppStartUp        - [single] Application "Start Up" phase        -> DB-Opt-List's are ready
    //! @param[in]  pfvSetAppVersion     - [single] Set application software version information
    //! @param[in]  pfvGetVersionInfo    - [single] Output of complete version information
    //! @param[in]  pfeAppInit           - [cyclic] Application "Initialization" phase  -> all DB-List's are ready
    //! @param[in]  pfvAppRun            - [cyclic] Application "Run" phase
    //! @param[in]  pfeAppShutDown       - [cyclic] Application "Shut Down" phase
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreMain(  EMainPhase *pePhase,
                             TVoid     (*pfvRegistry)         ( TVoid ),
                             TVoid     (*pfvCoreLibTable)     ( TVoid ),
                             TVoid     (*pfvAppSafetyPinInit) ( TVoid ),
                             ERetVal   (*pfeAppPreStart)      ( TVoid ),
                             ERetVal   (*pfeAppStartUp)       ( TVoid ),
                             TVoid     (*pfvSetAppVersion)    ( TVoid ),
                             TVoid     (*pfvGetVersionInfo)   ( TVerInf  *ptVer ),
                             ERetVal   (*pfeAppInit)          ( TVoid ),
                             TVoid     (*pfvAppRun)           ( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut ),
                             ERetVal   (*pfeAppShutDown)      ( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut ) );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Init ecu statistic timer
    //! @param[in]  u16Cycle        - [ms]  Task cycle
    //! @param[in]  u16AverageLimit - [Cnt] Average limit value of statistic calculation
    //! @param[in]  ptStatistic     - [ms]  Statistic pointer
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreInitEcuStatisticTim( TUint16 u16Cycle, TUint16 u16AverageLimit, TTimStatistic *ptStatistic );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return Ecu Statistic Timer
    //! @return     pointer to statistic timer
    //--------------------------------------------------------------------------------------------------
    extern TTimStatistic* ptCoreGetEcuStatisticTim( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Access to the core main interfaces - cyclic call required
    //! @param[in]  ptInp - Core input  vector
    //! @param[out] ptOut - Core output vector
    //! @retval     R_OKAY
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreAccess( TCoreInp *ptInp, TCoreOut *ptOut );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the diagnose status - it is control by the diagnosis time (set in ecu setting)
    //! @retval     FALSE - not possible to set an error in an error object
    //! @retval     TRUE  - it is possible to set an error in an error object
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetDiagStatus( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set Engine On (overwrite also the TCoreInp *ptCoreInp-Vector)
    //! @param      boOn
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreSetEngineOn( TBoolean boOn );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the engine state (ON or OFF)
    //! @retval     FALSE - engine is OFF
    //! @retval     TRUE  - engine is ON
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetEngineOn( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get core ecu new start info
    //! @retval     FALSE - Ecu has done a soft restart
    //! @retval     TRUE  - Ecu has done a new start
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreEcuNewStart( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the cycle time in ms
    //! @return     Ecu cycle time in ms
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetCycleTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the configured maximum execution time for app
    //! @return     configured max execution time[ms]
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetMaxExeTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the offset time for app
    //! @return     configured start offset time[ms]
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetOffsetTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the controller time in ms
    //! @return     Ecu time in ms
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return system time
    //! @note       One centralized time for system timeouts/synch, low precision
    //! @return     system time[ms]
    //! @created    19.03.2025         HYDAC/THU
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetSysTime( TVoid );
    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the engine time in s
    //! @return     Engine time in seconds
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetEngineTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set engine time in s
    //! @param[in]  u32TimeSec - engine time in seconds
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreSetEngineTime( TUint32 u32TimeSec );


    #if defined(COMPILER_SWITCH_RTC) && defined(COMPILER_SWITCH_TAR_HW)

        //--------------------------------------------------------------------------------------------------
        //! @brief      Sets the date and time of the real time clock
        //! @param[in] u8Seconds         -  Seconds (0..59)
        //! @param[in] u8Minutes         -  Minutes (0..59)
        //! @param[in] u8Hours           -  Hours (0..23)
        //! @param[in] u8Days            -  Days (1..31)
        //! @param[in] u8Months          -  Months (1..12)
        //! @param[in] u8Years           -  Years (0..99)
        //! @retval    R_OKAY            -  everything fine
        //! @retval    R_BUSY            -  a get or set transfer is still ongoing, wait to be complete
        //! @retval    R_PARAMETER       -  Invalid address offset or length
        //! @retval    R_SUPPORT         -  The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreRTCSetDateTime( TUint8 u8Seconds, TUint8 u8Minutes, TUint8 u8Hours, TUint8 u8Days, TUint8 u8Months, TUint8 u8Years );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Gets the date and time of the real time clock
        //! @param[in/out] pcu8Seconds   -  Seconds (0..59)
        //! @param[in/out] pcu8Minutes   -  Minutes (0..59)
        //! @param[in/out] pcu8Hours     -  Hours (0..23)
        //! @param[in/out] pcu8Days      -  Days (1..31)
        //! @param[in/out] pcu8Months    -  Months (1..12)
        //! @param[in/out] pcu8Years     -  Years (0..99)
        //! @retval    R_OKAY            -  everything fine
        //! @retval    R_BUSY            -  a get or set transfer is still ongoing, wait to be complete
        //! @retval    R_PARAMETER       -  Invalid address offset or length
        //! @retval    R_SUPPORT         -  The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreRTCGetDateTime( TUint8* const pcu8Seconds, TUint8* const pcu8Minutes, TUint8* const pcu8Hours, TUint8* const pcu8Days, TUint8* const pcu8Months, TUint8* const pcu8Years );

    #endif //defined(COMPILER_SWITCH_RTC) && defined(COMPILER_SWITCH_TAR_HW)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Shut Down by Command - app goes into shutdown phase in next cycle
    //! @details    The shutdown sequence will only be triggered, after application is in the MAIN_APP_RUN-phase.\n
    //!             MAIN_APP_SHUT_DOWN(eAppShutDown) will be entered and then MATCH shutdown phases executed(storing error/DB lists).\n
    //!             If no exit condition occurs in shutdown(K30/K15 off, HW dependent hard powerdown/reset triggered by app) only a softreset
    //!             is executed and the following applies(exception see below):
    //!             - The app is restarted in vAppSafetyInit, vAppFixInit will not be executed again
    //!             - Timer/core variables will be reset
    //!             - Bootloader will not be entered
    //!             - safestate will not be reset
    //!             - driver init will not be executed again(BSP start up checks not executed again)
    //!             - application static/global variables are not reset(do this in appropriate startup/init phase)
    //!             - TTC5XX,TTC5X: safety pins cannot be reinitialized
    //!             If safestate was active after softreset on TTC3X a hard reset is triggered, resetting complete state.
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreShutDownByCommand( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Ecu power down switch(hard shutdown of the ECU if supported)
    //! @details    HW dependent behavior:
    //!             - TTC5XX/TTC7x:
    //!                        - if K15=OFF: immediate shutdown(shutdown phase not [further] executed)
    //!                        - if K15=ON: similar behavior to \ref vCoreShutDownByCommand(shutdown phase executed after APP_RUN)
    //!             - TTC3X/TTC5X:
    //!                        - if K15=OFF: immediate shutdown(shutdown phase not [further] executed)
    //!                        - if K15=ON: hard reset, resetting complete state(shutdown phase executed after APP_RUN)
    //!             - TTC2XXX:
    //!                        - if K15=OFF: immediate shutdown(shutdown phase not [further] executed)
    //!                        - if K15=ON and boK15ForceDown=TRUE(\ref eCoreConfigK15OffBehavior), then immediate shutdown occurs and
    //!                             wakeup via K15 requires turning it OFF and ON again
    //!                        - if K15=ON and boK15ForceDown=FALSE(default): immediate reset(shutdown phase not [further] executed)
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreEcuPowerDown( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Ecu Power Down
    //! @retval     FALSE - ECU is on
    //! @retval     TRUE  - ECU is OFF (Down)
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetEcuPowerDown( TVoid );

#ifdef COMPILER_SWITCH_FORCED_SHUTDOWN

    //--------------------------------------------------------------------------------------------------
    //! @brief      Trigger ECU shutdown. Complete shutdown occurs even if K15 is on
    //! @details    The shutdown sequence will only be triggered, after application is in the MAIN_APP_RUN-phase.\n
    //!             MAIN_APP_SHUT_DOWN(eAppShutDown) will be entered and then MATCH shutdown phases executed(storing error/DB lists).\n
    //!             TTC2xxxHW: to start ecu with K15on again, K15 must be first off.\n
    //!                        Wakeup via Pin or CAN is possible
    //!             PC-Simulation: just exits simulation exe after shutdown.\n
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreEcuForceShutdown( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Shutdown with forced K15 off(\ref vCoreEcuForceShutdown) used
    //! @return     TRUE = forced shutdown requested, FALSE = normal shutdown
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetForcedShutdown( TVoid );


#endif // COMPILER_SWITCH_FORCED_SHUTDOWN

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get safe memory (can call if the phase is < ECU_APP_RUN )
    //! @warning    allocated memory area is currently not set to defined value in case of soft reset
    //! @param[in]  u16Size  - Needed RAM space
    //! @param[in]  cpchTyp  - Object type (NULL save)
    //! @param[in]  cpchObj  - Object name (NULL save)
    //! @retval              - !NULL - fine (returns a pointer to the allocated memory)
    //! @retval              -  NULL - can't get memory
    //--------------------------------------------------------------------------------------------------
    extern TVoid* pvCoreGetMemory( TUint16 u16Size, const TChar* cpchTyp, const TChar* cpchObj );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the used memory back
    //! @return     Used memory in byte
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetMemoryUsedSpace( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the memory back
    //! @return     Total memory in byte
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetMemoryTotalSize( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief    Give the nvmem consistent status
    //! @param     pboSta - *pboSta=TRUE  -> the NvMem is in use by match
    //!                   - *pboSta=FALSE -> the NvMem isn't in use by match (the data are reseted, new or invalid)
    //! @retval   R_OKAY         - the date from *pboSta is valid
    //! @retval   R_PHASE        - the function call to early
    //! @retval   R_NULL_POINTER - the parameter is a null pointer
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmIsConsistent( TBoolean *pboSta );

    //--------------------------------------------------------------------------------------------------
    //! @brief    Give the NvMem status
    //! @retval   R_OKAY        - everything fine, driver is idle
    //! @retval   R_BUSY        - a read or a write operation is ongoing, driver is busy
    //! @retval   R_UNKNOWN     - the module is not initialized
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmStatus( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief    NvMem Server Close
    //! @retval   R_OKAY        - everything fine
    //! @retval   R_BUSY        - NvMem server is busy or already closed
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmServerClose( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief    NvMem Server open
    //! @retval   R_OKAY         - everything fine
    //! @retval   R_INCONSISTENT - isn't closed before with eCoreNvmServerClose()
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmServerOpen( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief    Read from the NvMem e.g.
    //!
    //!            static TUint8 m_u8Phase = 0;   // reset in the eAppShutDown() - important for the soft reset
    //!
    //!             ERetVal eReadNvmTestString( TVoid )
    //!             {
    //!                 static TUint8 s_achData[6] = {'x', 'x', 'x', 'x', 'x', 0 };
    //!
    //!                 if( R_OKAY == eCoreNvmServerClose() ){ m_u8Phase++; }
    //!
    //!                 if( m_u8Phase == 1 )
    //!                 {
    //!                     if( R_OKAY == eCoreNvmStatus( ))
    //!                     {
    //!                         if( R_OKAY == eCoreNvmRead( 2000, 6, s_achData ) )
    //!                         {
    //!                             m_u8Phase++;
    //!                         }
    //!                     }
    //!                 }
    //!                 if( m_u8Phase == 2 )
    //!                 {
    //!                     if( R_OKAY == eCoreNvmStatus( ) )
    //!                     {
    //!                         if(  R_OKAY == eCoreNvmServerOpen() )
    //!                         {
    //!                             m_u8Phase = 0;
    //!                             return R_OKAY;
    //!                         }
    //!                     }
    //!                 }
    //!                 return R_BUSY;
    //!             }
    //! @param[in]  u32Address   - [NUM] NvMem-Address
    //! @param[in]  u32DataLen   - [NUM] Count a read bytes
    //! @param[out] pu8Byte      - [PTR] Pointer to data that specifies the input stream
    //! @retval     R_OKAY       - Take the command -> wait now until eCoreNvmStatus() give R_OKAY back
    //! @retval     R_BUSY       - Don't take the command. Nvm manager is full
    //! @retval     R_ADDRESS    - Invalid address offset or range
    //! @retval     R_UNKNOWN    - Other mistake
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmRead( TUint32 u32Address, TUint32 u32DataLen, TUint8 *pu8Byte );

    //--------------------------------------------------------------------------------------------------
    //! @brief    Write to NvMem  e.g
    //!             ERetVal eAppPreStart( TVoid )
    //!             {
    //!                 static TUint8 m_achData[6] = {'H', 'A', 'L', 'L', 'O', 0 }; // must be static or global
    //!                 static TUint8 m_u8Phase    = 0;
    //!
    //!                 if( R_OKAY == eCoreNvmServerClose() ){ m_u8Phase++; }
    //!
    //!                 if( m_u8Phase == 1 )
    //!                 {
    //!                     if( R_OKAY == eCoreNvmStatus( ))
    //!                     {
    //!                         if( R_OKAY == eCoreNvmWrite( FALSE, 2000, 6, m_achData ) )  // Check off - keep attention
    //!                         {                                                           // for free nvm space on that address
    //!                             m_u8Phase++;
    //!                         }
    //!                     }
    //!                 }
    //!                 if( m_u8Phase == 2 )
    //!                 {
    //!                     if( R_OKAY == eCoreNvmStatus( ) )
    //!                     {
    //!                         if(  R_OKAY == eCoreNvmServerOpen() )
    //!                         {
    //!                             m_u8Phase = 0;
    //!                             return R_OKAY;
    //!                         }
    //!                     }
    //!                 }
    //!                 return R_BUSY;
    //!             }
    //! @param[in]  boCheck    - [DEF] TRUE - Check the USER Addr-Range / FALSE - no check (able to overwrite db/fault/sys data)
    //!                                  the check is possible after the PreStart-Phase
    //! @param[in] u32Address - [NUM] NvMem-Addressee
    //! @param[in] u32DataLen - [NUM] Count a write bytes
    //! @param[in] pu8Byte    - [PTR] Pointer to data that specifies the output stream
    //! @retval    R_OKAY        - Take the command -> wait now until eCoreNvmStatus() returns R_OKAY
    //! @retval    R_BUSY        - Don't take the command. Nvm-Manager is full
    //! @retval    R_ADDRESS     - Invalid address offset or range
    //! @retval    R_USERADDRESS - No free address, given address range already used
    //! @retval    R_PHASE       - Called to early, boCheck=TRUE does not work before MAIN_APP_START_UP
    //! @retval    R_UNKNOWN     - Other mistake
    //! @note      Best case: The address should be after the last list address
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmWrite(  TBoolean boCheck, TUint32 u32Address, TUint32 u32DataLen, TUint8 *pu8Byte );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Give the Fault Record from index
    //! @param[in]  u8Idx (0..BSP_DIAG_MEM_REC_MAX)
    //! @param[out] pu32ErrCode - the MATCH Error-Code-Number
    //! @return     the record, or NULL if the index is out of Range
    //--------------------------------------------------------------------------------------------------
    extern const TBspFaultRec *cptCoreBspFaultRec( TUint8 u8Idx,TUint32 *pu32ErrCode );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Give the the count of stored 'Board Support Package' Faults
    //! @retval     R_OKAY
    //! @retval     R_BUSY
    //! @retval     R_TIMEOUT
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreGiveBspFaultCount( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Init the 'Board Support Package' Field in the RAM
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreBspFaultFieldInit( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Store the 'Board Support Package' Fault Field to the EEPROM
    //! @retval     R_OKAY
    //! @retval     R_BUSY
    //! @retval     R_TIMEOUT
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmStoreBspFaultField( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Sort the Bsp Fault Field
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreBspSortCopy( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return configured nvm size
    //! @retval     0       - error/or no nvmem configured
    //! @retval     other   - nvm size configured for app[bytes]
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreNvmSize( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get free ecu memory space (function is can called in the 'MAIN_APP_START_UP'-Phase or bigger)
    //! @param[out] pu16StartAdr - [NUM] First free NvMem-Address
    //! @param[out] pu16EndAdr   - [NUM] End NvMem-Address
    //! @retval     R_OKAY       - is okay
    //! @retval     R_PHASE      - the application phase is lesser as the 'MAIN_APP_START_UP-Phase'
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreNvmFreeSpace( TUint32 *pu32StartAdr, TUint32 *pu32EndAdr );



    //--------------------------------------------------------------------------------------------------
    //! @brief      Return configured nvm start address(offset for current application )
    //! @retval     U32_MAX - error
    //! @retval     other   - nvm start offset configured for app
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreNvmStartAddr( TVoid );


    //--------------------------------------------------------------------------------------------------
    //! @brief      License system initialization
    //! @pre        Call in MAIN_APP_PRE_START
    //! @param[in]  u8LicAmount - variable represents the amount of licenses, with a valid range of 0 to 3.
    //!                           If a parameter value greater than 3 is provided, it will be set to 3
    //! @param[in]  u32AddrNvm  - NVMem address for storing the keys
    //! @retval     R_OKAY      - Init successful
    //! @retval     R_MEMORY    - memory insufficient
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreLicInit( TUint8 u8LicAmount, TUint32 u32AddrNvm );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Register license for ECU, Toolbox etc.
    //! @note       For license activation see eCoreLicActivation()
    //! @pre        Call in MAIN_APP_PRE_START
    //! @param[in]  u8LicNo           - License number (0-63)
    //! @param[in]  cau16Id           - License identifier(s)
    //! @param[in]  u8IdSize          - Size of cau16Id
    //! @param[in]  pfu32LicAlgmDfltm - Algorithm for the generation of license keys \n
    //!                 NULL = Default algorithm:
    //! <pre>
    //!                 TUint32 u32LicAlgmDflt( TUint32 u32MagicNo )
    //!                 {
    //!                    #ifdef COMPILER_SWITCH_TAR_HW
    //!                      TUint32 u32Key;
    //!                      TUint32 u32EcuSerNo = (TUint32)atol( ptCoreVerInfo()->achEcuSerNo );
    //!                      TUint32 u32VehSerNo = (TUint32)atol( ptCoreVerInfo()->achVehSerNo );
    //!                      u32Sum = (u32EcuSerNo ^ u32MagicNo) ^ (~u32VehSerNo);
    //!                      if(u32Key == 0){ u32Key = 1; }
    //!                      return u32Key;
    //!                    #else
    //!                      return u32CoreLicAlgmDfltPc( u32MagicNo ); // for the software (standard call for all PC algorithms)
    //!                    #endif
    //!                 }
    //! </pre>
    //! @param[in]  u32MagicNo       - Magic number for the algorithm
    //! @param[in]  pfu32IdFieldCrc  - Algorithm for the cau16Id double feld crc. (NULL = default algom.)
    //! @param[in]  cpu32KeyInFlash  - !NULL - Link to the 'FactorySetting' variable (the variable must be static or global)
    //!                                         (Avoiding loss of licenses due to NVmem aborts/problems), \n
    //!                              - NULL - Don't use the 'FactorySetting' connection
    //!
    //! @details    Example: \n
    //!     eCoreLicReg( 20, m_cau16Id, 3, NULL, 0, &gDb_tFlash.u32LicenseCode ); // Use also the FactorySetting from a DB-List (recommendation RAM-List)
    //! @retval     R_OKAY              - registration successful
    //! @retval     R_MEMORY            - memory insufficient
    //! @retval     R_CONFIG            - configuration wrong
    //! @retval     R_NOT_INITIALIZED   - license system not initialized
    //! @retval     R_RANGE             - license to register is out of range
    //! @retval     R_CHECKSUM          - checksum wrong
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreLicReg( TUint8 u8LicNo,
                                const TUint16 cau16Id[],
                                TUint8 u8IdSize,
                                TUint32 (*pfu32LicAlgmDfltm)( TUint32 u32MagicNo ),
                                TUint32 u32MagicNo,
                                TUint32 (*pfu32IdFieldCrc)( TVoid ),
                                const TUint32 *cpu32KeyInFlash );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Activate the license
    //! @note       Deactivates the license if the passed key is invalid
    //! @param[in]  u8LicNo             - License number (0-63)
    //! @param[in]  u32LicKey           - License key
    //! @retval     R_OKAY              - Activation successful
    //! @retval     R_NOT_INITIALIZED   - License system is not initialized
    //! @retval     R_NOT_REGISTRY      - License is not registered
    //! @retval     R_PHASE             - Function call is to early, accept main phase it MAIN_APP_START_UP or bigger
    //! @retval     R_INCONSISTENT      - Key isn't correct
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreLicActivation( TUint8 u8LicNo, TUint32 u32LicKey );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check the license activation
    //! @param[in]  eLicType            - License type
    //! @param[in]  u16LicId            - License Identifier
    //! @retval     R_OKAY              - License is activated
    //! @retval     R_NOT_INITIALIZED   - License system is not initialized
    //! @retval     R_NOT_REGISTRY      - License is not registered
    //! @retval     R_INCONSISTENT      - License is registered, but the key isn't valid
    //! @retval     R_CHECKSUM          - Wrong checksum
    //! @retval     R_PHASE             - Function call is to early, accept main phase MAIN_APP_START_UP or bigger
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreLicCheck( ELicType eLicType, TUint16 u16LicId );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Default login algorithms for the license process - for all pc tool boxen
    //! @param[in]  u32MagicNo
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreLicAlgmDfltPc( TUint32 u32MagicNo );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the license (bit) status
    //! @param[in]  u8LicNo             - License number (0-63)
    //! @retval     R_OKAY              - License is activated
    //! @retval     R_NOT_INITIALIZED   - License system is not initialized
    //! @retval     R_NOT_REGISTRY      - License is not registered
    //! @retval     R_INCONSISTENT      - License is registered, but the key isn't valid
    //! @retval     R_CHECKSUM          - Wrong checksum
    //! @retval     R_PHASE             - Function call is to early, accept main phase MAIN_APP_START_UP or bigger
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreGetLicStatus( TUint8 u8LicNo );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the license register with status of all licenses(64 bit)
    //! @retval     u64 bit mask, bits for activated licenses are set to 1(->eCoreGetLicStatus)
    //--------------------------------------------------------------------------------------------------
    extern TUint64 u64CoreGetLicRegister( TVoid );

    #ifdef COMPILER_SWITCH_INTERNAL_FLASH_ACCESS

        //--------------------------------------------------------------------------------------------------
        //! @brief      Write on flash sector (normal sector size: 128 Bytes)
        //! @note I     To write a sector, it must first be deleted. See eCoreEraseSectorToFlash(..)
        //! @note II    To read the value from the hw flash, use an pointer (e.g TUint8 *pu8Data = 0xCBC000;)
        //! @note III   To simulate reading in the pc simulation, please use the following function: eCoreSimFlashRead(..)
        //! @param[in]  u32AdrPage  - flash address (e.g 0xCBC000)
        //! @param[in]  pu16Data    - data field
        //! @retval     R_OKAY      - is okay
        //! @retval     R_BUSY      - busy
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreWriteSectorToFlash( TUint32 u32AdrPage, TUint16 *pu16Data );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Erase on flash sector (128 Bytes)
        //! @note       See eCoreWriteSectorToFlash(..)
        //! @param[in]  u32AdrPage  - flash address (e.g 0xCBC000)
        //! @retval     R_OKAY      - is okay
        //! @retval     R_BUSY      - busy
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreEraseSectorToFlash( TUint32 u32AdrPage );

    #endif


    #ifdef COMPILER_SWITCH_EXTERNAL_FLASH_ACCESS

        //--------------------------------------------------------------------------------------------------
        //! @brief     Initializes the flash driver
        //! @retval    R_OKAY         - Everything fine
        //! @retval    R_BUSY         - Driver is busy, last operation is still ongoing
        //! @retval    R_SUPPORT      - The type of the flash chip is not supported
        //! @retval    R_UNKNOWN      - Problems
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreFlashExtGetInit( TVoid );

        #ifdef COMPILER_SWITCH_TAR_PC

            //--------------------------------------------------------------------------------------------------
            //! @brief      Create an external flash, if a simulation file doesn't exist (the flash-file)
            //! @param[in]  u32DataLen     Data length
            //! @retval     R_OKAY         - everything fine
            //! @retval     R_NOACT        - file is there
            //--------------------------------------------------------------------------------------------------
            extern ERetVal eCoreFlashExtCreateIfNoExists( TUint32 u32DataLen );

        #endif

        //--------------------------------------------------------------------------------------------------
        //! @brief     Returns the status of the last flash operation
        //! @retval    R_OKAY         - everything fine
        //! @retval    R_BUSY         - Driver is busy, last operation is still ongoing
        //! @retval    R_SUPPORT      - The flash module has not been initialized
        //! @retval    R_UNKNOWN      - Problems
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreFlashExtGetStatus ( TVoid );

        //--------------------------------------------------------------------------------------------------
        //! @brief     Erases one block in the external flash
        //! @param     u32Offset      - Flash memory offset (beginning of block)
        //! @retval    R_OKAY         - everything fine
        //! @retval    R_BUSY         - Driver is busy, last operation is still ongoing
        //! @retval    R_PARAMETER    - Invalid block offset
        //! @retval    R_SUPPORT      - The flash module has not been initialized
        //! @retval    R_UNKNOWN      - Problems
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreFlashExtBlockErase ( TUint32 u32Offset  );

        //--------------------------------------------------------------------------------------------------
        //! @brief     Read the external flash (PC:the flash-file)
        //! @param[in] u32Offset      Flash memory offset (0 .. (0x800000U-1))
        //!                           pc: internal calc: (u32Address > 1000) => u32Address/1000 skip the program code
        //! @param[in] u32DataLen     Data length
        //! @param[in] pu8Data        Read field, field musst be that big as the data length
        //! @retval    R_OKAY         - everything fine
        //! @retval    R_BUSY         - Last operation of flash module is still in progress
        //! @retval    R_PARAMETER    - Invalid address offset or length
        //! @retval    R_NULL_POINTER - Parameter data is a NULL pointer
        //! @retval    R_SUPPORT      - The flash module has not been initialized
        //! @retval    R_UNKNOWN      - Unkown problems
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreFlashExtRead ( TUint32 u32Offset, TUint32 u32DataLen, TUint8 *pu8Data );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Write to the emulated external flash (the flash-file)
        //! @param[in]  u32Offset     internal calc: (u32Address > 1000) => u32Address/1000 skip the program code
        //! @param[in]  u32DataLen     Data length
        //! @param[out] pu8Data        Write field, field musst be that big as the data length
        //! @retval     R_OKAY         - everything fine
        //! @retval     R_UNKNOWN      - Problems mit the Emulations file
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreFlashExtWrite( TUint32 u32Offset, TUint32 u32DataLen, TUint8 *pu8Data );

    #endif



    #ifdef COMPILER_SWITCH_TAR_PC

        //--------------------------------------------------------------------------------------------------
        //! @brief  Set handling of pvCoreGetMemory in vAppRun(Only for PC simulation)
        //! @param  boSupress   - TRUE: calling pvCoreGetMemory in vAppRun does NOT cause DEBUG_PHASE \n
        //!                       FALSE[Dflt]: pvCoreGetMemory in vAppRun triggers DEBUG_PHASE
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimSuppressMemDebugPhase( TBoolean boSuppress );

        //--------------------------------------------------------------------------------------------------
        //! @brief      The application don't run in a thread[CPU=5%], the application call now in the main[CPU=25%]
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimAppCodeCallInMainFct( TVoid );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Set sleep time if app is run in main task to lower cpu utilization[default=0ms]
        //! @warning    Do not set!=0 unless idle time is acceptable for Application
        //! @param      u8Sleep     [ms] Sleep time in each cycle
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimAppCodeSleepTime( TUint8 u8Sleep );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Show the core use the main mode (is set with the vCoreSimAppCodeCallInMainFct()-Fkt)
        //! @retval     TRUE  - application is run in the main-mode
        //! @retval     FALSE - application is run in a thread
        //--------------------------------------------------------------------------------------------------
        extern TBoolean boCoreGetSimAppCodeCallInMainFct( TVoid );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Set the ecu time [only for the PC-VERSION]
        //! @param[in]  u32TimeMs  - time [ms]
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimSetTime( TUint32 u32TimeMs );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Deactive the database shared by memory access  (Default: Access is there)
        //! @note       Function musst call in 'vAppTestStart()'-Phase
        //! @retval     R_OKAY
        //! @retval     R_PHASE
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreSimDbShaMemDeactive( TVoid );

        //--------------------------------------------------------------------------------------------------
        //! @brief     Read the emulate flash (the falsh-file)
        //! @param[in] u32Address     internal calc: (u32Address > 1000) => u32Address/1000 skip the program code
        //! @param[in] u32DataLen     Data length
        //! @param[in] pu8Data        Read field, field musst be that big as the data length
        //! @retval    R_OKAY         - everything fine
        //! @retval    R_UNKNOWN      - Problems mit the Emulations file
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreSimFlashRead ( TUint32 u32Address, TUint32 u32DataLen, TUint8 *pu8Data );

        //--------------------------------------------------------------------------------------------------
        //! @brief      This function allows the integration of a function into the framework, which is called during each task cycle,
        //              always in the waiting phase in step mode. The function call occurs before the core, including the application run.
        //!             NOTE1: The function callback can always be overridden, to disable this, simply us vCoreSimStepModeFct( NULL).
        //!             NOTE2: The setting is soft reset (K15=OFF) stable.
        //! @param[in]  eMainPhase - give the MainPhase
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimStepModeWaitFct( TVoid (*pfvCoreSimStepModeFct)( EMainPhase eMainPhase ) );

        //--------------------------------------------------------------------------------------------------
        //! @brief      This function allows the integration of a function into the framework, which is called during each task cycle,
        //              always for an new step in step mode. The function call occurs after the core, including the application run
        //!             NOTE1: The function callback can always be overridden, to disable this, simply us vCoreSimStepModeFct( NULL).
        //!             NOTE2: The setting is soft reset (K15=OFF) stable.
        //! @param[in]  eMainPhase - give the MainPhase
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreSimStepModeNextFct( TVoid (*pfvCoreSimStepModeFct)( EMainPhase eMainPhase ) );

    #endif // COMPILER_SWITCH_TAR_PC



    #ifdef COMPILER_SWITCH_ENV_CDS
        extern TBloLoopStep g_tBloLoopStep;         //!< @globvar set the block loop steps for the block init
    #endif
    #ifdef COMPILER_SWITCH_ENV_CEN
        extern const TBloLoopStep g_ctBloLoopStep;  //!< @globvar set the block loop steps for the block init
    #endif

    extern TCoreInp gCore_tInp;                     //!< @globvar create by the PDT [Block-Information Set]
    extern TCoreOut gCore_tOut;                     //!< @globvar create by the PDT [Block-Information Set]






#endif // __ITFCORE__
