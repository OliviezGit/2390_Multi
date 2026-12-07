//**************************************************************************************************
/*!
@file       AppCode.c
@brief      This file is the starting point for the application program.
            Enter the application program code here.

  This file contains the functions for each application phase:
  1. phases for initializing the application.
  2. the main phase: vAppRun(), it is executed cyclically.
  3. the eAppShutDown() phase which is triggered by K15 (ignition off).
  For details see the "C0_C\_doc\Software_Frame.pdf" file.

@created    2023/09/30 HYDAC Software GmbH
*/
//**************************************************************************************************
//
// Default function header includes
// Include any other required headers here, e.g. <App_CanSigRec.h>.
#include <string.h>
#include <ItfGlobal.h>            // global MATCH defines
#include <ItfCoreCan.h>           // CAN interface
#include <ItfCoreLib.h>           // general MATCH block and protocol interface
#include <ItfBasOut.h>            // basic output to debug console
#include <ItfBasMath.h>           // basic mathemathic interface

#include <ItfAppCode.h>           // interface to the MATCH phases
#include <AppCode.h>              // custom includes
#include "Dataset/Dataset.h"
#include <App_Db.h>
#include <Cfg_PtcUds.h>
#include <ItfPtcUds.h>

//--------------------------------------------------------------------------------------------------
// Define global variables here

static TBoolean m_boWarmResetRequested;
#if !defined(COMPILER_SWITCH_TAR_PC)
static TBoolean m_boUdsRun;

/* Port BMS_MultiC's reset classifier. BRBL stays disabled pending qualification. */
static TBoolean boUdsWarmResetRequest(TUint16 u16ServiceId, const TUint8 *pcu8Data,
    TUint16 u16DataLen)
{
    TUint16 u16PayloadLen = u16DataLen;

    // Only ECUReset with readable data can select the softReset subfunction.
    if ((u16ServiceId != UDS_SID_ECU_RESET) || (pcu8Data == NULL))
    {
        return FALSE;
    }
    // Skip a leading SID so that both stack payload conventions are classified alike.
    if ((u16PayloadLen == 2U) && (pcu8Data[0] == (TUint8)UDS_SID_ECU_RESET))
    {
        ++pcu8Data;
        --u16PayloadLen;
    }

    // $11 $83 is the same softReset with the positive response suppressed.
    return ((u16PayloadLen == 1U) &&
        ((pcu8Data[0] & 0x7FU) == (TUint8)UDS_LEV_ER_SW_RESET)) ? TRUE : FALSE;
}

static EUdsResponseCode eUdsCondition(TUint8 cu8Instance, TUint16 u16ServiceId,
    TUint8 au8Data[], TUint16 u16DataLen)
{
    TBoolean boWarmReset;
    EUdsResponseCode eResponse = UDS_COM_PR;
    if (cu8Instance != UDS_IDX_PtcUds)
    {
        return UDS_COM_CNC;
    }
    boWarmReset = boUdsWarmResetRequest(u16ServiceId, au8Data, u16DataLen);
    if (u16ServiceId == UDS_SID_SECURITY_ACCESS)
    {
        eResponse = UDS_COM_SAD;
    }
    else if (u16ServiceId == UDS_SID_DIAGNOSTIC_SESSION_CONTROL)
    {
        eResponse = UDS_COM_CNC;
    }
    else if ((boWarmReset == TRUE) &&
        ((m_boUdsRun != TRUE) || (boDatasetAppWarmResetAllowed() != TRUE)))
    {
        eResponse = UDS_COM_CNC;
    }
    if (m_boUdsRun == TRUE)
    {
        m_boWarmResetRequested = ((boWarmReset == TRUE) && (eResponse == UDS_COM_PR)) ? TRUE : FALSE;
    }
    return eResponse;
}
#endif

TBoolean boUdsMngtWarmResetRequested(TVoid)
{
    return m_boWarmResetRequested;
}

//--------------------------------------------------------------------------------------------------

//example to link variable to DLMU:
// #pragma section ".bss_dlmu" awB 4
// TUint8 g_au8DlmuBss[1023];
// #pragma section

//--------------------------------------------------------------------------------------------------
//! @brief      Application Test Start      the function is exclusively for PC simulation, mainly unit tests
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppTestStart( TVoid )
{
    #ifdef COMPILER_SWITCH_TAR_PC
    //vCoreSimAppCodeCallInMainFct( );
    //vCoreSimSuppressEcuLogic( );
    //ePrintShellOpenFile( "TEST_LOG.txt", TRUE );
    vPrintLinkToShell( TRUE, TRUE );

    //vPcCanClientInfoSuppress();
    //vPcCanClientRemove();
    //ePcCanClientSetNetName(0, "pink_panther" );


    #endif
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Fix Initialization
//!             Define the MATCH core initialization settings.
//!             E.g. the default behavior of the DB list.
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppFixInit( TVoid )
{
    //vCoreEventFaultStackActiv( FALSE );
    //vCoreDevelopmentFaultStackActiv( FALSE );

    //vPtcMstSelectDebugMode( PTC_MST_MODE_FIRST_TIME ); // the Debug console shows the vPrint output over CAN shortly
    //vPtcMstLockUntilLogin( NULL, 0, FALSE );

    //DB load behavior settings
    //vCoreDbSetExtendableMode(FALSE);  // allow adding vars to end of existing databases while keeping old data[dflt=FALSE]
    //vCoreDbSetLoadFast(TRUE);        // don't check backup lists if primary list has no errors[dflt=TRUE]
    //vCoreDbSetLoadRangeCheck(FALSE); // don't check range of all DB vars during startup[dflt=TRUE]

}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Safety Initialization
//!             Initialize the safety pins.
//!             See the "Safety Critical Pin Configuration" chapter in the Safety Manual.
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppSafetyInit( TVoid )
{

}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Pre Start
//!             Phase for safety/fixed pin handling after ECU initialization.
//! @retval     R_OKAY  - the phase ends
//! @retval     !R_OKAY - this function is called again (refer to the ERetVal enumeration)
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
ERetVal eAppPreStart( TVoid )
{
    // example for manual ecu licensing before automatic configuration
//    #define LIC_EEPROM_ADR      3500    // nvmem addresse to store lic data, avoid overlap!
//    #define LIC_NUM_LICENSES    1       // number of licenses
//    #define LIC_SIZE_ECU        3       // size of ecu lic data(type, id, crc)
//    vCoreLicInit( LIC_NUM_LICENSES, LIC_EEPROM_ADR ); // Initialization of license system
//    static TUint16 s_au16EcuLicId[LIC_SIZE_ECU] = { LIC_HYDAC_ECU, 1, 0 }; // license type/id, 1 for ECU, needs to be at fixed address
//    s_au16EcuLicId[LIC_SIZE_ECU-1] = u16CalcCrcBlock( (LIC_SIZE_ECU-1)*sizeof(TUint16),
//                                                      (TUint8*)s_au16EcuLicId ); // crc over license ids
//    vCoreLicReg( 0, s_au16EcuLicId, LIC_SIZE_ECU, NULL, 0, NULL ); // register license at slot 0(ECU) with standard settings

    vDatasetAppTrapCheck();
    return R_OKAY;
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Start Up
//!             Phase for block and signal creation.
//! @retval     R_OKAY  - the phase ends
//! @retval     !R_OKAY - this function is called again(refer to the ERetVal enumeration)
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
ERetVal eAppStartUp( TVoid )
{
    return eDatasetAppStartUp();
}

//--------------------------------------------------------------------------------------------------
//! @brief      Set the application software version
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vSetAppVersion( TVoid )
{
    // Set application software version information
    TVerChapCom tAppVer = { 0,0,0,1, "2023/05/15", "00:00" };
    eCoreVersSetAppInfo( &tAppVer );

    // Set customer part data
    TVerAppSwNo tAppSw  = { "0000", "0000", "0000", "0000" };
    eCoreVersSetAppInfoExtended( "0123456789", &tAppSw, 2023 );
}

//--------------------------------------------------------------------------------------------------
//! @brief      Print the version information
//! @param      ptVer - Version input struct
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vGetVersionInfo( TVerInf *ptVer )
{
    // Version Information, this is an example of some available parameters of the TVerInf structure
    vPrint("-- APP-VERSION --");
    vPrint("EcuType: %s / %s-Version", cpchCoreEcuType(), cpchCoreEnvType() );
    vPrint("AppVer:  %d %d %d %d",     ptVer->tAppVersion.u8Major,
                                       ptVer->tAppVersion.u8Minor,
                                       ptVer->tAppVersion.u8Index,
                                       ptVer->tAppVersion.u16DevStp );
    vPrint("HcpBios: %d %d %d %d",     ptVer->tHcpBios.u8Major,
                                       ptVer->tHcpBios.u8Minor,
                                       ptVer->tHcpBios.u8Index,
                                       ptVer->tHcpBios.u16DevStp );
    //Need a pre load of the NVMEM
    vPrint("EcuInfo: LastTime:%lusec Err:%d",
                                       (TPriU32)(ptVer->tEcuMem.u32EcuLastRunTime/(TUint32)1000),
                                       ptVer->tEcuMem.u8RestartReaInfo );
    vPrint("--");
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Initialization
//!             Phase for signal, block and pin configuration and initialization.
//! @retval     R_OKAY  - vAppRun() will be entered next
//! @retval     !R_OKAY - this function is called again (refer to the ERetVal enumeration)
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
ERetVal eAppInit( TVoid )
{
    // Turn on the engine time. Enable time tracking for error lists.
    vCoreSetEngineOn(TRUE);
    m_boWarmResetRequested = FALSE;
#if !defined(COMPILER_SWITCH_TAR_PC)
    m_boUdsRun = FALSE;
    gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch =
        (TInt16)ePtcUdsConfigureBootloaderSwitch(UDS_BLSWITCH_MANUAL, FALSE, TRUE);
    gDb_tRamReturnValues.i16RetValUdsCallbacks =
        (TInt16)ePtcUdsSetConditionFunction(UDS_IDX_PtcUds, eUdsCondition);
    if ((gDb_tRamReturnValues.i16RetValUdsCallbacks != (TInt16)R_OKAY) ||
        (gDb_tRamReturnValues.i16RetValPtcUdsConfigureBootloaderSwitch != (TInt16)R_OKAY))
    {
        return R_BUSY;
    }
#endif
    vDatasetAppInit();
#if !defined(COMPILER_SWITCH_TAR_PC)
    m_boUdsRun = TRUE;
#endif
    return R_OKAY;
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Run
//!             Phase for the cyclic called application code
//!             Typically, the phase is terminated by K15/ignition off,
//!             core functions are also available for this purpose.
//! @param      ptCoreInp - Core Input Vector
//! @param      ptCoreOut - Core Output Vector
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppRun( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
{
    // The following two lines prevent warnings generated by lint code checking.
    AVOID_WARRNING(ptCoreInp);
    AVOID_WARRNING(ptCoreOut);

    vDatasetAppRun();
    if (boDatasetAppReady() != TRUE)
    {
        return;
    }
    // Business code may consume calibration only below this gate.
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Shut Down
//!             Phase for application shut down
//!             This phase starts after the vAppRun has been terminated by K15/ignition off.
//!             Store DB lists here or execute other cleanup tasks
//! @param      ptCoreInp - Core Input Vector
//! @param      ptCoreOut - Core Output Vector
//! @retval     R_OKAY  - the application ends
//! @retval     !R_OKAY - this function is called again (refer to the ERetVal enumeration)
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
ERetVal eAppShutDown( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
{
    // The following two lines prevent warnings from the Lint code check.
    AVOID_WARRNING(ptCoreInp);
    AVOID_WARRNING(ptCoreOut);

#if !defined(COMPILER_SWITCH_TAR_PC)
    m_boUdsRun = FALSE;
#endif
    return eDatasetAppShutDown();
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Test End - used only for Python unit tests
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppTestEnd( TVoid )
{

}
