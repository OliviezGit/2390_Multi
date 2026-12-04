//******************************************************************************************************
/*!
@file    ItfSigPdt1.h
@version 0.14.0.0
@brief   \htmlonly
<span><img class="imgBriefImage" src="SigPdt132x32.png" alt="SigPdt132x32.png"></span>
<span class="spanBriefText">Signal Function "PDT1 - Compensator" (<b>SigPdt1</b>)</span>
\endhtmlonly

@details
The PDT1 signal object is designed to fulfill the following lead - lag transfer function in
Laplace domain: \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G\left(s\right) &=& G_p\;\left(1 + \frac{T_d\;s}{1+T_1\;s}\right)
\f}
\htmlonly </div> \endhtmlonly
Where
- <b>Gp</b> - is the filter proportion gain;
- <b>Td</b> - the lead/differentiation time constant;
- <b>T1</b> - lag (damping) time constant.

The sampling (sample time is Ts) for implementation in code is done by a first order approximation. \n
\n
The equation in z-domain:\n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G\left(z\right) &=& G_p\frac{ \left(T_d+T_s+T_1\right)z-\left(T_d+T_1\right)}{\left(T_s+T_1\right)z-T_1}
\f}
\htmlonly </div> \endhtmlonly
Controller duty cycle time should be used as the sample time if function will be called within each controller cycle.

### Input parameters
  - `i16X` - [cus] Input value of a signal in the function \ref i16SigPdt1

### Output parameters
  - [cus] Return value of the function \ref i16SigPdt1

## Initialization parameters

<h3 id="Dt"> Dt - Sample (task) time </h3>
Sample time is time period between signal calculations (executions), sample time allows you to control
sample rate - quantity of executions per second. \n
Usually sample time should be equal to task time (duty cycle) of used controller.\n
The set task time can be found within automatically generated code files ("Autocode") in file called
"Cfg_Ecu.c" in the structure with main controller settings - gEcu_tSys.tSil.u16EcuTaskTime.

<h3 id="T1"> Lag time (T1) </h3>
The step of output value of filter will be equal to step of input value multiplied with proportional
gain of filter with accuracy @htmlonly &plusmn;5% @endhtmlonly  \n after time period equal to 3 lag times (T1). \n
( If differentiation time is not lower than lag time ) \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
Y \left( t + 3 \times T_1 \right) &=& G_p \times X \left( t \right)
\f}
\htmlonly </div> \endhtmlonly
On following picture depicted dependency of filter response from lag time (T1).
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigPdt1_T1.png" alt="SigPdt1_T1.png">
</div>
<table width="100%"></table>
@endhtmlonly
@warning Signal is limited by range (0..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.


<h3 id="Gp"> Gp - Proportional gain</h3>
Proportional gain of filter is a simple multiplier. \n
The step of output value of filter will be equal to step of input value multiplied with proportional
gain of filter with accuracy @htmlonly &plusmn;5% @endhtmlonly  \n after time period equal to 3 lag times (T1). \n
( If differentiation time is not lower than lag time ) \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
Y \left( t + 3 \times T_1 \right) &=& G_p \times X \left( t \right) \pm 5\%
\f}
\htmlonly </div> \endhtmlonly
On following picture depicted dependency of filter response from proportional gain (Gp).
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigPdt1_Gp.png" alt="SigPdt1_Gp.png">
</div>
<table width="100%"></table>
@endhtmlonly
@warning Signal is limited by range (0..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.


<h3 id="Td">Differentiation time(Td)</h3>
Derivative of the input signal is calculated within differentiation time period and
will adjust filter value while it will be changing. \n
Influence of differential adjustment will be maximal when differentiation time is
equal to sample (duty cycle) time.\n
@note
- If <b>differentiation time is set to '0'</b> then signal will be working as usual operation of multiplication. \n
  input signal will be multiplied with proportional gain, and <b>lag time will have no effect</b>. \n
- So if you want to exclude only the influence of differentiation, then set differentiation time to 60000 [ms].

\n
On following picture depicted dependency of filter response from differentiation time (Td).
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigPdt1_Td.png" alt="SigPdt1_Td.png">
</div>
<table width="100%"></table>
@endhtmlonly

@warning Signal is limited by range (0..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.


<h3 id="Y0"> Y0 - Initial output value </h3>
Initial output value is value which will be used in first execution as output.
It should be ranged between minimal and maximal limits.

<h3 if="YMin"> YMin - Minimal output value </h3>
Minimal limit of output value, if value within calculation will fall below this limit,
then calculated value will be set to this minimal limit and provided to output.

<h3 id="YMax"> YMax - Maximal output value </h3>
Maximal limit of output value, if value within calculation will exceed this limit,
then calculated value will be set to this maximal limit and provided to output.

@created    26.02.2015
@changelog
-           19.01.2016
    - ItfSigBasEle.h renamed to ItfBasStruc.h in MATCH 06.09.XX.XX.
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
-   0.10.0.0  01.08.2022
    - The MATCH signal interface version is updated to 1.11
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

#ifndef __ItfSIGPDT1__
  #define __ItfSIGPDT1__

    // INCLUDES ========================================================================================

    #include <ItfCore.h>
    #include <ItfBasStruc.h>

    // DEFINES =========================================================================================
    // ENUMERATIONS ====================================================================================
    // STRUCTURES ======================================================================================

    //! Signal object address structure
    /*! In order to use signal object this structure must be declared */
    typedef struct
    {
        TVoid*   pvObj;    //!< [stu] - Pointer to the private signal object
        TUint16  u16Stamp; //!< Registration stamp
    }TSigPdt1Adr;

    // VARIABLES =======================================================================================
    // PROTOTYPES ======================================================================================

    //a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get a version information of a signal object
    //! @retval     *cptVer     - Pointer to a versions information parameter
    //--------------------------------------------------------------------------------------------------
    extern  const   TVerChapCom *cptSigPdt1VersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a signal object
    //! @retval     TRUE    - A version of a signal object is compatible with a used MATCH version
    //! @retval     FALSE   - A version of an object is incompatible with a used MATCH version
    //--------------------------------------------------------------------------------------------------
    extern  TBoolean boSigPdt1VersionCheck( TVoid );

    //b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Creation
    //! @details    Object constructor
    //! @pre
    //!             - This signal type should be registered in MATCH environment
    //!             - An instance of the structure \ref TSigPdt1Adr must be already declared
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
    extern  ERetVal eSigPdt1Create(         TSigPdt1Adr*    ptSigAdr,
                                    const   TChar*          cpchNa );

    //c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      Initialization
    //! @pre
    //!             - The function \ref eSigPdt1Create must be already successfully executed.
    //! @note
    //!             - This method must be used in initialization phase (AppInit). \n
    //!             - Controller duty cycle time should be used as the sample time if
    //!               function will be called within each controller cycle. \n
    //!               Controller duty cycle time is stored in auto code folder in file
    //!               Cfg_Ecu.c in structure gEcu_tSys.tSil.u16EcuTaskTime
    //!             - Differentiation time must be not lower than duty cycle or equal to 0.
    //!               <a href="#Gp">More info</a>
    //!             - Lag time must be not lower than duty cycle.
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  u16Dt       - [ms]  Sample time (ECU duty cycle time)
    //! @param[in]  u16Gp       - [cus] Proportional gain
    //! @param[in]  u16Td       - [ms]  Differentiation time constant
    //! @param[in]  u16T1       - [ms]  Lag (damping) time constant
    //! @param[in]  i16Y0       - [cus] Initial output value. Output at first call of cyclic function.
    //! @param[in]  i16YMin     - [cus] Minimal output value
    //! @param[in]  i16YMax     - [cus] Maximal output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_UNKNOWN       - Wrong signal object name
    //! @retval     R_ZERO          - Sample / cycle time equal to 0
    //! @retval     R_RANGE         - Initial output value is out of range [minimal ... maximal]
    //! @retval     R_PARAMETER     - Lag time (T1) or differentiation time (Td) less than sample time (Dt)
    //! @retval     R_MAXIMUM       - Sample / duty cycle time is higher than maximal allowed (CTRL_MAX_DT)
    //! @retval     R_MINMAX        - Minimal value is not lower than maximal
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigPdt1Init(   TSigPdt1Adr*    ptSigAdr,
                                    TUint16         u16Dt,
                                    TUint16         u16Gp,
                                    TUint16         u16Td,
                                    TUint16         u16T1,
                                    TInt16          i16Y0,
                                    TInt16          i16YMin,
                                    TInt16          i16YMax);

    //d) Calculation / execution function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Calculation / Execution
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in run (execution) phase (AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  i16X        - [cus] Input value of signal
    //! @retval     OKAY        - [cus] Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern  TInt16  i16SigPdt1( TSigPdt1Adr*    ptSigAdr,
                                TInt16          i16X);

    //e) Set function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set output range for signal object
    //! @details    Set minimal and maximal limits for output of the signal object.
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @param[in]  i16YMin     - [cus] Minimum output value
    //! @param[in]  i16YMax     - [cus] Maximum output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action, because of incorrect initialization
    //! @retval     R_MINMAX        - Minimal value is not lower than maximal range value
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigPdt1SetRange(   TSigPdt1Adr*    ptSigAdr,
                                        TInt16          i16YMin,
                                        TInt16          i16YMax);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set calculation parameters for signal object
    //! @details    Set proportional gain, differentiation time and lag time for signal object.
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @param[in]  u16Gp       - [cus] Proportional gain
    //! @param[in]  u16Td       - [ms]  Differentiation time constant
    //! @param[in]  u16T1       - [ms]  Lag (damping) time constant
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action, because of incorrect initialization
    //! @retval     R_ZERO          - Sample / cycle time equal to 0
    //! @retval     R_PARAMETER     - Lag time (T1) or differentation time (Td) less than sample time (Dt)
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigPdt1CalcParam ( TSigPdt1Adr*    ptSigAdr,
                                        TUint16         u16Gp,
                                        TUint16         u16Td,
                                        TUint16         u16T1);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set status (output value) of signal object
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @param[in]  i16Y0       - [cus] Output value of signal
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action because of incorrect initialization
    //! @retval     R_RANGE         - Set output value out of range [minimal ... maximal]
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigPdt1SetStaVal(  TSigPdt1Adr*    ptSigAdr,
                                        TInt16          i16Y0);

    //f) Get function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get name of signal object
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     != NULL     - Set signal name
    //! @retval     NULL        - Name is not valid
    //--------------------------------------------------------------------------------------------------
    extern  TChar*  pchSigPdt1GetName(  TSigPdt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get initialization status of signal object
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method can be used in initialization / run phase
    //!             ( AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     R_OKAY          - Faultless status
    //! @retval     R_XXXX          - All of the return values of the function \ref eSigPdt1Init
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigPdt1GetInitSta(TSigPdt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last input value of signal object
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     OKAY        - Input value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigPdt1GetInpVal(TSigPdt1Adr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last output value of signal object
    //! @details    Output value will not be calculated, instead of it, result of previous calculation
    //!             will be returned.
    //! @pre
    //!             - The function \ref eSigPdt1Init must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     OKAY        - Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigPdt1GetOutVal(TSigPdt1Adr* ptSigAdr);

#endif
