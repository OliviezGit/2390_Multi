//**************************************************************************************************
/*!
@file       main_cen.c
@brief      MATCH MAIN
@see        open
@created    25.04.2018  HYDAC/NJP
*/
//**************************************************************************************************

#include <autoconfig.h>
#include <ItfTypes.h>

#ifdef COMPILER_SWITCH_TAR_PC
// entry point for simulation
#include <ItfCoreEcu.h>

TInt32 main( int argc, char **argv )
{
    TInt32 i32Ret;


    extern TEcuSys gEcu_tSys;
    extern TUint32 g_u32IoFileCrc;
    extern const TCanBusAccess gCan_catAppAcc[];
    extern const TPinInfo gPinInfo_ctAppPin;

    vCoreSetSysData( &gPinInfo_ctAppPin, &gEcu_tSys, &g_u32IoFileCrc, gCan_catAppAcc );

    if((i32Ret = i32CoreLoadApps()) != 0)
    {
        return i32Ret;
    }

    return i32CoreRunApps();
}

#else // COMPILER_SWITCH_TAR_PC

// nothing to do for HW
#endif // #else COMPILER_SWITCH_TAR_PC
