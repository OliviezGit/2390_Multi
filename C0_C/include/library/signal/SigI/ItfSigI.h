//******************************************************************************************************
/*!
@file    ItfSigI.h
@version 1.13.0.0
@brief   \htmlonly
<span><img class="imgBriefImage" src="SigI32x32.png" alt="SigI32x32.png"></span>
<span class="spanBriefText">Signal Function "I - Integrator" (<b>SigI</b>)</span>
\endhtmlonly

@details
The "I" signal element is designed to integrate a input signal over time.
In Laplace domain the transfer function is \n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G\left(s\right) &=& \frac{1}{T_I\;s}
\f}
\htmlonly </div> \endhtmlonly
Where: <b>Ti</b> - integration time constant.
\n
The sampling (sample time Ts) for implementation is done by trapezoidal rule.
The equation in z-domain is\n
\htmlonly <div class="divMaxWidth"> \endhtmlonly
\f{eqnarray*}{
G\left(z\right) &=& \frac{ T_s\;\left(z+1\right)}{2\;T_I\;\left(z-1\right)}
\f}
\htmlonly </div> \endhtmlonly
Controller duty cycle time should be used as the sample time if function will be called within each
controller cycle.

### Input Parameters
  - `i16X` - [cus] Input value of a signal in the function \ref i16SigI

### Output Parameters
  - [cus] Return value of the function \ref i16SigI

## Initialization Parameters

<h3 id="Dt"> Dt - Sample Time </h3>
Sample time is time period between signal calculations (executions), sample time allows you to control
sample rate - quantity of executions per second. \n
Usually sample time should be equal to task time (duty cycle) of used controller.\n
The set task time can be found within automatically generated code files ("Autocode") in file called
"Cfg_Ecu.c" in the structure with main controller settings - gEcu_tSys.tSil.u16EcuTaskTime. \n
\n

<h3 id="Ti">Ti - Integration Time</h3>
Integration time is the time period required to receive integrated input value as an output.
For example:
- Input value is 500 [custom], and integration time is 10 [ms], then output value will be equal
  to 500 [custom] after 10 [ms].
- Input value is 500 [custom], and integration time is 100 [ms], then output value will be equal
  to 500 [custom] after 100 [ms].

Following examples are depicted below.
@htmlonly
<div class="divMaxWidth">
  <img width=100% align="center" src="SigI_Ti.png" alt="SigI_Ti.png">
</div>
<table width="100%"></table>
@endhtmlonly
@warning Signal is limited by range (-1000..1000) in this example.
         Be aware that response (behavior) may differs with another signal limits.


<h3 id="Y0">Y0 - Initial Output Value </h3>
Initial output value is value which will be used in first execution as output.
It should be ranged between minimal and maximal limits.

<h3 id="YMin">Ymin - Minimal Output Value </h3>
Minimal limit of output value, if value within calculation will fall below this limit,
then calculated value will be set to this minimal limit and provided to output.

<h3 id="YMax">Ymax - Maximal Output Value </h3>
Maximal limit of output value, if value within calculation will exceed this limit,
then calculated value will be set to this maximal limit and provided to output.

@created    02.03.2015
@changelog
-           19.01.2016
    - ItfSigBasEle.h renamed to ItfBasStruc.h in MATCH 06.09.XX.XX.
-   1.2.0.0 26.06.2018
    - The MATCH signal interface version is updated to 1.4.
-   1.2.1.0 14.05.2019
    - Improved pointer error diagnostics (#26971).
-   1.3.0.0 18.06.2019
    - The MATCH signal interface version is updated to 1.5.
-   1.4.0.0 26.02.2020
    - The MATCH Signal interface version is updated to 1.6.
-   1.5.0.0 26.06.2020
    - The MATCH signal interface version is updated to 1.7.
-   1.6.1.0 25.08.2020 
    - The MATCH signal interface version is updated to 1.8.
-   1.7.0.0  04.05.2021
    - The MATCH signal interface version is updated to 1.9
-   1.8.0.0  11.01.2022
    - The MATCH signal interface version is updated to 1.10
-   1.9.0.0  01.08.2022
    - The MATCH signal interface version is updated to 1.11
-   1.10.1.0  07.09.2023
    - The MATCH signal interface version is updated to 1.12
-   1.11.0.0  29.05.2024
    - The MATCH signal interface version is updated to 1.13
-   1.11.1.0  21.10.2024
    - Incremented signal version because of certification reasons
-   1.12.0.0  30.09.2025
    - The MATCH signal interface version is updated to 1.14
-   1.12.1.0  30.10.2025
    - Incremented signal version because of certification reasons
-   1.13.0.0  12.02.2026
    - The MATCH signal interface version is updated to 1.15
*/
//******************************************************************************************************

#ifndef __ITFSIGI__
  #define __ITFSIGI__

    // INCLUDES ========================================================================================
    #include <ItfCore.h>
    #include <ItfBasStruc.h>

    //! Signal object address structure
    /*! In order to use signal object this structure must be declared */
    typedef struct
    {
        TVoid*   pvObj;    //!< [stu] - Pointer to the private signal object
        TUint16  u16Stamp; //!< Registration stamp
    }TSigIAdr;

    // VARIABLES =======================================================================================

    // PROTOTYPES ======================================================================================

    //a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get a version information of a signal object
    //! @retval     *cptVer     - Pointer to a versions information parameter
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigIVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
   //! @brief      Check a version compatibility of a signal object
   //! @retval     TRUE    - A version of a signal object is compatible with a used MATCH version
   //! @retval     FALSE   - A version of an object is incompatible with a used MATCH version
   //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigIVersionCheck( TVoid );

    //b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Creation
    //! @details    Object constructor
    //! @pre
    //!             - This signal type should be registered in MATCH environment
    //!             - An instance of the structure \ref TSigIAdr must be already declared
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
    extern  ERetVal eSigICreate(        TSigIAdr*   ptSigAdr,
                                const   TChar*      cpchNa);

    //c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      Initialization
    //! @pre
    //!             - The function \ref eSigICreate must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization phase (AppInit). \n
    //!             - Controller duty cycle time should be used as the sample time if
    //!               function will be called within each controller cycle. \n
    //!               Controller duty cycle time is stored in auto code folder in file
    //!               Cfg_Ecu.c in structure gEcu_tSys.tSil.u16EcuTaskTime
    //!             - Integration time must be not lower than sample / duty cycle time.
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  u16Dt       - [ms]  Sample time (ECU duty cycle time)
    //! @param[in]  u16Ti       - [ms]  Integration time constant
    //! @param[in]  i16Y0       - [cus] Initial output value. Output at first call of cyclic function.
    //! @param[in]  i16YMin     - [cus] Minimal output value
    //! @param[in]  i16YMax     - [cus] Maximal output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_UNKNOWN       - Wrong signal object name
    //! @retval     R_ZERO          - Sample / cycle time equal to 0
    //! @retval     R_MAXIMUM       - Sample / duty cycle time is higher than maximal allowed (CTRL_MAX_DT)
    //! @retval     R_PARAMETER     - Integration time (Ti) is lower than cycle time (Dt)
    //! @retval     R_MINMAX        - Minimal value is not lower than maximal range value
    //! @retval     R_RANGE         - Initial value out of range or (min..max)
    //! @retval     R_OVERFLOW      - Overflow
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigIInit(  TSigIAdr*   ptSigAdr,
                                TUint16     u16Dt,
                                TUint16     u16Ti,
                                TInt16      i16Y0,
                                TInt16      i16YMin,
                                TInt16      i16YMax);

    //d) Calculation / execution function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Calculation / Execution
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in run (execution) phase (AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to a signal address structure
    //! @param[in]  i16X        - [cus] Input value of signal
    //! @retval     OKAY        - [cus] Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern  TInt16  i16SigI(TSigIAdr*   ptSigAdr,
                            TInt16      i16X);

    //e) Set function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set output range for signal "I"
    //! @details    Set minimal and maximal limits for output of the signal object.
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "I" address structure
    //! @param[in]  i16YMin     - [cus] Minimum output value
    //! @param[in]  i16YMax     - [cus] Maximum output value
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action, because of incorrect initialization
    //! @retval     R_MINMAX        - Minimal value is not lower than maximal range value
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal object is not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigISetRange(  TSigIAdr*   ptSigAdr,
                                    TInt16      i16YMin,
                                    TInt16      i16YMax);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set calculation parameters for signal "I"
    //! @details    Set integration time for signal object.
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "I" address structure
    //! @param[in]  u16Ti       - [ms] Integration time constant
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action, because of incorrect initialization
    //! @retval     R_ZERO          - Sample / cycle time equal to 0
    //! @retval     R_PARAMETER     - Integration time (Ti) is lower than cycle time (Dt)
    //! @retval     R_NULL_POINTER  - Null Pointer
    //! @retval     R_ADDRESS       - Wrong signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigICalcParam( TSigIAdr*   ptSigAdr,
                                    TUint16     u16Ti);


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set status (output value) of signal "I"
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "I" address structure
    //! @param[in]  i16Y0       - [cus] Output value of signal
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NOACT         - No action, because of incorrect initialization
    //! @retval     R_RANGE         - Set value is out of range
    //! @retval     R_NULL_POINTER  - One of arguments is null pointer
    //! @retval     R_ADDRESS       - Wrong address of signal object
    //! @retval     R_NOT_REGISTRY  - Signal is not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigISetStaVal(TSigIAdr* ptSigAdr, TInt16 i16Y0);

    //f) Get function(s)

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get name of signal "I"
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "I" address structure
    //! @retval     != NULL     - Set signal name
    //! @retval     NULL        - Name is not valid
    //--------------------------------------------------------------------------------------------------
    extern  TChar*  pchSigIGetName( TSigIAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get initialization status of signal object
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method can be used in initialization / run phase
    //!             ( AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal address structure
    //! @retval     R_OKAY          - Faultless status
    //! @retval     R_XXXX          - All of the return values of the function \ref eSigIInit
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal eSigIGetInitSta(TSigIAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last input value of signal "I"
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @param[in]  ptSigAdr    - [stu] Pointer to signal "I" address structure
    //! @retval     OKAY        - Input value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern  TInt16  i16SigIGetInpVal(   TSigIAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get last output value of signal "I"
    //! @details    Output value will not be calculated, instead of it, result of previous calculation
    //!             will be returned.
    //! @pre
    //!             - The function \ref eSigIInit must be already successfully executed.
    //! @note
    //!             - Method must be used in initialization / run phase
    //!             (AppInit / AppRun).
    //! @retval     OKAY        - Output value of signal
    //! @retval     ERROR       - If pointer to signal is wrong, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigIGetOutVal(TSigIAdr* ptSigAdr);


#endif
