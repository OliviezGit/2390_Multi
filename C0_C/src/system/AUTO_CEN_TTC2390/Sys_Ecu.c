//**************************************************************************************************
//! @crc        4186856385
//! @file       Sys_Ecu.c
//! @brief      Generate by: HYDAC Controller Project - Code Builder Tool Chain
//! @ecu        TTC2390
//! @dll        4.1.1.15 2026-05-26
//! @Pattern    1.3.4
//! @Subpattern ----
//! @Match      10-00-06-02
//! @PDT        2.12.102.42
//! @PdtProjVer 0.0.0
//! @created    2026-12-05 19:31:50   HYDAC/HCP-CC
//**************************************************************************************************

// INCLUDES ========================================================================================
#include <ItfCoreEcu.h>

// GLOBAL VARIABLES ================================================================================
//Software Module Name: SWMain
TEcuSys gEcu_tSys= 
{
   // ECU Indicator
    0,                                                      //u8EcuNo                - [NUM] Controller Number in Network
   // ECU Setting
    12,                                                     //u8EcuVoltage           - [V] Ecu operation voltage  
    50,                                                     //u16EcuPowerOffTime     - [ms] Ecu Power Off detection time
	// Wake Up
    30,                                                     //u16WaitAfterWakeUp     - [sec] Wait Wake up time[sec,0xFFFF=WAKEUP_NO_EXIT]
    TRUE,                                                   //boShutDownAfterWakeUp  - [DEF] AppSchutDown after WakeUp [Default=TRUE] 
     
    { // Safety Settings
        1,                                                  //u8SilLevel             - [DEF] Safety Level - SilLevel = 0 no SIL-Errors, SilLevel = 1 with SIL-Errors
        9000,                                               //u16EcuBatLow           - [mV] Ecu Battery Supply     - lowest valid value
        16000,                                              //u16EcuBatHigh          - [mV] Ecu Battery Supply     - highest valid value
        -40,                                                //i16EcuTempLow          - [°C] Ecu Temperature        - lowest valid value
        80,                                                 //i16EcuTempHigh         - [°C] Ecu Temperature        - highest valid value
        4900,                                               //u16SensorSsLow         - [mV] Sensor Supply 5V       - lowest valid value
        5100,                                               //u16SensorSsHigh        - [mV] Sensor Supply 5V       - highest valid value
        4900,                                               //u16SensorVsLow         - [mV] Variable Sensor Supply - lowest valid value
        10500                                               //u16SensorVsHigh        - [mV] Variable Sensor Supply - highest valid value
    },

    // System Manager settings
    10,                                                     //u16EcuTaskTime         - [ms]  Task Time
    6,                                                      //u8EcuPartition         - [0-n] Partition for system manager (n = number of CPUs in system)

    // IO Manager settings
    PIN_GET_CYCLIC,                                         //u8PinGetMode           - [DEF] Pin Get Mode
    TRUE,                                                   //boSswDefaultVal        - [DEF] Safety Switch Default Value

    // Software Watchdog
    14                                                      //u16WdTimeout           - [ms] Watchdog timeout
};

TUint32 g_u32IoFileCrc = 1265877438U;                       // Pin Definition File Check number
