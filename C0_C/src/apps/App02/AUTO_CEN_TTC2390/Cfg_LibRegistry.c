//**************************************************************************************************
//! @crc        3589232626
//! @file       Cfg_LibRegistry.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App02
//! @AppId      ad534a8f-9603-42b3-96d4-130822002e62
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-07 15:41:08   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreLib.h>
#include <ItfCoreAllObj.h>

// GLOBAL VARIABLES ================================================================================
TUint16 g_u16EnuStdTypMax = (TUint16)STD_LIB_MAX;
TUint16 g_u16EnuBloTypMax = (TUint16)BLO_LIB_MAX;
TUint16 g_u16EnuSigTypMax = (TUint16)SIG_LIB_MAX;

//--------------------------------------------------------------------------------------------------
//! @brief      Lib Registry Ptd
//--------------------------------------------------------------------------------------------------
TVoid vLibRegistry( TVoid )
{

    // customer block's

    // customer signal's
    eCoreSigRegistry("SIG_DBO", SIG_DBO, cptSigDboVersionsInfo, boSigDboVersionCheck );
    eCoreSigRegistry("SIG_DEADTIM", SIG_DEADTIM, cptSigDeadTimVersionsInfo, boSigDeadTimVersionCheck );
    eCoreSigRegistry("SIG_DELAY", SIG_DELAY, cptSigDelayVersionsInfo, boSigDelayVersionCheck );
    eCoreSigRegistry("SIG_FLOATMATH", SIG_FLOATMATH, cptSigFloatMathVersionsInfo, boSigFloatMathVersionCheck );
    eCoreSigRegistry("SIG_I", SIG_I, cptSigIVersionsInfo, boSigIVersionCheck );
    eCoreSigRegistry("SIG_INANADBL", SIG_INANADBL, cptSigInAnaDblVersionsInfo, boSigInAnaDblVersionCheck );
    eCoreSigRegistry("SIG_LUT", SIG_LUT, cptSigLutVersionsInfo, boSigLutVersionCheck );
    eCoreSigRegistry("SIG_LUTD", SIG_LUTD, cptSigLutdVersionsInfo, boSigLutdVersionCheck );
    eCoreSigRegistry("SIG_PDT1", SIG_PDT1, cptSigPdt1VersionsInfo, boSigPdt1VersionCheck );
    eCoreSigRegistry("SIG_PID", SIG_PID, cptSigPidVersionsInfo, boSigPidVersionCheck );
    eCoreSigRegistry("SIG_PT1", SIG_PT1, cptSigPt1VersionsInfo, boSigPt1VersionCheck );
    eCoreSigRegistry("SIG_RAMP", SIG_RAMP, cptSigRampVersionsInfo, boSigRampVersionCheck );
    eCoreSigRegistry("SIG_SWD", SIG_SWD, cptSigSwdVersionsInfo, boSigSwdVersionCheck );
    eCoreSigRegistry("SIG_SWIDBL", SIG_SWIDBL, cptSigSwiDblVersionsInfo, boSigSwiDblVersionCheck );
    eCoreSigRegistry("SIG_TRIGGER", SIG_TRIGGER, cptSigTriggerVersionsInfo, boSigTriggerVersionCheck );

    // customer protocol's

}
