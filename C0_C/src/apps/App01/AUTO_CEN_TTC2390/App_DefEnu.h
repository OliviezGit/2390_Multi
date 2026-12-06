//**************************************************************************************************
//! @crc        4080781704
//! @file       App_DefEnu.h
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @AppName    App01
//! @AppId      eb75cebe-9397-42e7-b4bc-9ca472c14832
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-06 18:44:46   HYDAC/HCP-CC
//**************************************************************************************************

#ifndef __APP_DEFENU_H__
#define __APP_DEFENU_H__

// INCLUDES ========================================================================================
#include <ItfTypes.h>

//!< Define
#define GU32_PARAM_DATASET_ID                                           ((TUint32) 51)                  //!< 


//!< ENUM-TYPES
typedef enum {
    GE_EEnum01_0                                                        = -2,                           //!< EEnum01_0 = 0
    GE_EEnum01_1                                                        = -1,                           //!< EEnum01_1 = 1
    GE_EEnum01_2                                                        = 0,                            //!< EEnum01_2 = 2
    GE_EEnum01_3                                                        = 3,                            //!< EEnum01_3 = 3
    GE_EEENUM01_16BIT                                                   = I16_MIN                       //!< 16-Bit-Define -> always use 16-bit ( I16_MIN => 0x8000)
} EEEnum01; //!< EEnum01 

typedef enum {
    GE_EEnum02_0                                                        = 0,                            //!< EEnum02_0 = 0
    GE_EEnum02_1                                                        = 1,                            //!< EEnum02_1 = 1
    GE_EEnum02_2                                                        = 2,                            //!< EEnum02_2 = 2
    GE_EEnum02_3                                                        = 3,                            //!< EEnum02_3 = 3
    GE_EEnum02_4                                                        = 4,                            //!< EEnum02_4 = 4
    GE_EEnum02_5                                                        = 5,                            //!< EEnum02_5 = 5
    GE_EEnum02_6                                                        = 6,                            //!< EEnum02_6 = 6
    GE_EEENUM02_16BIT                                                   = U16_MAX/2                     //!< 16-Bit-Define -> always use 16-bit (I16_MAX => 0x7FFF)
} EEEnum02; //!< EEnum02 

//!< DB-ENUM-TYPES
#define EEENUM01_TYPE TINT16
#define EEENUM02_TYPE TUINT16

#endif // __APP_DEFENU_H__
