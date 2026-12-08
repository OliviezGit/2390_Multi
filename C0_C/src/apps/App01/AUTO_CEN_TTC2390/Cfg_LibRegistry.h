//**************************************************************************************************
//! @crc        799415354
//! @file       Cfg_LibRegistry.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-08 08:05:27   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef __CFGLIBREGISTRY__
#define __CFGLIBREGISTRY__

#include "Cfg_PtcDmx.h"
#include "Cfg_PtcUds.h"

//! Enum type defines for block types
typedef enum
{

    // block's

    // customer block's

    BLO_LIB_MAX,
    BLO_LIB_NA=-1

} EBloTyp;

//! Enum type defines for signal types
typedef enum
{
    // customer signal's
    SIG_DBO,                                                //!< 00 - SigDbo
    SIG_DEADTIM,                                            //!< 01 - SigDeadTim
    SIG_DELAY,                                              //!< 02 - SigDelay
    SIG_FLOATMATH,                                          //!< 03 - SigFloatMath
    SIG_I,                                                  //!< 04 - SigI
    SIG_INANADBL,                                           //!< 05 - SigInAnaDbl
    SIG_LUT,                                                //!< 06 - SigLut
    SIG_LUTD,                                               //!< 07 - SigLutd
    SIG_PDT1,                                               //!< 08 - SigPdt1
    SIG_PID,                                                //!< 09 - SigPid
    SIG_PT1,                                                //!< 10 - SigPt1
    SIG_RAMP,                                               //!< 11 - SigRamp
    SIG_SWD,                                                //!< 12 - SigSwd
    SIG_SWIDBL,                                             //!< 13 - SigSwiDbl
    SIG_TRIGGER,                                            //!< 14 - SigTrigger

    SIG_LIB_MAX,
    SIG_LIB_NA=-1

} ESigTyp;


#endif // __CFGLIBREGISTRY__

