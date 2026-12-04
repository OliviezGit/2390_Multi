//**************************************************************************************************
/*!
@file       main_cen.c
@brief      MATCH MAIN
@see        open
@created    25.04.2018  HYDAC/NJP
*/
//**************************************************************************************************

#include <autoconfig.h>
#include <ItfCore.h>
#include <ItfAppCode.h>

TTimStatistic g_tStatistic = { 0, 0, U32_MAX, U32_MIN, 0, MAIN_SAFETY_PRE_START, 0, FALSE, FALSE };

EMainPhase    g_ePhase     = MAIN_CORE_DEBUG;

//--------------------------------------------------------------------------------------------------
//! @brief      Main Prepare Loop Internal
//! @created    05.01.2020          HYDAC/MOR
//!       -#    10.04.2024          HYDAC/CDA add vCoreLibTabAccAdding
//--------------------------------------------------------------------------------------------------
EXPORT TVoid vCoreMainPrepareLoopInternal( TVoid )
{
    vCoreMainStart( &gApp_tCfg, &gVer_tInf );

    vCoreLibTabAdding( g_atObjTab, g_u16ObjTabMax );

    vCoreTestStart( vAppTestStart, vAppTestEnd );

    vCoreInitEcuStatisticTim( u16CoreGetCycleTime(), 100, &g_tStatistic );

    vCoreFixInit( vAppFixInit );
}

//--------------------------------------------------------------------------------------------------
//! @brief      Trigger One Cylce
//! @created    05.01.2020          HYDAC/MOR
//--------------------------------------------------------------------------------------------------
EXPORT TVoid vCoreMainTriggerOneCycle( TVoid )
{
    vCoreMain(  &g_ePhase,              // [show] Phase information
                                        //          -> show the current core phase
                vLibRegistry,           // [ones] Registry of blocks/signal/protocol types
                                        //          -> auto code connection
                vAppAutoLibTable,       // [ones] Project announcement of the objects and blocks
                vAppSafetyInit,         // [cyc]  Application "Safety Init"
                                        //          -> factory setting available and safety pin setting functions can be used
                eAppPreStart,           // [cyc]  Application "Pre-Start"
                                        //          -> safety and fixed pins, BLO_ADC/DAC (only with fixed pins) available
                                        //             - need 3 task cycle to be here
                eAppStartUp,            // [cyc]  Application "Start Up" phase
                                        //          -> load the Db-Opt-List's, the fault stack and system sector
                                        //             option pin's, VER, BLO-ERR/EXC/CBUS/CBUF/CSND/CRCV available
                                        //            - need ca. 120 task cycle to be here
                                        //          -> Can msg. send is possible / Can msg. receive is not possible (->eAppInit)
                vSetAppVersion,         // [ones] Set application software version information
                                        //          -> only for setting the application version numbers
                                        //             - need ca. 121 task cycle to be here
                vGetVersionInfo,        // [ones] Output of version information
                                        //          -> to send an custom made application version report to the services tool
                                        //             - need ca. 121 task cycle to be here
                eAppInit,               // [cyc]  Application "Initialization" phase
                                        //          -> load all DB-List's, all other block including the block pins's are available
                                        //             - need ca. 180 task cycle to be here
                                        //           -> Can msg. receive is possible
                vAppRun,                // [cyc]  Application "Run" phase
                                        //          -> Machine run part
                                        //             - need ca. 181 task cycle to be here
                eAppShutDown );         // [cyc]  Application "Shut Down" phase
                                        //          -> after K15 switch to off (denouncing  time -  power off detection time)
                                        //             save the DB-MEM-List's, the fault stack and the system sector
                                        //             - need ca. 100-x task cycle from the K15=OFF-Switch to exit

#ifdef COMPILER_SWITCH_TAR_PC
     vCoreTestEnd( );
#endif	
}
