//******************************************************************************************************
/*!
@file    ItfSigDeadTim.h
@version 0.14.0.0
@brief   \htmlonly
<span><img class="imgBriefImage" src="SigDeadTim32x32.png" alt="SigDeadTim32x32.png"></span>
<span class="spanBriefText">Signal Function "Dead Time" (<b>SigDeadTim</b>)</span>
\endhtmlonly

@details
Signal "Dead time" is determined to simulate the delay between the first time point when input \n
command has been changed and second time point when output reacts to this change.\n

During the dead time output remains its last value, which was set before input has been changed.\n

### Input parameters
  - `boX` - [boo] Input value of a signal in the function \ref boSigDeadTim

### Output parameters
  - [boo] Return value of the function \ref boSigDeadTim

## Initialization parameters

<h3 id="DT">Dead Time High / Dead Time Low</h3>
Signal response depicted on following picture.\n
\htmlonly
<div class=divMaxWidth>
  <img class="ImgInCenter" width="510px" align="center"
  src="SigDeadTim_DThigh_DTlow.png" alt="SigDeadTim_DThigh_DTlow.png">
</div>
<table width="100%"></table>
\endhtmlonly
\n
Where:
- <b>DThigh</b> - is dead time for case when signal changes from low value to high value.
- <b>DTlow</b> - is dead time for case when signal changes from high value to low value.

\n
@warning
- If DThigh will be longer than high value period then signal will remain its old value
  and will not change.
- If DTlow will be longer than low value period then signal will remain its old value
  and will not change.

\htmlonly
<div class=divMaxWidth>
  <img class="ImgInCenter" width="510px" align="center"
  src="SigDeadTim_Overlap.png" alt="SigDeadTim_Overlap.png">
</div>
<table width="100%"></table>
\endhtmlonly

<h3 id="InitStatus"> InitStatus - Initial output value </h3>
Initial output value is value which will be used in first execution as output.

@created    29.07.2013
@changelog
-           12.09.2014  
    - The trigger time will be reset upon setting a new state.
-   0.3.0.0 26.06.2018  
    - The MATCH Signal interface version is updated to 1.4.
-   0.3.1.0 14.05.2019  
    - Improved pointer error diagnostics (#26971).
-   0.4.0.0 18.06.2019
    - The MATCH Signal interface version is updated to 1.5.
-   0.5.0.0 26.02.2020
    - The MATCH Signal interface version is updated to 1.6.
-   0.6.0.0 26.06.2020
    - The MATCH signal interface version is updated to 1.7.
-   0.7.1.0 25.08.2020 
    - The MATCH signal interface version is updated to 1.8.
-   0.8.0.0  04.05.2021
    - The MATCH signal interface version is updated to 1.9
-   0.9.0.0  11.01.2022
    - The MATCH signal interface version is updated to 1.10
-   0.10.0.0  01.08.2022
    - The MATCH signal interface version is updated to 1.11
-   0.11.1.0  07.09.2023
    - The MATCH signal interface version is updated to 1.12
-   0.12.0.0  29.05.2024
    - The MATCH signal interface version is updated to 1.13
-   0.12.1.0  10.10.2024
    - Incremented signal version because of certification reasons
-   0.13.0.0  30.09.2025
    - The MATCH signal interface version is updated to 1.14
-   0.13.1.0  30.10.2025
    - Incremented signal version because of certification reasons
-   0.14.0.0  12.02.2026
    - The MATCH signal interface version is updated to 1.15
*/
//******************************************************************************************************

#ifndef __ITFSIGDEADTIM__
  #define __ITFSIGDEADTIM__

    // INCLUDES ========================================================================================
    #include <ItfCore.h>

    // CONFIGURATION STRUCTURE =========================================================================
    //! Signal object address structure
    /*! In order to use signal object this structure must be declared */
    typedef struct
    {
        TVoid*   pvObj;    //!< [stu] - Pointer to the private signal object
        TUint16  u16Stamp; //!< Registration stamp
    }TSigDeadTimAdr;

    // VARIABLES =======================================================================================

    // PROTOTYPES ======================================================================================

    //a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get a version information of a signal object
    //! @retval     *cptVer     - Pointer to a versions information parameter
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigDeadTimVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a signal object
    //! @retval     TRUE    - A version of a signal object is compatible with a used MATCH version
    //! @retval     FALSE   - A version of an object is incompatible with a used MATCH version
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigDeadTimVersionCheck( TVoid );

    //b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Creation
    //! @details    Object constructor
    //! @pre
    //!             - This signal type should be registered in MATCH environment
    //!             - An instance of the structure \ref TSigDeadTimAdr must be already declared
    //! @note
    //!             - Method must be used in creation / start up phase (AppStartUp)
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  cpchNa      - [char] Certain name of signal
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_MEMORY        - No more memory is available
    //! @retval     R_NOT_NAME      - Name is not valid
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigDeadTimCreate(      TSigDeadTimAdr*     ptSigAdr,
                                    const   TChar*              cpchNa );

    //c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      Initialization
    //! @pre
    //!             - The function \ref eSigDeadTimCreate must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization phase (AppInit). \n
    //! @param[in]  ptSigAdr        - [SIG] Signal Dead Timer-Signal addresse
    //! @param[in]  boInitStatus    - [DEF] Initial output value (status)
    //! @param[in]  u16DeadTimeHigh - [ms]  Death time from low to high
    //! @param[in]  u16DeadTimeLow  - [ms]  Death time from high to low
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigDeadTimInit(TSigDeadTimAdr*     ptSigAdr,
                                    TBoolean            boInitStatus,
                                    TUint16             u16DeadTimeHigh,
                                    TUint16             u16DeadTimeLow );

    //d) Calculation / execution function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Calculation / Execution
    //! @pre
    //!             - The function \ref eSigDeadTimInit must be already successfully executed.
    //! @note
    //!             - Method must be used in run (execution) phase (AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "Dead Time" address structure
    //! @param[in]  boX         - [boo] Input value of signal
    //! @retval     OKAY        - [cus] Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern  TBoolean    boSigDeadTim(   TSigDeadTimAdr*     ptSigAdr,
                                        TBoolean            boX );

    //e) Set function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Restart (reinitialize) signal "Dead Time"
    //! @pre
    //!             - The function \ref eSigDeadTimInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //!             - Initial output value will be set as output
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "Dead Time" address structure
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigDeadTimRestart( TSigDeadTimAdr*     ptSigAdr );

    //f) Get function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get name of signal "Dead Time"
    //! @pre
    //!             - The function \ref eSigDeadTimInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "Dead Time" address structure
    //! @retval     != NULL     - Set signal name
    //! @retval     NULL        - Name is not valid
    //--------------------------------------------------------------------------------------------------
    extern  TChar*  pchSigDeadTimGetName(   TSigDeadTimAdr*     ptSigAdr);

#endif
