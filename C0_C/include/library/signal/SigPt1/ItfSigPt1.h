//**************************************************************************************************
/*!
@file    ItfSigPt1.h
@version 0.14.0.0
@brief   \htmlonly
<span><img class="imgBriefImage" src="SigPt132x32.png" alt="SigPt132x32.png"></span>
<span class="spanBriefText">Signal Function "PT1 - Compensator" (<b>SigPt1</b>)</span>
\endhtmlonly

@details
The PT1 signal object is designed to fulfill the following lag transfer function in
Laplace domain: \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G \left( s \right) &=& G_p \; \left( 1 + T_1 \; s \right)
\f}
\htmlonly </div> \endhtmlonly
Where
- <b>Gp</b> - is the filter proportion gain;
- <b>T1</b> - lag (low pass) time constant.

The sampling for implementation is done by trapezoidal rule. The equation in z-domain:
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G \left( z \right) &=& C_0 \; \frac{\left( z + 1 \right)}{ \left( z + F_1 \right) }
\f}
\htmlonly </div> \endhtmlonly
The internal coefficients C0 and F1 are calculated within the initialization \ref eSigPt1Init
of the signal.

### Input parameters
  - `i16X` - [cus] Input value of a signal in the function \ref i16SigPt1

### Output parameters
  - [cus] Return value of the function \ref i16SigPt1

## Initialization parameters

<h3 id="Dt"> Dt - Sample (task) time </h3>
Sample time is time period between signal calculations (executions), sample time allows
you to control sample rate - quantity of executions per second. \n
Usually sample time should be equal to task time (duty cycle) of used controller.\n
The task time at `gEcu_tSys.tSil.u16EcuTaskTime` or queried via `u16CoreGetCycleTime()`.

<h3 id="Gp"> Gp - Proportional gain</h3>
Proportional gain of filter is a simple multiplier. \n
The step of output value of filter will be equal to step of input value multiplied with
proportional gain of filter with accuracy @htmlonly &plusmn;5% @endhtmlonly after time
period equal to 3 lag times (T1). \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
Y \left( t + 3 \times T_1 \right) &=& G_p \times X \left( t \right) \pm 5\%
\f}
\htmlonly </div> \endhtmlonly
On the following picture depicted the dependency of filter response from a proportional gain (Gp).
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigPt1_Gp.png" alt="SigPt1_Gp.png">
</div>
<table width="100%"></table>
@endhtmlonly
@warning Signal is limited by range (0..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.

<h3 id="T1"> T1 - Lag time</h3>
The step of output value of filter will be equal to step of input value multiplied with
proportional gain of filter with accuracy @htmlonly &plusmn;5% @endhtmlonly after time
period equal to 3 lag times (T1). \n
@htmlonly <div class="divMaxWidth"> @endhtmlonly
\f{eqnarray*}{
Y \left( t + 3 \times T_1 \right) &=& G_p \times X \left( t \right) \pm 5\%
\f}
@htmlonly </div> @endhtmlonly
On following picture depicted dependency of filter response from lag time (T1).
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigPt1_T1.png" alt="SigPt1_T1.png">
</div>
<table width="100%"></table>
@endhtmlonly
@warning Signal is limited by range (0..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.

<h3 id="Y0"> Y0 - Initial output value </h3>
Initial output value is value which will be used in first execution as output.
It should be ranged between Ymin and YMax.

<h3 id="YMin"> YMin - Minimum output value </h3>
Minimum output value.

<h3 id="YMax"> YMax - Maximum output value </h3>
Maximum output value. 

@created    19.02.2015
@changelog
-   0.3.0.0 26.06.2018
    - The MATCH signal interface version is updated to 1.4.
-   0.3.1.0 14.05.2019
    - Improved pointer error diagnostics (#26971).
-   0.4.0.0 18.06.2019
    - The MATCH signal interface version is updated to 1.5.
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
-   0.10.0.0    01.08.2022
    - The MATCH signal interface version is updated to 1.11
-   0.10.1.0    09.05.2023
    - `eSigPt1SetStaVal()` now yields output as intended (#77372)
    - Improved calculation precision.(#77526)
-   0.11.1.0  07.09.2023
    - The MATCH signal interface version is updated to 1.12
-   0.12.0.0  29.05.2024
    - The MATCH signal interface version is updated to 1.13
-   0.12.1.0  21.10.2024
    - Incremented block version because of certification reasons
-   0.13.0.0  30.09.2025
    - The MATCH signal interface version is updated to 1.14
-   0.13.1.0  30.10.2025
    - Incremented signal version because of certification reasons
-   0.14.0.0  12.02.2026
    - The MATCH signal interface version is updated to 1.15
*/
//******************************************************************************************************

#ifndef __ITFSIGPT1__
  #define __ITFSIGPT1__

    // INCLUDES ========================================================================================
    #include <ItfCoreLib.h>
    #include <ItfBasOut.h>
    #include <ItfBasConv.h>
    #include <ItfBasEleTimer.h>

    // DEFINES =========================================================================================
    // ENUMERATIONS ====================================================================================

    // STRUCTURES ======================================================================================
    //! Signal object address structure
    /*! In order to use signal object this structure must be declared */
    typedef struct
    {
        TVoid*   pvObj;    //!< [stu] - Pointer to the private signal object
        TUint16  u16Stamp; //!< Registration stamp
    }TSigPt1Adr;


    // VARIABLES =======================================================================================
    // ROTOTYPES =======================================================================================

    //a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get a version information of a signal object
    //! @retval     *cptVer     - Pointer to a versions information parameter
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigPt1VersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a signal object
    //! @retval     TRUE    - A version of a signal object is compatible with a used MATCH version
    //! @retval     FALSE   - A version of an object is incompatible with a used MATCH version
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigPt1VersionCheck( TVoid );

    //b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Creation
    //! @details    Object constructor
    //! @pre
    //!             - This signal type should be registered in MATCH environment
    //!             - An instance of the structure \ref TSigPt1Adr must be already declared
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
    extern ERetVal eSigPt1Create(TSigPt1Adr* ptSigAdr, const TChar* cpchNa );

    //c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      Initialization
    //! @pre
    //!             - The function \ref eSigPt1Create must be already successfully executed.
    //! @note
    //!             - This method must be used in initialization phase (AppInit). \n
    //!             - Controller duty cycle time should be used as the sample time if
    //!               function will be called within each controller cycle. \n
    //!               Controller duty cycle time is stored in auto code folder in file
    //!               Cfg_Ecu.c in structure gEcu_tSys.tSil.u16EcuTaskTime
    //!             - The lag time must be not lower than sample time.
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  u16Dt       - [ms]  Sample time (ECU duty cycle time)
    //! @param[in]  u16Gp       - [cus] Proportional gain
    //! @param[in]  u16T1       - [ms]  Lag (damping) time constant
    //! @param[in]  i16Y0       - [cus] Initial output value. Output at first call of cyclic function.
    //! @param[in]  i16YMin     - [cus] Minimum output value
    //! @param[in]  i16YMax     - [cus] Maximum output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_UNKNOWN       - Wrong signal object name
    //! @retval     R_ZERO          
    //! - Sample time is 0 
    //! - Proportional gain is 0
    //! @retval     R_MAXIMUM       - Sample time exceeds "CTRL_MAX_DT"
    //! @retval     R_PARAMETER     - Lag time is less than u16Dt/2
    //! @retval     R_MINMAX        - Minimum output value is not less than maximum output value
    //! @retval     R_RANGE         - Initial output value is out of range [ minimum ... maximum ]
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPt1Init( TSigPt1Adr  *ptSigAdr,
                                TUint16     u16Dt,
                                TUint16     u16Gp,
                                TUint16     u16T1,
                                TInt16      i16Y0,
                                TInt16      i16YMin,
                                TInt16      i16YMax);

    //d) Calculation / execution function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Calculation / Execution
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in run (execution) phase (AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  i16X        - [cus] Input value of signal
    //! @retval     OKAY        - [cus] Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigPt1(TSigPt1Adr* ptSigAdr, TInt16 i16X);

    //e) Set function(s)

  //--------------------------------------------------------------------------------------------------
    //! @brief      Set the limits of output range
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  i16YMin     - [cus] Minimum output value
    //! @param[in]  i16YMax     - [cus] Maximum output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action because of incorrect initialization
    //! @retval     R_MINMAX        - Minimum output value is not less than maximum output value
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPt1SetRange(TSigPt1Adr* ptSigAdr, TInt16 i16YMin, TInt16 i16YMax);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the calculation parameters
    //! @details    Set the proportional gain and lag (damping) time constant.
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  u16Gp       - [cus] Proportional gain
    //! @param[in]  u16T1       - [ms]  Lag (damping) time constant
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action because of incorrect initialization
    //! @retval     R_ZERO          - Sample / cycle time is equal to 0
    //! @retval     R_PARAMETER     - Lag time is less than the sample time
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPt1CalcParam(TSigPt1Adr* ptSigAdr, TUint16 u16Gp, TUint16 u16T1);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set status (output value) of signal object
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @param[in]  i16Y0       - [cus] Output value of signal
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action because of incorrect initialization
    //! @retval     R_RANGE         - Set output value out of range [minimum ... maximum]
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal is not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPt1SetStaVal(TSigPt1Adr* ptSigAdr, TInt16 i16Y0);

    //e) Get function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get name of signal object
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     != NULL     - Set signal name
    //! @retval     NULL        - Name is not valid
    //--------------------------------------------------------------------------------------------------
    extern TChar* pchPt1GetName(TSigPt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get initialization status of signal object
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method can be used in initialization / run phase
    //!             ( AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     R_OKAY          - Faultless status
    //! @retval     R_XXXX          - All of the return values of the function \ref eSigPt1Init
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPt1GetInitSta(TSigPt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last input value of signal object
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     OKAY        - Input value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigPt1GetInpVal( TSigPt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last output value of signal object
    //! @details    Output value will not be calculated, instead of it, result of previous calculation
    //!             will be returned.
    //! @pre
    //!             - The function \ref eSigPt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @retval     OKAY        - Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigPt1GetOutVal( TSigPt1Adr* ptSigAdr);

#endif
