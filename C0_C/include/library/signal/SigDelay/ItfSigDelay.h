//**************************************************************************************************
/*!
@version 1.5.0.0
*/
//! @file ItfSigDelay.h
//! @briefWithImage{SigDelay32x32.png
//! ,Signal Function "Delay"
//! ,SigDelay}
//! 
//! @details
//! Simple boolean timer delay function that switches its \ref bi2SigDelayGetOutput "output" after
//! an \ref eSigDelayInit "elapsed time".
//! The output switching \ref ESigDelayType "mode" can be selected by one of the two following cases:
//! - \ref DELAY_TYPE0_TON "Delay switch from OFF to ON"
//! - \ref DELAY_TYPE1_TOF "Delay switch from ON to OFF"
//!
//! Input, output and configuration parameters are
//!
//!\htmlonly<img src="SigDelay_Schematic.png" width="400"  alt="SigDelay_Schematic.png", align="left" >\endhtmlonly
//!\htmlonly <br clear="all"> \endhtmlonly
//!
//! @note There are two ways to setup the signal:
//! -# Standard creation can be done using `eSigDelayCreate()` and `eSigDelayInit()` subsequently.
//! -# Advanced creation can be done using `eSigDelayCreateInit()` which includes
//! a \ref TSigDelayIO "standardized structure for input and output".
//!
//! ## How to use: Delay change from off to on
//!
//! @sa \ref DELAY_TYPE0_TON
//!
//! The plot below shows input and output signals as separate graphs.\n
//! The \ref TSigDelayIO.boQ "output" changes from `FALSE`to `TRUE` when the
//! \ref TSigDelayIO.boIN " input value" has been `TRUE` for the
//! \ref TSigDelayIO.u32PT "configured time period".
//!
//! \htmlonly<img src="SigDelay_ON.jpg" width="300"  alt="SigDelay_ON.jpg", align="left" >\endhtmlonly
//! \htmlonly <br clear="all"> \endhtmlonly
//!
//! The following code used the \ref eSigDelayCreateInit "advanced creation method" to configure a
//! SigDelay with 100 ms delay:
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//! // Define delay element with predefined interface
//! TSigDelayIO gTimer1;
//! 
//! ERetVal eAppStartUp( TVoid )
//! {
//!     ERetVal eRet;
//!     gTimer1.u32PT = 100 ; // Set 100 ms delay
//!
//!     // Create SigDelay for delaying state changes from off to on
//!     eRet = eSigDelayCreateInit(&gTimer1,DELAY_TYPE0_TON);
//!     return eRet;
//! }
//! 
//! TVoid vAppRun( TCoreInp *ptCoreInp, TCoreOut *ptCoreOut )
//! {
//!     ERetVal eRet;
//!     TBoolean boOutput;
//!
//!     gTimer1.boIN = TRUE;    // Set inputs
//!     eRet = eSigDelayWithOutput(&gTimer1);    // run timer
//!     boOutput = gTimer1.boQ;     // Read output state of "Timer1"
//! }
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!
//!
//!
//! @created    27.01.2021 
//! @changelog
//! -   0.0.1.0 26.08.2021
//!     - Improved doxygen
//!     - Added functions u32SigDelayGetPT(), bi2SigDelayGetOutput()
//! -   1.0.0.0 14.02.2022
//!     - The MATCH signal interface version is updated to 1.9
//! -   1.0.1.0 15.02.2022
//!     - `eSigDelayWithOutput()`: Fixed output value to be boolean
//! -   1.0.2.0 26.04.2022
//!     - `eSigDelay()`: Updated return values
//!     - `eSigDelay()`: Now returns an R_PARAMETER when input is non-boolean
//! -   1.0.3.0 08.08.2022
//!     - Changed variable name to \ref TSigDelayIO.tSigAdr
//!     - `eSigDelayCreate()`: Added core phase validation
//! -   1.0.4.0 08.08.2022
//!     - Changed: core phase validation
//! -   1.1.0.0  01.08.2022
//!     - The MATCH signal interface version is updated to 1.11
//!     - `eSigDelayCreateInit()` now initializes boQ with FALSE;
//!     - `eSigDelayCreateInit()` now always uses initial output value `FALSE`
//!     - `eSigDelayInit()` now initializes output as intended in case of `boInitialOutput = TRUE`
//! -   1.2.1.0  21.09.2023
//!     - The MATCH signal interface version is updated to 1.12
//! -   1.3.0.0  03.06.2024
//!     - The MATCH signal interface version is updated to 1.13
//! -   1.3.1.0  08.11.2024
//!     - Incremented block version because of certification reasons
//!-   1.4.0.0  30.09.2025
//!    - The MATCH signal interface version is updated to 1.14
//!-   1.4.1.0  30.10.2025
//!    - Incremented signal version because of certification reasons
//!-   1.5.0.0  12.02.2026
//!    - The MATCH signal interface version is updated to 1.15
//**************************************************************************************************

#ifndef __ITFSIGDELAY__
    #define __ITFSIGDELAY__

    // INCLUDES ====================================================================
    #include <ItfCoreLib.h>
    #include <ItfBasMath.h>
    #include <ItfBasOut.h>

    // DEFINES =====================================================================

    // ENUMERATIONS ================================================================================

    //! @brief Delaying modes
    //!
    //! @details    The mode specifies in which direction the delay will be applied.
    typedef enum
    {
        //! @brief ON delay
        //!
        //! The plot below shows the input signal and the output signal in two separate graphs.\n
        //! The \ref TSigDelayIO.boQ "output" changes from `FALSE `to `TRUE` when the
        //! \ref TSigDelayIO.boIN "input value" has been `TRUE` for the
        //! \ref TSigDelayIO.u32PT "configured time period".
        //!
        //! \htmlonly<img src="SigDelay_ON.jpg" width="400"  alt="SigDelay_ON.jpg", align="left" >\endhtmlonly
        //! \htmlonly <br clear="all"> \endhtmlonly
        DELAY_TYPE0_TON,

        //! @brief OFF delay
        //!
        //! The plot below shows the input signal and the output signal in two separate graphs.\n
        //! The \ref TSigDelayIO.boQ "output" changes from `TRUE` to `FALSE` when the
        //! \ref TSigDelayIO.boIN " input value" has been `FALSE` for the
        //! \ref TSigDelayIO.u32PT "configured time period".
        //!
        //! \htmlonly<img src="SigDelay_OFF.jpg" width="400"  alt="SigDelay_OFF.jpg", align="left" >\endhtmlonly
        //! \htmlonly <br clear="all"> \endhtmlonly
        DELAY_TYPE1_TOF,
        DELAY_TYPE_MAX      //!< Last enumeration value (not valid for usage)
    }ESigDelayType;
        
    // VARIABLES =======================================================================================
   //! Signal Delay
    typedef struct
    {
        TVoid*   pvObj;     //!< [STU] - Pointer to the private structure
        TUint16  u16Stamp;  //!< [NUM] - Signal registration stamp
    }TSigDelayAdr;

    //! Predefined output with SigDelay
    typedef struct
    {
        //Input
        TBoolean boIN;  //!< [boo] Input value
        TBoolean boQ;   //!< [boo] Output value

        //! @brief [ms]  Configured time delay
        //!
        //! When \ref u32PT = \ref u32ET the \ref boQ "output boQ" changes its state. \n
        //! Range [U32_MIN .. U32_LIMIT]
        TUint32 u32PT;

        //! @brief [ms]  Elapsed time since requested input state change
        //!
        //! When \ref u32PT = \ref u32ET the \ref boQ "output boQ" changes its state.
        TUint32 u32ET;

        //! Signal address
        TSigDelayAdr tSigAdr;
    }TSigDelayIO;

    // MODULE PROTOTYPES ===========================================================================


    //a) Version information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get the version information of this Signal object
    //! @retval     *cptVer - Pointer to version information structure
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigDelayVersionsInfo( TVoid );

    //------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a Signal object
    //! @retval     TRUE    - The version of this Signal is compatible with the current MATCH version
    //! @retval     FALSE   - The version of this Signal is incompatible with the current MATCH version
    //------------------------------------------------------------------------------
    extern TBoolean boSigDelayVersionCheck( TVoid );

    //b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Creation
    //! @details    Object constructor for the Signal element
    //! @pre
    //!             - This Signal type should be registered in MATCH environment
    //!             - An instance of the structure \ref TSigDelayAdr must be already declared
    //! @note
    //!             - Method has to be used in creation / startup phase `eAppStartUp()`
    //! @param[in,out]  ptSigAdr        - [stu] Pointer to Signal address
    //! @param[in]      cpchNa          - [cha] Name of created Signal
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - One of arguments is NULL pointer
    //! @retval     R_MEMORY        - No more memory is available
    //! @retval     R_NOT_NAME      - Name is not valid
    //! @retval     R_NOT_REGISTRY  - Signal type is not registered
    //! @retval     R_PHASE         - Function has to be called before `eAppInit()`
    //! @sa eSigDelayCreateInit
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigDelayCreate( TSigDelayAdr* ptSigAdr, const TChar* cpchNa );

    //c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      Initialization of Signal object
    //! @pre 
    //!             - Function `eSigDelayCreate()` has to be successfully executed.
    //! @param[in,out]  ptSigAdr        - [stu] Pointer to Signal address
    //! @param[in]      eSigDelayType   - [enu] Delay type
    //! @param[in]      u32TimeDelayPT  - [ms] Configured time delay
    //! @param[in]      boInitialOutput - [boo] Initial output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - Null Pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_PARAMETER     - A parameter is out of bounds
    //! @sa eSigDelayCreateInit
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigDelayInit( TSigDelayAdr* ptSigAdr, ESigDelayType eSigDelayType, TUint32 u32TimeDelayPT, TBoolean boInitialOutput );

    //--------------------------------------------------------------------------------------------------
    //! @brief  Create delay element with IO structure
    //!
    //! @pre 
    //!     - Required delay time \ref TSigDelayIO "u32PT" has been set.
    //!
    //! @details
    //! Creates a signal "Delay" with a \ref TSigDelayIO "standard input output structure" of a chosen
    //! \ref ESigDelayType "type".
    //!
    //! @note 
    //! The initial output is always `FALSE`.
    //!
    //! @param[inout]   ptSigDelayIO    - [stu] Delay signal IO structure
    //! @param[in]      eSigDelayType   - [enu] Delay type
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - One of arguments is NULL pointer
    //! @retval     R_MEMORY        - No more memory is available
    //! @retval     R_NOT_REGISTRY  - Signal type is not registered
    //! @retval     R_PARAMETER     - \ref ESigDelayType is out of bounds
    //! @retval     R_PHASE         - Function has to be called before `eAppInit()`
    //!
    //! @sa eSigDelayCreate()
    //! @sa eSigDelayInit()
    //! @sa eSigDelayWithOutput()
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigDelayCreateInit(TSigDelayIO* ptSigDelayIO, ESigDelayType eSigDelayType);

    //d)  Status set and access functions

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get elapsed time since requested input state change
    //! @pre
    //!             - The function `eSigDelay()` must
    //!             be already successfully executed.
    //! @note
    //!              - Method should be used in initialization / run phase
    //!             (`eAppInit()` / `vAppRun()`).
    //! @param[in,out]  ptSigAdr      - [stu] Pointer to Signal address
    //! @retval     TUint32       - Time since timer start
    //! @retval     U32_UNDEF
    //! - NULL Pointer
    //! - Wrong Signal address
    //! - Signal not yet created
    //! - Signal not yet initialized
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32SigDelayGetET(TSigDelayAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get configured delay (Preset time)
    //! @pre
    //!             - The function `eSigDelayInit()` has to be successfully executed.
    //! @note
    //!              - Method should be used in initialization / run phase
    //!             (`eAppInit()` / `vAppRun()`).
    //! @param[in,out]  ptSigAdr      - [stu] Pointer to Signal address
    //! @retval     TUint32       - Configured delay
    //! @retval     U32_UNDEF
    //! - NULL Pointer
    //! - Wrong Signal address
    //! - Signal not yet created
    //! - Signal not yet initialized
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32SigDelayGetPT(TSigDelayAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get output signal state
    //! @pre
    //!             - The function `eSigDelay()` has to be successfully executed.
    //! @note
    //!              - Method should be used in initialization / run phase
    //!             (`eAppInit()` / `vAppRun()`).
    //! @param[in,out]  ptSigAdr      - [stu] Pointer to Signal address
    //! @retval     TBit2         - Output signal state
    //! @retval     BI2_ERROR
    //! - NULL Pointer
    //! - Wrong Signal address
    //! - Signal not yet created
    //! - Signal not yet initialized
    //--------------------------------------------------------------------------------------------------
    extern TBit2 bi2SigDelayGetOutput(TSigDelayAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get Signal type and name as string (separated by '.')
    //! @pre
    //!             - The function `eSigDelayCreate()` has to be successfully executed.
    //! @note
    //!              - Method should be used in initialization / run phase
    //!             (`eAppInit()` / `vAppRun()`).
    //! @param[in,out]  ptSigAdr    - [stu] Pointer to Signal address
    //! @retval     != NULL     - Pointer to char array
    //! @retval     NULL        - Name invalid
    //--------------------------------------------------------------------------------------------------
    extern TChar* pchSigDelayGetName(TSigDelayAdr* ptSigAdr);

    //e)  Cyclic Signal Function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Calculation / execution / run
    //! @details    Function runs the object execution, so the objects reads new input data and
    //!             calculates new output data. \n
    //!
    //!             - Read input
    //!             - Set output depending on mode 
    //!
    //! @pre
    //!             - Function `eSigDelayInit()` has to be successfully executed.
    //! @note
    //!             - Method should be used in run (execution) phase `vAppRun()`.
    //! @param[in,out]  ptSigAdr            - [stu] Pointer to Signal address
    //! @param[in]      boInput             - [boo] Logical signal input level
    //! @param[out]     boOutput            - [boo] Logical signal output level
    //! @retval     R_OKAY              - Faultless execution
    //! @retval     R_ADDRESS           - Wrong Signal address
    //! @retval     R_NOT_INITIALIZED   - Not initialized
    //! @retval     R_PARAMETER         - `boInput` value is not a valid Boolean
    //! @retval     R_NULL_POINTER      - One of arguments is NULL pointer
    //! @retval     R_UNKNOWN           - Invalid \ref ESigDelayType
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigDelay(TSigDelayAdr* ptSigAdr ,TBoolean boInput, TBoolean* pboOutput);

    //--------------------------------------------------------------------------------------------------
    //! @brief     Evaluate SigDelay with predefined input and output structure
    //! @pre
    //!             - The function `eSigDelayCreateInit()` has to be successfully executed.
    //! @note
    //!              - Method should be used in initialization / run phase
    //!             (`eAppInit()` / `vAppRun()`).
    //! @param[inout]  TSigDelayIO     - [stu] Pointer to predefined output
    //! @retval        R_OKAY          - Faultless execution
    //! @retval        R_NULL_POINTER  - One of arguments is NULL pointer
    //!
    //! @sa `eSigDelay()`
    //--------------------------------------------------------------------------------------------------
   extern ERetVal eSigDelayWithOutput (TSigDelayIO* ptSigDelayIO);

#endif /* __ITFSIGDELAY__ */
