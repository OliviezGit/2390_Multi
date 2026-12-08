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
#include "UDS/UdsMngt.h"
#include "UDS/UdsDatasetWrite.h"
#include "UDS/ReadHardwareInfo.h"

//--------------------------------------------------------------------------------------------------
// Define global variables here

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

    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppTestStart++;
	// Print an info message
	vPrint("AppCode.c vAppTestStart entered\n");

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

    /* Increment the life byte */
	gDb_tRamGeneralApp1_1.u8LifeByteAppFixInit++;
	/* Print an info message */
	vPrint("AppCode.c vAppFixInit entered\n");
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Safety Initialization
//!             Initialize the safety pins.
//!             See the "Safety Critical Pin Configuration" chapter in the Safety Manual.
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppSafetyInit( TVoid )
{
    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppSafetyInit++;
	// Print an info message
	vPrint("AppCode.c vAppSafetyInit entered\n");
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

    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppPreStart++;
	// Print an info message
	vPrint("AppCode.c eAppPreStart entered\n");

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
    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppStartUp++;
	// Print an info message
	vPrint("AppCode.c eAppStartUp entered\n");
    return eDatasetAppStartUp();
}

//--------------------------------------------------------------------------------------------------
//! @brief      Set the application software version
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vSetAppVersion( TVoid )
{
    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteSetAppVersion++;
	// Print an info message
	vPrint("AppCode.c vSetAppVersion entered\n");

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

    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteGetVersionInfo++;
	// Print an info message
	vPrint("AppCode.c vGetVersionInfo entered\n");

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

     // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppInit++;
	// Print an info message
	vPrint("AppCode.c eAppInit entered\n");

    // Turn on the engine time. Enable time tracking for error lists.
    vCoreSetEngineOn(TRUE);
    vUdsMngtInit();
    vDatasetAppInit();
    vUdsDatasetReadReset();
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

    // Increment the life byte
    gDb_tRamGeneralApp1_1.u8LifeByteAppRun++;
    // Print an info message
    vPrint("AppCode.c vAppRun entered\n");



    vDatasetAppRun();
    vUdsMngtRun();
    // Invalidate remote diagnostic copies before an outstanding write is collected.
    vUdsDatasetReadRun();
    vUdsDatasetWriteRun();
    if (boUdsDatasetWriteAllowsCalibrationUse() != TRUE)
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

    // Increment the life byte
    gDb_tRamGeneralApp1_1.u8LifeByteAppShutDown++;
    // Print an info message
    vPrint("AppCode.c eAppShutDown entered\n");


    const ERetVal eDataset = eDatasetAppShutDown();
    const ERetVal eWrite = eUdsDatasetWriteShutdown();
    vUdsDatasetReadReset();
    vUdsMngtShutdown();
    if ((eDataset == R_BUSY) || (eWrite == R_BUSY))
    {
        return R_BUSY;
    }
    return (eDataset != R_OKAY) ? eDataset : eWrite;
}

//--------------------------------------------------------------------------------------------------
//! @brief      Application Test End - used only for Python unit tests
//! @created    2023/09/30 HYDAC Software GmbH
//--------------------------------------------------------------------------------------------------
TVoid vAppTestEnd( TVoid )
{
    // Increment the life byte
	gDb_tRamGeneralApp1_1.u8LifeByteAppTestEnd++;
	// Print an info message
	vPrint("AppCode.c vAppTestEnd entered\n");
}
