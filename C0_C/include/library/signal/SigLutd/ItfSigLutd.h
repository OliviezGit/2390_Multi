//*************************************************************************************************
/*!
@version 0.14.0.0
*/
//! @file ItfSigLutd.h
//! @briefWithImage{SigLutd32x32.png
//! ,Signal Function "Double Lookup Table"
//! ,SigLutd}
//!
//! @details
//! With the signal function "Double Lookup Table" an input \p i16X can be mapped to an output \p i16Y separately for each direction.
//!
//!\htmlonly<img src="SigLutd_Schematic.png" width="400"  alt="SigLutd_Schematic.png", align="left" >\endhtmlonly
//!\htmlonly <br clear="all"> \endhtmlonly
//!
//! The LUT characteristic (graph) for each direction (negative (x<0) and positive (x>0)) is defined separately by up to 100 value pairs (X,Y) called \ref TPntI16 "nodes".\n
//! In case of negative direction: X values for the nodes have to be <0 and strictly monotonically decreasing.\n
//! In case of positive direction: X values for the nodes have to be >0 and strictly monotonically increasing.\n
//! In between nodes the graph is linearly interpolated (separately for each characteristic).
//! The result for input values which are not covered by the graph are determined by the selected \ref ELutdMode option. \n
//! The image below shows an example characteristics (graphs) with three nodes and the behaviour for each respective option: \n
//!
//!Configuration for positive direction:
//!| Node No. | X        | Y       |
//!|:--------:|:--------:|:-------:|
//!| 1        | 50       | 100     |
//!| 2        | 100      | 125     |
//!| 3        | 200      | 200     |
//!
//!Configuration for negative direction:
//!| Node No. | X        | Y       |
//!|:--------:|:--------:|:-------:|
//!| 1        | -50      | -100    |
//!| 2        | -100     | -125    |
//!| 3        | -200     | -200    |
//!
//! \htmlonly<img src="SigLutdGraph.png" width="800"  alt="into", align="center" >\endhtmlonly
//! \htmlonly <br clear="all"> \endhtmlonly\n\n
//!
//!### Calculation functions
//!The output Y will be computed each time one of the three cyclic functions is called.
//!- \ref i16SigLutd,
//!- \ref eSigLutdDir
//!
//!### Example
//!In this example a look-up table with 3 nodes in each direction will be set up.
//!
//! Firstly, for creation, a namespace for the \ref TSigLutdAdr "address object" needs to be declared globally.
//! It will be called \p tLutd where the prefix \p t is chosen as a struct identifier:
//!
//!@code
//!    static TSigLutdAdr  tSigLutd;
//!@endcode
//!
//! Additionally characteristic (graph) for each direction (negative (x<0) and positive (x>0)) is defined globally as a node arrays:
//!
//!@code
//!static TPntI16    atPointsPos[3]={
//!    //    x   y
//!    {    10,  0},//00
//!    {   100,  5},//01
//!    {  1000, 10},//02
//!};
//!
//!static TPntI16    atPointsNeg[3]={
//!    //    x   y
//!    {    -10,  0},//00
//!    {   -100,  5},//01
//!    {  -1000, 10},//02
//!};
//!@endcode
//!
//!During `eAppStartUp()` the signal will be \ref eSigLutdCreate "created".
//!
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!ERetVal eAppStartUp( TVoid )
//!{
//!    ERetVal eRetVal;
//!
//!    // Name needs to be chosen (e.g. "Output1")
//!    // The amount of nodes in each direction has to be defined (e.g. 3)
//!    eRetVal=eSigLutdCreate(&tSigLutd,"Output1",3, 3);
//!
//!    return eRetVal;
//!}
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!
//!During \ref eAppInit "application initialization" the signal needs to be \ref eSigLutIdnit "initialized".
//!
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!ERetVal eAppInit( TVoid )
//!{
//!    ERetVal eRetVal;
//!
//!    eRetVal=eSigLutdInit(&tSigLutd,LUTDMOD_LIMITATION,LUTDMOD_LIMITATION,3,atPointsPos,3, atPointsNeg);
//!
//!    return eRetVal;
//!}
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!
//!Now, during the \ref vAppRun "application run phase", any of the calculation or reconfiguring functions may be called:
//!
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//! TVoid vAppRun(TCoreInp *ptCoreInp, TCoreOut *ptCoreOut)
//! {
//!     TInt16 i16Val;
//!
//!     // Calulate output Y for input X=150:
//!     i16Val = i16SigLutd(&tLutd,150);
//!
//!     // Read the Y value of last node.
//!     // In this example the following call will return 10.
//!     eRetVal=eSigLutdGetYLastNode(&tLutd, BI3_POS, &i16Val);
//!
//!     // ...
//! }
//! ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//!
//!@changelog
//!-   19.01.2016
//!    - ItfSigBasEle.h renamed to ItfBasStruc.h in MATCH 06.09.XX.XX.
//!-   0.3.0.0  26.06.2018
//!    - The MATCH signal interface version updated to 1.4.
//!-   0.3.2.0  14.05.2019
//!    - Improved pointer error diagnostics (#26971).
//!-   0.4.0.0  18.06.2019
//!    - The MATCH signal interface version updated to 1.5.
//!-   0.5.0.0 26.02.2020
//!    - The MATCH Signal interface version is updated to 1.6.
//!    - Revised doxygen
//!-   0.6.0.0 26.06.2020
//!    - The MATCH signal interface version is updated to 1.7.
//!-   0.7.1.0 25.08.2020
//!    - The MATCH signal interface version is updated to 1.8.
//!-   0.8.0.0  04.05.2021
//!    - The MATCH signal interface version is updated to 1.9
//!-   0.9.0.0  11.01.2022
//!    - The MATCH signal interface version is updated to 1.10
//!-   0.10.0.0  01.08.2022
//!    - The MATCH signal interface version is updated to 1.11
//!-   0.11.1.0  07.09.2023
//!    - The MATCH signal interface version is updated to 1.12
//!-   0.12.0.0  29.05.2024
//!    - The MATCH signal interface version is updated to 1.13
//!-   0.12.1.0  21.10.2024
//!    - Incremented block version because of certification reasons
//!-   0.12.2.0  27.02.2025
//!    - Bugfix: Corrected checking and overtaking of configuration (#112543)
//!    - Bugfix: Corrected calculation (#112543)
//!    - Bugfix: Signal doesn't modify or invert configuered values Y of nodes (#112543)
//!    - Changed: Renamed parameter u8Dir of i16SigLutdGetYOffSet() (#112544).
//!               New name: bi3Dir.
//!    - Changed: Data type of parameter bi3Dir of i16SigLutdGetYOffSet() (#112544).
//!               New datype TBit3
//!    - Changed: Value of parameter of bi3Dir of i16SigLutdGetYOffSet() is now checked (#112544).
//!    - Changed: renamed i16SigLutdGetYOffSet(). New name eSigLutdGetYOffSet (#112545).
//!    - Changed: Function eSigLutdGetYOffSet() returns now value of datatype ERetval (#112545)
//!    - Changed: Function eSigLutdGetYOffSet() gets second parameter (pointer to variable) (#112545)
//!    - Bugfix: Function eSigLutdDir() was corrected. Now modes are working (#109697, #109138)
//!    - Changed: Renamed parameter u8Dir of i16SigLutdGetYLastNode() (#112546).
//!               New name bi3Dir.
//!    - Changed: Data type of parameter bi3Dir of i16SigLutdGetYLastNode() (#112546).
//!               New datype TBit3
//!    - Changed: Value of parameter of bi3Dir of i16SigLutdGetYLastNode  () is now checked (#112546).
//!    - Changed: renamed i16SigLutdGetYLastNode(). New name eSigLutdGetYLastNode (#112547)
//!    - Changed: Function eSigLutdGetYLastNode() returns now value of datatype ERetval (#112547)
//!    - Changed: Function eSigLutdGetYLastNode() gets second parameter (pointer to variable) (#112547)
//!    - Bugfix: Improved calculation of interpolation (#112539)
//!    - Changed: Added additional check of Y coordinate of configured nodes (#112543)
//!    - Changed: Added check of config of X value of 1st configured node of both arrays(#112543)
//!    - Changed: Added limitation of calculated Y limitation of calculation of output Y in faultless state (#112548)
//!    - Bugfix: Corrected return values of eSigLutdDir() (#112540)
//!-   0.12.3.0  10.06.2025
//!    - Bugfix: Corrected return value of eSigLutdGetYLastNode() (#112542)
//!    - Revised doxygen
//!    - Bugfix: Following functions check now if signal is initialised (#117798):
//!             - eSigLutdSetCurves()
//!             - eSigLutdSetMode(),
//!             - eSigLutdGetYLastNode()
//!             - eSigLutdGetYOffSet()
//!    - Bugfix: Improved calculation of interpolation (#112539)
//!-   0.12.4.0  10.06.2025
//!    - Changed: Optimized checking if signal is initialized (#117798)
//!    - Changed: Following functions return R_NOT_INITIALIZED if signal is not initialised (#117798):
//!             - eSigLutdSetCurves()
//!             - eSigLutdSetMode()
//!             - eSigLutdDir()
//!             - eSigLutdGetInitSta()
//!-   0.13.0.0  30.09.2025
//!    - The MATCH signal interface version is updated to 1.14
//!-   0.13.1.0  30.10.2025
//!    - Incremented signal version because of certification reasons
//!-   0.14.0.0  12.02.2026
//!    - The MATCH signal interface version is updated to 1.15
//*************************************************************************************************

#ifndef __ITFSIGLUTD__
    #define __ITFSIGLUTD__

// INCLUDES =======================================================================================

    #include <ItfBasStruc.h>
    #include <ItfBasOut.h>
    #include <ItfBasConv.h>
    #include <ItfBasEleTimer.h>

// DEFINES & ENUMS  ===============================================================================
    //! Behavior previous "First Node" and greater than "Last Node"
    //! comment: "Limitation"-Mode is used as a "standard mode"
    typedef enum
    {
        LUTDMOD_LIMITATION,      //!< 0 - Get 1st node value before first node and/or last after last node
        LUTDMOD_EXTRAPOLATE,     //!< 1 - Extrapolation before 1st node and/or after last node.\n
                                 //!      Following limitation is done in this mode in faultless state: Y <= I16_LIMIT - 1
        LUTDMOD_DEAD_RANGE,      //!< 2 - Zero output before 1st node and/or after last node
        LUTDMOD_START_ZERO,      //!< 3 - Start from 1st node (0,0) and zero after last node
        LUTDMOD_MAX              //!< Maximum count of node behavior
    }ELutdMode;

    //! Signal Lutd Block
    typedef struct
    {
        TVoid*   pvObj;         //!< [STU] - Pointer to the private signal
        TUint16  u16Stamp;      //!< Registration stamp
    }TSigLutdAdr;

// VARIABLES =======================================================================================

// PROTOTYPES ======================================================================================

//a) Versions Information

    //--------------------------------------------------------------------------------------------------
    //! @brief      Signal Lutd Version information
    //! @retval     *cptVer - Pointer of Versions information
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptSigLutdVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check a version compatibility of a Signal
    //! @retval     TRUE    - This Signal is compatible with the current MATCH version
    //! @retval     FALSE   - This Signal is not compatible with the current MATCH version
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boSigLutdVersionCheck( TVoid );

//b) Constructor

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD(Look-up table dual directions) - signal Constructor / create object
    //! @param[in]  ptSigAdr    - [stu] LUTD Signal address
    //! @param[in]  cpchNa      - [cha] Signal Name
    //! @param[in]  u8PntPosMax - [num] Maximum quantity of nodes for the positive direction
    //! @param[in]  u8PntNegMax - [num] Maximum quantity of nodes for the negative direction
    //! @retval     R_OKAY          - Okay
    //! @retval     R_NULL_POINTER - NULL pointer
    //! @retval     R_NOT_NAME     - Name is not valid
    //! @retval     R_MEMORY       - No more memory
    //! @retval     R_NOT_REGISTRY - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdCreate( TSigLutdAdr* ptSigAdr, const TChar* cpchNa, TUint8 u8PntPosMax, TUint8 u8PntNegMax );

//c)  Initialization

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Initialization of signal
    //! @param[in]  ptSigAdr    - [stu] LUTD signal address
    //! @param[in]  eModeFirst  - [enu] Behaviour before first node
    //! @param[in]  eModeLast   - [enu] Behaviour after last node
    //! @param[in]  u8PntPosMax - [num] Quantity of nodes to store for positive direction.
    //!                                 This values must not be higher than the values given to \ref eSigLutCreate "Create()".
    //! @param[in]  u8PntNegMax - [num] Quantity of nodes to store for negative direction.
    //!                                 This values must not be higher than the values given to \ref eSigLutCreate "Create()".
    //! @param[in]  ptPntPos    - [stu] Pointer of nodes for positive direction.\n
    //!                                 Constrains:\n
    //!                                 - ptPntPos[0].i16X > 0
    //!                                 - values i16X are monotonically increasing
    //!                                 - i16Y < I16_LIMIT
    //! @param[in]  ptPntNeg    - [stu] Pointer of nodes for negative direction
    //!                                 Constrains:\n
    //!                                 - ptPntNeg[0].i16X < 0
    //!                                 - values i16X are monotonically decreasing
    //!                                 - i16Y < I16_LIMIT
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_UNKNOWN       - Wrong object name
    //! @retval     R_CONFIG        - Configurated mode(s) out of range
    //! @retval     R_EMPTY         - Too few points (empty characteristic definition)
    //! @retval     R_OVERFLOW      - Too many points
    //! @retval     R_MONOTONY      - X values not  monotonically increasing (case of ptPntPos)
    //! @retval     R_MONOTONY      - X values not  monotonically decreasing (case of ptPntNeg)
    //! @retval     R_PARAMETER     - Wrong node parameters (e.g. at node #0)
    //! @retval     R_MEMORY        - Quantity of nodes exceeds created maximum quantity
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdInit(TSigLutdAdr* ptSigAdr, ELutdMode eModeFirst, ELutdMode eModeLast, TUint8 u8PntPosMax, TPntI16* ptPntPos, TUint8 u8PntNegMax, TPntI16* ptPntNeg);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Set characteristic curves (incl. set maximum count of nodes)
    //!
    //! @pre
    //!             - Function `eSigLutdInit()` has to be successfully executed.
    //!
    //! @param[in]  ptSigAdr    - [stu] LUTD signal address
    //! @param[in]  u8PntPosMax - [num] Quantity of nodes to store for positive direction
    //! @param[in]  u8PntNegMax - [num] Quantity of nodes to store for negative direction
    //! @param[in]  ptPntPos    - [stu] Pointer to nodes of positive direction
    //! @param[in]  ptPntNeg    - [stu] Pointer to nodes of negative direction
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_EMPTY         - Too few points (empty characteristic definition)
    //! @retval     R_OVERFLOW      - Too many points
    //! @retval     R_MONOTONY      - X values not  monotonically increasing
    //! @retval     R_PARAMETER     - Wrong node parameters (e.g. at node #0)
    //! @retval     R_MEMORY        - Quantity of nodes exceeds created maximum quantity
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_NOT_INITIALIZED   - Not initialized
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdSetCurves(TSigLutdAdr* ptSigAdr, TUint8 u8PntPosMax, TPntI16* ptPntPos, TUint8 u8PntNegMax, TPntI16* ptPntNeg);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Set start and end mode
    //! @brief           - if set mode is out of range -> standard "Limitation" mode will be used
    //!
    //! @pre
    //!             - Function `eSigLutdInit()` has to be successfully executed.
    //!
    //! @param[in]  ptSigAdr    - [stu] LUTD signal address
    //! @param[in]  eModeFirst  - [enu] Behaviour before first node
    //! @param[in]  eModeLast   - [enu] Behaviour after last node
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_CONFIG        - Configured mode(s) out of range
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_NOT_INITIALIZED   - Not initialized
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdSetMode(TSigLutdAdr* ptSigAdr, ELutdMode eModeFirst, ELutdMode eModeLast);

//d)  Status set and access functions

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Get signal name
    //! @param[in]  ptSigAdr    - Signal address
    //! @retval     TChar*      - Signal name
    //! @retval     NULL
    //!        - Null Pointer
    //!        - Wrong Signal address
    //!        - Signal not registered
    //--------------------------------------------------------------------------------------------------
    extern TChar* pchLutdGetName(TSigLutdAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Get initialization status
    //! @param[in]  ptSigAdr   - [stu] LUTD Signal address
    //! @retval     R_OKAY          - Faultless status (signal initialised)
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_NOT_INITIALIZED   - Not initialized
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdGetInitSta(TSigLutdAdr* ptSigAdr);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Get output offset value "Y[0]" of a specific direction
    //!
    //! @pre
    //!             - Function `eSigLutdInit()` has to be successfully executed.
    //!
    //! @param[in]  ptSigAdr  - [stu] LUTD Signal address
    //! @param[in]  bi3Dir    - [NUM] Control direction (only following values are allowed: BI3_NEG, BI3_POS)
    //! @param[out] pci16Y     - [-]   Output offset(1st node) signal
    //! @retval     R_OKAY          - Faultless status
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_PARAMETER     - Wrong value of bi3Dir
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdGetYOffSet(TSigLutdAdr* ptSigAdr, TBit3 bi3Dir, TInt16 * const pci16Y);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Get output value of last characteristic node "Y[max]" of a specific direction
    //!
    //! @pre
    //!             - Function `eSigLutdInit()` has to be successfully executed.
    //!
    //! @param[in]  ptSigAdr  - [stu] LUTD Signal address
    //! @param[in]  bi3Dir    - [NUM] Control direction (only following values are allowed: BI3_NEG, BI3_POS)
    //! @param[out] pci16Y    - [-]   Output signal of last node
    //! @retval     R_OKAY          - Faultless status
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_PARAMETER     - Wrong value of bi3Dir
    //! @retval     R_NOT_INITIALIZED   - Not initialized
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdGetYLastNode(TSigLutdAdr* ptSigAdr,  TBit3 bi3Dir, TInt16 * const pci16Y);

//e)  Cyclic Signal Function

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Look-up table dual direction calculation algorithm
    //! @param[in]  ptSigAdr  - [stu] LUTD Signal address
    //! @param[in]  i16X      - [cus] Input signal
    //! @retval     [I16_MIN, I16_LIMIT-1] - [cus] Output signal
    //! @retval     0
    //!     - Initialization error
    //!     - Wrong Signal address
    //--------------------------------------------------------------------------------------------------
    extern TInt16 i16SigLutd(TSigLutdAdr* ptSigAdr, TInt16 i16X);

    //--------------------------------------------------------------------------------------------------
    //! @brief      LUTD - Look-up table dual directions calculation w/ direction status and maximum value check
    //!
    //! @pre
    //!             - Function `eSigLutdInit()` has to be successfully executed.
    //!
    //! @param[in]  ptSigAdr - [stu] LUTD Signal address
    //! @param[in]  ptX      - [stu] Input signal with direction status:\n
    //!                              Valid sets of values (faultless state):\n
    //!                              - ptX->bi3Dir = BI3_NEG and ptX->i16Sig < 0 (range I16_MIN..-1)\n
    //!                              - ptX->bi3Dir = BI3_NEU and ptX->i16Sig = 0\n
    //!                              - ptX->bi3Dir = BI3_POS and ptX->i16Sig > 0 (range 1..I16_MAX)\n
    //!                              Invalid set of values (error state):\n
    //!                              - All cases that were not mentioned above (signal returns values R_RANGE and R_INCONSISTENT)\n
    //!                              Additional info:\n
    //!                              ptX->bi3Dir is not a command. This value is only used
    //!                              to check if value of ptX->i16Sig is plausible.
    //! @param[out] ptY      - [stu] Output signal with direction status.\n
    //!                              Possible values ranges in faultless state (depends on configuration arrays):\n
    //!                              - ptY->bi3Dir = BI3_NEG and ptY->i16Sig < I16_LIMIT (range I16_MIN..I16_LIMIT-1)\n
    //!                              - ptY->bi3Dir = BI3_NEU and ptY->i16Sig = 0\n
    //!                              - ptY->bi3Dir = BI3_POS and ptY->i16Sig < I16_LIMIT (range I16_MIN..I16_LIMIT-1)\n
    //!                              - Additional info: ptY->bi3Dir is calculated from ptY->i16Sig and doesn't depend
    //!                                                 on ptX->bi3Dir.
    //!                              Possible set of values in error state (case of return values R_INCONSISTENT or R_RANGE):\n
    //!                              - ptY->bi3Dir = BI3_ERROR and ptY->i16Sig = I16_ERROR\n
    //! @retval     R_OKAY          - Faultless execution
    //! @retval     R_NULL_POINTER  - NULL pointer
    //! @retval     R_ADDRESS       - Wrong Signal address
    //! @retval     R_NOT_REGISTRY  - Signal not registered
    //! @retval     R_NOT_INITIALIZED  - Signal was not initialized successfully
    //! @retval     R_INCONSISTENT     - Input data inconsistent. This value is returned in following cases:
    //!                                     * ptX->bi3Dir = BI3_NEG and ptX->i16Sig >= 0
    //!                                     * ptX->bi3Dir = BI3_NEU and ptX->i16Sig != 0
    //!                                     * ptX->bi3Dir = BI3_POS and ptX->i16Sig <= 0
    //! @retval     R_RANGE            - Input data out of range. This value is returned in following case:
    //!                                     * ptX->bi3Dir > BI3_NEG
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eSigLutdDir(TSigLutdAdr* ptSigAdr, TSigDir* ptX, TSigDir* ptY);

#endif
