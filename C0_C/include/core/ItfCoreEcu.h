//**************************************************************************************************
/*!
@file       ItfCoreEcu.h
@brief      Ecu Interface
@date       01.02.2011
@author     HYDAC/NJP
*/
//**************************************************************************************************

#ifndef __ITFCOREECU__
    #define __ITFCOREECU__

// INCLUDES ========================================================================================
    #include <ItfTypes.h>
    #include <ItfCoreCan.h>
    #include <ItfCoreBoard.h>
    
// DEFINES & ENUMS  ================================================================================
    #define VAL_NA               0xFF         //!< For the ITF interface, if the value have no effect with the TYPE of object
    #define ECU_FEATURE_STR_LEN (16+1)        //!< String length

    #define ECU_NA  0xFF                      //!< ECU number isn't in network

    // Pin Get Mode
    #define PIN_GET_IMMEDIATE    0            //!< Get pin from driver (updated immediately)
    #define PIN_GET_CYCLIC       1            //!< Get pin from memory (updated cyclically)

    //! Sil
    typedef struct
    {
        // SIL Setting
        TUint8   u8SilLevel;                  //!< [DEF] Safety level - SilLevel = 0 no SIL-Errors,
                                              //!<                    - SilLevel = 1 with SIL-Errors
        TUint16  u16EcuBatLow;                //!< [mV] Ecu battery supply     - lowest valid value
        TUint16  u16EcuBatHigh;               //!< [mV] Ecu battery supply     - highest valid value
        TInt16   i16EcuTempLow;               //!< [°C] Ecu temperature        - lowest valid value
        TInt16   i16EcuTempHigh;              //!< [°C] Ecu temperature        - highest valid value
        TUint16  u16SensorSsLow;              //!< [mV] Sensor supply 5V       - lowest valid value
        TUint16  u16SensorSsHigh;             //!< [mV] Sensor supply 5V       - highest valid value
        TUint16  u16SensorVsLow;              //!< [mV] Variable sensor supply - lowest valid value
        TUint16  u16SensorVsHigh;             //!< [mV] Variable sensor supply - highest valid value
    }TEcuSil;

    //! Ecu version information
    typedef struct
    {
        // ECU indicator
        TUint8      u8EcuNo;                    //!< [NUM] controller number in network

        // ECU settings
        TUint8      u8EcuVoltage;               //!< [V]   controller UB
        TUint16     u16EcuPowerOffTime;         //!< [ms]  Ecu power Off detection time (50 - 60000)

        // Wake-Up
        TUint16     u16WaitAfterWakeUp;         //!< [sec] Wait Wake up time [special value: 0xFFFF=WAKEUP_NO_EXIT]
        TBoolean    boShutDownAfterWakeUp;      //!< [DEF] AppSchutDown after WakeUp [DEF(Default=TRUE)]

        // Safety settings
        TEcuSil     tSil;                       //!< [STU] SIL error settings

        // System Manager settings
        TUint16     u16EcuTaskTime;             //!< [ms]  Task time
                                                //!< - currently no effect(fixed system timing)
        TUint8      u8EcuPartition;             //!< [0-n] Partition for system manager (n = number of CPUs in system)
                                                //!< - currently no effect(fixed system task partitions)

        // IO Manager settings
        TUint8      u8PinGetMode;               //!< [DEF] Pin Get Mode
        TBoolean    boSswDefaultVal;            //!< [DEF] Safety Switch Default Value
        // TBoolean    boStartUpTests;             //!< [DEF] Activate Start Up Tests

        // Software Watchdog
        TUint16    u16WdTimeout;                //!< [ms]  Watchdog timeout
    }TEcuSys;

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu Number
    //! @return     Ecu Number
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreGetEcuNo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu Voltage
    //! @return     Ecu Voltage
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreGetEcuVoltage( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu Power Off Detection Time
    //! @return     Ecu Power Off Detection Time
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetEcuPowerOffTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Wait Wake Up Time
    //! @return     Wait Wake Up Time
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetWaitAfterWakeUp( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Shut Down After Wake Up Setting
    //! @return     Shut Down After Wake Up Setting
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetShutDownAfterWakeUp( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu SIL Level Setting
    //! @return     Ecu SIL Level Setting
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8CoreGetEcuSilLevel( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get pointer to Ecu SIL Structure
    //! @return     pointer to Ecu SIL Structure
    //--------------------------------------------------------------------------------------------------
    extern TEcuSil* ptCoreGetEcuSil( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Ecu Task Time - currently unused
    //! @return     Ecu Task Time
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16CoreGetEcuTaskTime( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Pin Get Mode
    //! @return     Pin Get Mode
    //--------------------------------------------------------------------------------------------------
    extern TUint8   u8CoreGetPinGetMode( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the Start Up Test Setting
    //! @return     Start Up Test Setting
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boCoreGetStartUpTests( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Give the system information field (pointer of gEcu_tSys)
    //! @return     TEcuSys  - With the first vCoreMain() call is the pointer valid. [In the vAppFixInit() the function return NULL )
    //--------------------------------------------------------------------------------------------------
    extern TEcuSys *ptCoreEcuSys( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Bypass function to overwrite the K15-OFF value, preventing the ECU from switching off
    //! @Note       For all "core (only) phases" the boSta value is hold, for each "app phase" this function
    //!             must be cyclically called with boSta=TRUE. If there is no cyclic call of this function
    //!             or it is called with boSta=FALSE, the real K15 pin returned to have the master role.
    //!             The function eCoreShutdownByCommand also overrides this hold mechanism and forces the
    //!             ECU to shut down.
    //! @return     R_OKAY     - successful
    //! @return     R_UNKNOWN  - error (currently not possible)
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eCoreK15HoldOnFctSta( TBoolean boSta );


#ifdef COMPILER_SWITCH_TAR_PC

    //--------------------------------------------------------------------------------------------------
    //! @brief      set pointer to system autocode data
    //! @param[in]  pctPinInfo      - pin type/access config
    //! @param[in]  ptEcuSys        - system configuration
    //! @param[in]  pu32IoFileCrc   - global IoFile CRC
    //! @param[in]  catCanBusAccess - CAN Bus access configuration
    //--------------------------------------------------------------------------------------------------
    extern TVoid vCoreSetSysData( const TPinInfo* pctPinInfo, TEcuSys* ptEcuSys, TUint32* pu32IoFileCrc, const TCanBusAccess* catCanBusAccess);

    //--------------------------------------------------------------------------------------------------
    //! @brief Load the MATCH application DLLs and import their exported functions.
    //! @retval     0               on success
    //! @retval     negative value  on error
    //--------------------------------------------------------------------------------------------------
    extern TInt32 i32CoreLoadApps(TVoid);

    //--------------------------------------------------------------------------------------------------
    //! @brief Run the MATCH applications and MATCH master managers in an infinite loop.
    //! @retval     0               on success
    //! @retval     negative value  on error
    //--------------------------------------------------------------------------------------------------
    extern TInt32 i32CoreRunApps(TVoid);

#endif // COMPILER_SWITCH_TAR_PC

    //--------------------------------------------------------------------------------------------------
    //! @brief      return the system pin configuration field
    //! @return     TPinInfo*
    //--------------------------------------------------------------------------------------------------
    extern const TPinInfo *cptCoreEcuPinInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      return the can access configuration field
    //! @return     TPinInfo*
    //--------------------------------------------------------------------------------------------------
    extern const TCanBusAccess *cptCoreEcuCanAcc( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      return system io crc
    //! @return     U32
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32CoreGetSysIoCrc( TVoid );

#endif
