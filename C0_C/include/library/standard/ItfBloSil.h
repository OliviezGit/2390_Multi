//**************************************************************************************************
/*!
@file           ItfBloSil.h
@brief          SIL block interface
@date           30.07.2012
@author         HYDAC/NJP
*/
//**************************************************************************************************

#ifndef __ITFCORESIL__
	#define __ITFCORESIL__

// INCLUDES ========================================================================================
    #include <ItfTypes.h>
    #include <ItfBasEleErr.h>
    #include <ItfBloErr.h>

// DEFINES & ENUMS  ================================================================================

    #define DIAG_NO_FAULT                0xFF      //!< No fault


    #ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX

    //!  Ecu0_Safety
    enum
    {
        DM_ECU0_INPBOARDNON,                       //!< 0 - Non-fatal input board circuit errors
        DM_ECU0_INPBOARDFAT,                       //!< 1 - Fatal input board circuit errors
        DM_ECU0_INPUTPINS,                         //!< 2 - Input pin related errors ( currently not connected )
        DM_ECU0_DOUT,                              //!< 3 - Digital output pin ( currently not connected )
        DM_ECU0_PWMOUT,                            //!< 4 - PWM output PIN ( currently not connected )
        DM_ECU0_CORE,                              //!< 5 - Core error
        DM_ECU0_MEM,                               //!< 6 - Memory error ( currently not connected
        DM_ECU0_WD                                 //!< 7 - Watchdog error causing safestate - triggered by apps or system
    };
    //!  Ecu1_Safety
    enum
    {
        DM_ECU1_SSW,                               //!< 0 - Safety switch error ( currently not connected )
        DM_ECU1_APP_SAFESTATE,                     //!< 1 - App requested Safe state ( \ref eCoreEnterSafeState )
        DM_ECU1_SYSTASK_WD,                        //!< 2 - system task execution error detected(internal error)
        DM_ECU1_REQ_SAFESTATE,                     //!< 3 - Board control safe state ( currently not connected )
        DM_ECU1_OTHERS,                            //!< 4 - Other ecu error
        DM_ECU1_UNDEF                              //!< 5 - Undefined ecu API error
    };
    #endif

    //==================================================================================================================
    //==================================================================================================================
    //==================================================================================================================

    //! EcuSil
    enum
    {
        DM_ECU_TASK_OVERLOAD,                      //!< Cycle time out of range - currently not used
        DM_ECU_BAT_TO_LOW,                         //!< 'Battery voltage' too low
        DM_ECU_BAT_TO_HIGH,                        //!< 'Battery voltage' too high
        DM_ECU_TEMP_TO_LOW,                        //!< 'Board temperature' too low
        DM_ECU_TEMP_TO_HIGH                        //!< 'Board temperature' too high
    };


    //! SensorSupply
    enum
    {
        #ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX
             DM_SEN_S0_TO_LOW                          //!< 'Sensor0 supply' too low
            ,DM_SEN_S0_TO_HIGH                         //!< 'Sensor0 supply' too high
        #ifndef COMPILER_SWITCH_FAM_TTC20XX
            ,DM_SEN_S1_TO_LOW                          //!< 'Sensor1 supply' too low
            ,DM_SEN_S1_TO_HIGH                         //!< 'Sensor1 supply' too high
            ,DM_SEN_SV_TO_LOW                          //!< 'SensorV supply' too low
            ,DM_SEN_SV_TO_HIGH                         //!< 'SensorV supply' too high
        #endif // COMPILER_SWITCH_FAM_TTC20XX
        #endif // COMPILER_SWITCH_PLATFORM_TTC2XXX

    };
    
    #ifdef COMPILER_SWITCH_FAM_TTC27XX
    //! ExtSenSupply
    enum
    {
            DM_SEN_S2_TO_LOW,                       //!< 'Sensor2 supply' too low
            DM_SEN_S2_TO_HIGH,                      //!< 'Sensor2 supply' too high
            DM_SEN_S3_TO_LOW,                       //!< 'Sensor3 supply' too low
            DM_SEN_S3_TO_HIGH                       //!< 'Sensor3 supply' too high
    };
    #endif // COMPILER_SWITCH_FAM_TTC27XX

    //! Application errors(Taskoverload, ErrorList, App-Watchdog, App max execution time)
    enum
    {
        DM_APP_TASK_OVERLOAD,           //!< Application task expected cyclic execution does not match configured cycle time u16CycleTime
        DM_LIST_LOAD_ONESET,            //!< Fist load fault page is incorrect, second fault page is correct
        DM_LIST_LOAD_DEFECT,            //!< Fault page is incorrect -> Fault-List has no faults (back to Dftl)
        DM_LIST_STORE_DEFECT,           //!< Fault page can't store
        DM_LIST_OVERFLOW,               //!< Fault page has too many active errors
        DM_APP_TASK_WDT,                //!< Application task execution did not meet configured WatchDog requirements
                                        //!< Set if configured WDT timings are violated and App-WDT eWdtReaction != WDT_REACTION_INACTIVE
        DM_APP_WCET_ERR                 //!< Configured Max execution time u16ExeMaxTime was violated [within a cycle]
    };


    typedef enum
    {
        SIL_TYPE_ECU0_SAFETY,   //!< 0
        SIL_TYPE_ECU1_SAFETY,   //!< 1
        SIL_TYPE_ECUSIL,        //!< 2
        SIL_TYPE_SENSORSUPPLY,  //!< 3
        #ifdef COMPILER_SWITCH_FAM_TTC27XX
        SIL_TYPE_EXTSENSUPPLY,  // 4
        #endif
        SIL_TYPE_APP_ERR,       //!< 4/5
        SIL_TYPE_MAX,           //!< 5/6

    }ESilType;

    // legacy compatibility
    #define SIL_TYPE_ERRLIST    SIL_TYPE_APP_ERR


// CONFIGURATION STRUCTURE =========================================================================

    //! Configuration of SIL-Block
    typedef struct
    {   //Common
        TChar      achName[BLO_NAME_STR_LEN];      //!< [STR] - Block name
        EBloStatus eBloProc;                       //!< [DEF] - Block process
        // Fixed settings
        TUint8     u8ErrCnt;                       //!< [NUM] - Cnt of valid error case
        // Error [0-8]
        TErrCfgFea atErrFea[8];                    //!< [CLA] - Error number configurations
    } TSilCfg;

    //! ADDRESS SUB-BLOCK
    typedef struct
    {
        const TSilCfg*  cptCfg;                    //!< [STU] - Configuration struct
              TVoid*    pvObj;                     //!< [STU] - Pointer to the private object
              TUint16   u16Stamp;                  //!< [NUM] - Block stamp 'A'xx,'E'  xx is the block Id
    }TSilAdr;

    //! BLOCK
    typedef struct
    {
        TBehErr tBehErr;                           //!< [STU] - Block error behavior status [status & control]
        TSilAdr tXAdr;                             //!< [STU] - Private address information
    } TBloSil;

// LIBRARY PROTOTYPES ==============================================================================

    //--------------------------------------------------------------------------------------------------
    //! @brief      With that function it is possible to define a error code (or 2, or 3) as a critical error.
    //!             If a critical error is store in the fault memory and the ecu start again - the application,
    //!             goes into the DEBUG-Phase.
    //!             - NOTE: This function shall be called in the eAppPreStart()-function
    //! @param[in]  u32ErrCodeA use u32CoreErrCodePack(u32Spn, u8Fim, u8ExtFmi) to compress the error code
    //! @param[in]  u32ErrCodeB use u32CoreErrCodePack(u32Spn, u8Fim, u8ExtFmi) to compress the error code / '0' is for no more error code
    //! @param[in]  u32ErrCodeC use u32CoreErrCodePack(u32Spn, u8Fim, u8ExtFmi) to compress the error code / '0' is for no more error code
    //--------------------------------------------------------------------------------------------------
    TVoid vBloSilCriticalNeverStart( TUint32 u32ErrCodeA, TUint32 u32ErrCodeB, TUint32 u32ErrCodeC );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the error status on a specified bit position
    //! @param[in]  ptBlo     - [PNT]   Pointer to the block
    //! @param[in]  u8BitPos  - [Index] Bit number 0-7
    //! @retval     OKAY      - [BO]    Error state of the specific bit position
    //! @retval     ERROR     - [BIT]   If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boBloSilGetErrStaBit( TBloSil* ptBlo, TUint8 u8BitPos );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the sum error status information
    //! @param[in]  ptBlo   - [PNT] Pointer to the block
    //! @retval     OKAY    - [BIT] Error state bit coded
    //! @retval     ERROR   - [BIT] If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16BloSilGetErrStaAll( TBloSil* ptBlo );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the error event on a specified bit position
    //! @param[in]  ptBlo     - [PNT]   Pointer to the block
    //! @param[in]  u8BitPos  - [Index] Bit number 0-7
    //! @param[in]  boDetect  - [DEF]   TRUE = the Detect-Bit-Event, FALSE = the Delete-Bit-Event
    //! @retval     OKAY      - [BO]    Error state of the specific bit position
    //! @retval     ERROR     - [BO]    If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boBloSilGetErrEveBit( TBloSil* ptBlo, TBoolean boDetect, TUint8 u8BitPos );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the error event on a specified bit position
    //! @param[in]  ptBlo     - [PNT] Pointer to the block
    //! @param[in]  boDetect  - [DEF] TRUE = the Detect-Bit-Event, FALSE = the Delete-Bit-Event
    //! @retval     OKAY      - [BIT] Error state bit coded
    //! @retval     ERROR     - [BIT] If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16BloSilGetErrEveAll( TBloSil* ptBlo, TBoolean boDetect );

#ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX
    //--------------------------------------------------------------------------------------------------
    //! @brief      Get pointer to TBloSil object for application errors(errlist errors, task overload)
    //! @retval     pointer to TBloSil
    //--------------------------------------------------------------------------------------------------
    extern TBloSil* ptBloSilGetAppErr( TVoid );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Return raw error status(bits) for given ESilType
    //! @param      eSilType    - type of sil error
    //! @return     error bits for given eSilType
    //--------------------------------------------------------------------------------------------------
    extern TUint16 u16DiagManGetSilBits( ESilType eSilType );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return current diagnostic state and safe state causing bsp error
    //! @param[out] ptErrorCode - if safestate active: BSP error code that caused error
    //! @return     EDiagState - diagnostic state
    //--------------------------------------------------------------------------------------------------
    extern EDiagState eDiagManDiagState( TDiaErrorCode* ptErrorCode );

#endif

#endif
