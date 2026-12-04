//**************************************************************************************************
/*!
@file       SysCode.c
@brief      Configuration of System information/SystemManager(components) via Code
@details    Use this to overwrite MainCore/InitTask hooks or set/overwrite linker variables
@see        open
@created    21.03.2022  HYDAC
*/
//**************************************************************************************************
#include <autoconfig.h>
#include <ItfTypes.h>
#include <ItfCoreBoard.h>


#ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX


#ifdef COMPILER_SWITCH_TAR_HW


#include "TtError.h"

// example for setting up TcpIP [task] with define "USE_ETHERNET"
#ifdef COMPILER_SWITCH_ETHBUS
//#define USE_ETHERNET
#endif // COMPILER_SWITCH_ETHBUS


#ifdef USE_ETHERNET
#define TCPIP_TASK_PRIO (15U)
#include "TcpIp.h" /* set-up for TCP/IP stack */
#endif //USE_ETHERNET

/***********************************************************************************************************************
 * Definitions
 **********************************************************************************************************************/


/***********************************************************************************************************************
 * Main Function Hooks
 **********************************************************************************************************************/

#pragma section ".CPU0.text.app.hooks" ax

void MainCore0Hook(void)
{
    // example for deactivating startup tests
    // vCoreDeactStartUpTests();

    // example for activating global error register handling
    // vCoreSetGlobalErrRegHandling(TRUE);

#ifdef USE_ETHERNET
    // Initialize Ethernet switch
    if (TcpIpHwInit() == TT_FALSE)
    {
        // Do nothing if switch init failed -> would be stuck here
        while (1)
        {
        }
    }
#endif //USE_ETHERNET

#ifdef COMPILER_SWITCH_ECU_TTC2038
    // workaround for TTC2000-13013 : Violation of 2.5V reference voltage check causing safe state on TTC 2038
    // loop adds ~100ms delay to startup
    // can be removed if conditions for the error situation do not apply
    volatile TUint32 vu32I;
    //lint -esym(850,vu32I )
    for( vu32I=0;vu32I<2100000U; vu32I++ )
    {
        vu32I *=2;
        vu32I /=2;
    }
#endif
}

#pragma section

/***********************************************************************************************************************
 * InitTask Hooks
 **********************************************************************************************************************/

#pragma section ".CPU0.text.app.hooks" ax

TtErrorType InitTaskHookCore0(void)
{
#ifdef USE_ETHERNET
    sint32 tcpIpError;

    // Create TCP/IP stack task, currently(V0.3.0 ethernet lib) only Core0
    tcpIpError = TcpIpTaskCreate(TCPIP_TASK_PRIO);

    return (tcpIpError != 0) ? TT_E_NOT_OK : TT_E_OK;
#else
    return TT_E_OK;
#endif
}
#pragma section


// if LFS is supported and activated in project.mk
#ifdef CORE_LFS_FEATURE_ACTIVE

#include <ItfCoreLfsClient.h>

#ifdef COMPILER_SWITCH_ECU_TTC2390
#pragma section ".CPU0.text.app.hooks" ax

TtErrorType InitTaskHookCore3(void)
{
#ifdef CORE_LFS_FEATURE_ACTIVE
    if( R_OKAY == eCoreLfsStartServer() )
    {
        return TT_E_OK;
    }
    else
    {
        return TT_E_NOT_OK;
    }
#else
    DEF_SYM(LFSTASK_STACK_SIZE_BYTES, 0x0); // no stack needed if LFS is not used
    return TT_E_OK;
#endif
}
#pragma section
#endif // COMPILER_SWITCH_ECU_TTC2390
#endif // CORE_LFS_FEATURE_ACTIVE




#pragma section ".CPU0.text.app.hooks" ax
TVoid vCanWakeupConfigHook( TVoid )
{
    // example overriding hook to configure can wakeup
//    const TCanWakeupMessage tCanWakeup =
//    {
//        .boIdExtended = TRUE,           //!< TRUE:=Extended CAN ID, FALSE:=Standard CAN ID
//        .u32Id = 0x123456,              //!< CAN-ID to match
//        .u32IdMask = 0x0,               //!< Mask for the CAN ID, set every bit to 0 for bits in u32Id that have to be matched
//        .boUseDataMask = FALSE,         //!< TRUE:=DLC/Datamask to be matched against received frame,FALSE:=only ID checked
//        .u8Dlc = 1,                     //!< Data length code
//        .au8DataMask = {0,0,0,0,0,0,0,0} //!< Data mask, match if at least one set bit in data mask matches received msg data
//    };
//    eCoreCanWakeupEnable( CAN_RATE_250K, &tCanWakeup ); // specific messages cause wakeup
//    eCoreCanWakeupEnable( CAN_RATE_250K, NULL ); // all Messages cause wakeup
}
#pragma section


// example for overriding app stack sizes
// DEF_SYM(APPTASK_Alpha_STACK_SIZE_BYTES, 0x400); // override default stack size for App "Alpha"

#endif // COMPILER_SWITCH_TAR_HW


#endif // COMPILER_SWITCH_PLATFORM_TTC2XXX
