//*************************************************************************************************
/*!
@file       ItfSigSwd.h
@brief      \htmlonly <span><img class="imgBriefImage" src="SigSwd32x32.png" alt="SigSwd32x32.png"></span><span class="spanBriefText">Signal Function "Dual Switch" (<b>SigSwd</b>)</span>\endhtmlonly
@version 0.14.0.0
\n
The Dual Switch Signal generates a dual switch output from two TBit2 input signals bi2InpMas and bi2InpSla as described in the following table:
\n\n
|   bi2InpMas   |   bi2InpSla   |   SWD_TYP0_NO_NC  |   SWD_TYP1_NC_NO  |   SWD_TYP2_NO_NO  |   SWD_TYP3_NC_NC  |
|---------------|---------------|-------------------|-------------------|-------------------|-------------------|
|   BI2_OFF     |   BI2_ON      |   BI2_OFF         |   BI2_ON          |   BI2_ERROR       |   BI2_ERROR       |
|   BI2_ON      |   BI2_OFF     |   BI2_ON          |   BI2_OFF         |   BI2_ERROR       |   BI2_ERROR       |
|   BI2_OFF     |   BI2_OFF     |   BI2_ERROR       |   BI2_ERROR       |   BI2_OFF         |   BI2_ON          |
|   BI2_ON      |   BI2_ON      |   BI2_ERROR       |   BI2_ERROR       |   BI2_ON          |   BI2_OFF         |
\n\n
Switching from on to off is done with debounce time u16DebTimOff, from off to on with debounce time u16DebTimOn and to error with u16DebTimErr.
\n
\htmlonly
<img src="SigSwdBlockDiagram.png" width="600"  alt="into", align="center" >
\endhtmlonly
\n

@created    18.02.2015
@changelog
-   0.3.0.0  26.06.2018
    - The MATCH signal interface version is updated to 1.4.
-   0.3.2.0  14.05.2019
    - Improved pointer error diagnostics (#26971).
-   0.4.0.0  18.06.2019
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
//*************************************************************************************************

#ifndef __ITFSIGSWD__
    #define __ITFSIGSWD__

// INCLUDES =======================================================================================
    #include <ItfBasEleTimer.h>
    #include <ItfCore.h>
    #include <ItfCoreBoard.h>

// DEFINES & ENUMS  ===============================================================================
    // Types of Dual ON/OFF-Switches

    //! Signal Swd In Type
    typedef enum
    {
        SWD_INPUT_MASTER,       //!<  0 - Input Master Signal
        SWD_INPUT_SLAVE         //!<  1 - Input Slave Signal
    }ESwdInTyp;

    //! Signal Swd Block
    typedef enum
    {
        SWD_TYP0_NO_NC,         //!<  0 - Type no+nc - common
        SWD_TYP1_NC_NO,         //!<  1 - Type nc+no - inverse
        SWD_TYP2_NO_NO,         //!<  2 - Type no+no - 00->11
        SWD_TYP3_NC_NC,         //!<  3 - Type nc+nc - 11->00
        SWD_TYPS_MAX            //!<  Max. count of SWD types
    } ESwdTyp;

// CONFIGURATION STRUCTURE =========================================================================
    //! Signal Swd Block
    typedef struct
    {
        TVoid*      pvObj;       //!< [STU] - Pointer to the private Signal
        TUint16     u16Stamp;    //!< Registration stamp
    }TSigSwdAdr;

// VARIABLES =======================================================================================

// ROTOTYPES =======================================================================================

//a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Signal SWD Version information
    //! @retval     *cptVer - Pointer of Versions information
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigSwdVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Signal SWD Version check
    //! @retval     TRUE   - is correct
    //! @retval     FALSE  - is incorrect
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigSwdVersionCheck( TVoid );

//b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      Swd - Signal Constructor
    //! @param[in]  ptSigAdr       - [SIG] Swd Signal address
    //! @param[in]  cpchNa         - [STR]Swd signal Name
    //! @retval     R_OKAY         - Okay
    //! @retval     R_NULL_POINTER - Null Pointer
    //! @retval     R_NOT_NAME     - Name is not valid
    //! @retval     R_MEMORY       - No more memory
    //! @retval     R_NOT_REGISTRY - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigSwdCreate( TSigSwdAdr *ptSigAdr, const TChar* cpchNa );

//c) Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd - Initialization of Signal
    //! @param[in]  ptSigAdr     - [SIG] Swd Signal address
    //! @param[in]  eSwdTyp      - [ENU] Type of Dual Switch
    //! @param[in]  u16DebTimOn  - [ms]  Debounce Time Changing To ON Status
    //! @param[in]  u16DebTimOff - [ms]  Debounce Time Changing To OFF Status
    //! @param[in]  u16DebTimErr - [ms]  Debounce Time Changing to and from Error Status
    //! @param[in]  bi2SetSta    - [DEF] Switch Initialization Status
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_UNKNOWN       - Wrong Signal Name
    //! @retval     R_RANGE         - Set value out of range or min>max limit
    //! @retval     R_PARAMETER      - Wrong Parameters or Type
    //! @retval     R_OVERFLOW      - Overflow
    //! @retval     R_NULL_POINTER  - Null Pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigSwdInit( TSigSwdAdr* ptSigAdr, ESwdTyp eSwdTyp, TUint16 u16DebTimOn, TUint16 u16DebTimOff, TUint16 u16DebTimErr, TBit2 bi2SetSta);

//d)  Status set and access functions

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd      - Get signal name
    //! @param[in]  ptSigAdr    - Signal address
    //! @retval     != NULL     - Get signal name
    //! @retval     NULL        - Name not valid
    //--------------------------------------------------------------------------------------------------
    extern TChar* pchSigSwdGetName(TSigSwdAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd  - Get initialization status
    //! @param[in]  ptSigAdr - [SIG] Swd Signal address
    //! @retval     R_OKAY          - faultless status
    //! @retval     R_NULL_POINTER  - Null Pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigSwdGetInitSta(TSigSwdAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd  - Set state variabels
    //! @param[in]  ptSigAdr    - [SIG] Swd Signal address
    //! @param[in]  bi2SetSta   - [DEF] Switch initialization status
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_RANGE         - Set value out of range
    //! @retval     R_NULL_POINTER  - Null Pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigSwdSetStaVal( TSigSwdAdr* ptSigAdr, TBit2 bi2SetSta );

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd  - Get DIN Input Status
    //! @param[in]  ptSigAdr - [SIG] Swd Signal address
    //! @param[in]  eInSig   - [ENU] Input type
    //! @retval     OKAY     - [DEF] Dual Switch Status
    //! @retval     ERROR    - If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBit2 bi2SigSwdGetInpSta( TSigSwdAdr* ptSigAdr, ESwdInTyp eInSig );

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd  - Get Dual Switch state
    //! @param[in]  ptSigAdr - [SIG] Swd Signal address
    //! @retval     OKAY     - [DEF] Dual Switch Status
    //! @retval     ERROR    - If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBit2 bi2SigSwdGetOutSta( TSigSwdAdr* ptSigAdr );

    //--------------------------------------------------------------------------------------------------
    //! @brief      TSigSwd  - Get and Reset Switching Event (if the event is TRUE, calling the function sets it to FALSE)
    //! @param[in]  ptSigAdr - [SIG] Swd Signal address
    //! @retval     OKAY     - (TRUE/FALSE)
    //! @retval     ERROR    - If wrong ptSigAddr or signal is not initialized, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigSwdGetEve( TSigSwdAdr* ptSigAdr );

//e)  Cyclic Signal Function(s) based on time

    //--------------------------------------------------------------------------------------------------
    //! @brief      SigSwd  - Calculation Algorithm
    //! @param[in]  ptSigAdr    - [SIG] Swd Signal address
    //! @param[in]  bi2InpMas   - [DEF] Input Status Master
    //! @param[in]  bi2InpSla   - [DEF] Input Status Slave
    //! @retval     OKAY        - [DEF] Dual Switch Status
    //! @retval     ERROR       - If wrong ptBlo-Addr, return value is '0'
    //--------------------------------------------------------------------------------------------------
    extern TBit2 bi2SigSwd( TSigSwdAdr* ptSigAdr, TBit2 bi2InpMas, TBit2 bi2InpSla );

#endif
