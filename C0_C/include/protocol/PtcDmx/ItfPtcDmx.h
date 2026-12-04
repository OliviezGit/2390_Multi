//**************************************************************************************************
/*!
@file           ItfPtcDmx.h
@brief          Protocol interfaces - supports DM1, DM2, DM3, DM4, DM11, DM14-16, DM31
@date           20.08.2018
@version 2.3.5.0
@author         HYDAC/NJP
@changelog
-#  Version Date        Author      Record
-#  1.2.0.0 11.07.2018  Initial version of separate PtcDmx
-#  2.0.0.0 20.08.2018  Version adjusted
-#  2.0.0.0 06.09.2018  DM31 Lamp Status Fixed
-#  2.0.0.0 18.09.2018  Lamp status mapping changed
-#  2.0.0.0 27.09.2018  only one error list access level, dm3/dm11 reworked
-#  2.0.0.0 18.10.2018  DM4
-#  2.0.1.0 07.01.2019  added ePtcDmxSetSkipUnhandledMsg
-#  2.1.0.0 07.02.2019  added vPtcDmxSetRqstCallback for initial support for rqst handling
-#  2.1.0.0 17.07.2019  ignore CAN priority when receiving requests
                        configurable CAN priority for bam/cts
                        vPtcDmxAction(FALSE) usable before vAppRun
-#  2.1.4.0 12.04.2021  minor interface change(function pointer types)
-#  2.1.4.0 22.04.2021  added ePtcDmxGetAllDmxMsg to get last sent message
-#  2.1.5.0 07.07.2021  call eDmxModifySpnWithOffset/eDmxModifySpnWithPattern in MAIN_APP_START_UP
-#  2.3.0.0 28.07.2021  multiple instances possible
-#  2.3.1.0 05.10.2023  increase version no ( already built as certified toolbox 2.3.0 )
-#  2.3.2.0 05.12.2024  boPtcDmxVersionCheck uses boCorePtcItfCheckMajorMinor
-#  2.3.3.0 25.04.2025  added checking MATCH Core phase in interface functions
-#  2.3.5.0 24.11.2025  non functional version update
*/
//**************************************************************************************************
#ifndef __ITFPTCDMX__
    #define __ITFPTCDMX__

    #include <ItfCoreCan.h>
    #include <ItfCoreEcu.h>
    #include <ItfCoreDb.h>

    #ifdef COMPILER_SWITCH_CANBUS

    #define DM_PTC_DMX_OVERFLOW    0            //!< DM overflow fault
    #define DM_PTC_DMX_FAULT_MAX   1            //!< Max fault count

    #define DM_PTC_DMX_SPN_MAP_MEMBER  10       //!< Member of SPAN map



    #define DMX_PGN_ACL     0x00EE00               //!< PGN for address claiming message
    #define DMX_PGN_SOFT    0x00FEDA               //!< PGN for software identification message
    #define DMX_PGN_ECUID   0x00FDC5               //!< PGN for ecu identification information

    //! DM1 Version
    typedef enum
    {
        DM_DTC_VER1,                            //!< Dm dtc Version 1
        DM_DTC_VER2,                            //!< Dm dtc Version 2
        DM_DTC_VER3,                            //!< Dm dtc Version 3
        DM_DTC_VER4                             //!< Dm dtc Version 4
    }EDmDtcVer;


    //! DMx CAN message type
    typedef enum
    {
       DMX_TYPE_DM1,    //!< DM1 message
       DMX_TYPE_DM2,    //!< DM2 message
       DMX_TYPE_DM3,    //!< DM3
       DMX_TYPE_DM4,    //!< DM4
       DMX_TYPE_DM11,   //!< DM11
       DMX_TYPE_DM14,   //!< DM14
       DMX_TYPE_DM15,   //!< DM15
       DMX_TYPE_DM16,   //!< DM16
       DMX_TYPE_DM31,   //!< DM31 message
       DMX_TYPE_ACK,    //!< unspecific ACK
       DMX_TYPE_NOTHING //!< no/not supported DM message
    } EDmxType;


    //! SPN mapping member
    typedef struct
    {
        TUint32  u32Span;                       //!< SPAN
        TUint8   u8ListIdx;                     //!< List index (start with 0 )
        TUint8   u8VarIdx;                      //!< Variable index (start with 0 )
        TUint8   u8VarArrIdx;                   //!< Variable array index (start with 0 )
    }TPtcDmxSpnMember;

    //! - DM1-DM3 protocol (J1939)
    typedef struct
    {
        TChar      achName[PTC_NAME_STR_LEN];                   //!< [STR] Block name
        TBoolean   boDmxActiv;                                  //!< [DEF] Protocol active/inactive
        ECBusHwBuf eDmxSndHwBufNo;                              //!< [DEF] CAN send buffer position connection link
        ECBusHwBuf eDmxRcvHwBufNo;                              //!< [NUM] CAN receive buffer position connection link
        TUint8     u8DmxPrioRevPage;                            //!< [NUM] Priority + Rev + page
        TUint8     u8DmxPrioRevPageTp;                          //!< [NUM] Priority + Rev + page for Transport Layer(CM)
        TUint8     u8DmxPf;                                     //!< [NUM] PDU format
        TUint8     u8DmxSa;                                     //!< [NUM] Source address
        TUint8     u8DmxDa;                                     //!< [NUM] Destination address
        EDmDtcVer  eDmxDtcVersion;                              //!< [NUM] DMx Dtc version format (DTC mapping style)
        TUint16    u16DmxTimeout;                               //!< [ms]  DM14-DM16 Memory Access Timeout ms
        ECanFormat eDmxEndian;                                  //!< [DEF] DM14-DM16 Endian
        TPtcDmxSpnMember atSpnMap[DM_PTC_DMX_SPN_MAP_MEMBER];   //!< [DEF] SPN to Comm.Id Mapping table
        // Error
        TErrCfgFea   atErrFea[1];                               //!< [CLA] - Error configuration
    }TPtcDmx;

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used to get freezeframe for dtc
    //! @param[in]  u32Errocode   - match errorcode
    //! @param[in]  u16MaxLength  - max freezeframe size
    //! @param[out] au8Data       - outputbuffer for freezeframe data
    //! @param[out] pu16DataLen   - length of freezeframe data
    //! @retval     R_OKAY        - freezeframe data available
    //! @retval     R_EMPTY       - dtc or freezeframe not found
    //! @retval     R_SUPPORT     - freezeframes not supported
    //! @retval     R_PARAMETER   - freezeframes not supported
    //! @retval     R_OVERFLOW    - freezeframe data does not fit into buffer
    //--------------------------------------------------------------------------------------------------
    typedef ERetVal (*TFpeDmxFreezeFrameFunc)( TUint32 u32Errocode, TUint16 u16MaxLength,
                                               TUint8 au8Data[], TUint16* pu16DataLen );



    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used handle J1939Requests
    //! @param[in]  u32Pgn         - PGN
    //! @param[in]  u16MaxDataLen  - Max allowed ouput data length
    //! @param[out] au8Data        - Output buffer for data
    //! @param[out] pu16DataLen    - Length of output data
    //! @retval     R_OKAY         - PGN handled
    //! @retval     R_EMPTY        - PGN not handled
    //! @retval     R_OVERFLOW     - PGN data does not fit into buffer
    //--------------------------------------------------------------------------------------------------
    typedef ERetVal (*TFpeDmxRequestCallback)( TUint32 u32Pgn, TUint16 u16MaxDataLen, 
                                               TUint8 au8Data[], TUint16* pu16DataLen );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to retrieve freezeframe information
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @param[in]  cu8InstNo            - current instance
    //! @param[in]  pfeFreezeframeFunc   - user defined function to retrieve freezframe data
    //! @retval     R_OKAY
    //! @retval     R_PHASE              - function called in a wrong MATCH core phase
    //! @retval     R_RANGE              - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxSetFreezeframeFunc( TUint8 const cu8InstNo, TFpeDmxFreezeFrameFunc pfeFreezeframeFunc );


    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - version information [function call for the eCorePtcRegistry(..)]
    //! @retval     *cptVer      - Pointer to the versions information
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptPtcDmxVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - version check [function call for the eCorePtcRegistry(..)]
    //! @details    7.4 is required
    //! @retval     TRUE   - is correct
    //! @retval     FALSE  - is incorrect
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcDmxVersionCheck( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - application call [function call for the eCorePtcRegistry(..)]
    //! @param[in]  eMainPhase   - show the MainPhase
    //--------------------------------------------------------------------------------------------------
    extern TVoid vPtcDmxAppCall( EMainPhase eMainPhase );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - shut down call [function call for the eCorePtcRegistry(..)]
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxShutDown( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - receive function [function call for the eCorePtcRegistry(..)]
    //! @param[in]  eHwBuf       - CAN hardware buffer
    //! @param[in]  ptRcvMsg     - receive message
    //! @retval     TRUE         - consume the message - message don't affect the system any more
    //! @retval     FALSE        - the message will be handle by the system
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcDmxRcvHwBuf( ECBusHwBuf eHwBuf, TRcvMsg* ptRcvMsg );

    //--------------------------------------------------------------------------------------------------
    //! @brief     DMx protocol - send function [function call for the eCorePtcRegistry(..)]
    //! @param[in] eHwBuf       - CAN hardware buffer
    //! @param[in] ptSndMsg     - send message
    //! @retval    TRUE         - send ptSndMsg out
    //! @retval    FALSE        - dont't send ptSndMsg out
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcDmxSndHwBuf( ECBusHwBuf eHwBuf, TSndMsg* ptSndMsg );

    // Service function ===============================================================================

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol     - change the DMx-CAN-Id setting, only effective before MAIN_APP_RUN
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @pre        MATCH core phase < MAIN_APP_RUN
    //! @param[in]  cu8InstNo        - current instance
    //! @param[in]  u8PrioRevPage    - DMx priority & rev & page
    //! @param[in]  u8Pf             - DMx PDU format
    //! @param[in]  u8Sa             - DMx source address
    //! @param[in]  u8Da             - DMx destination address
    //! @param[in]  eDmDtcVersion    - DMx DTC version/format used in DM1/2
    //! @retval     R_OKAY
    //! @retval     R_PHASE          - function called in a wrong MATCH core phase
    //! @retval     R_RANGE          - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxCanIdChange(  TUint8 const cu8InstNo, TUint8 u8PrioRevPage, TUint8 u8Pf,
                                        TUint8 u8Sa, TUint8 u8Da, EDmDtcVer eDmDtcVersion );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - change the action behavior
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @details    Deactivates processing of DM requests.
    //!             CAN messages still unavailable for other processes.
    //!             Use TPtcDmx.boDmxActiv to also ignore CAN messages.
    //! @param[in]  cu8InstNo    - current instance
    //! @param[in]  boStatus     - FALSE = stop the DMx protocol, TRUE activate the DMx protocol
    //! @retval     R_OKAY
    //! @retval     R_PHASE      - function called in a wrong MATCH core phase
    //! @retval     R_RANGE      - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern  ERetVal ePtcDmxAction( TUint8 const cu8InstNo, TBoolean boStatus  );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - set the DMX access level
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @param[in]  cu8InstNo    - current instance
    //! @param[in]  eLevel       - Access Level
    //! @retval     R_OKAY
    //! @retval     R_PHASE      - function called in a wrong MATCH core phase
    //! @retval     R_RANGE      - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxSetAccessLevel( TUint8 const cu8InstNo, EAccLevel eLevel );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - Allows clearing of Dtc (in dependency of ignition and motor not running)
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @detail     It is allowed to clear Dtc with DM3 and DM11 service
    //!             if boIgnitionOn is set TRUE and boMotorNotRunning is set TRUE
    //!             Call this function cyclic.
    //! @param[in]  cu8InstNo         - current instance
    //! @param[in]  boIgnitionOn      - TRUE = indicates Cl15 / Ignition on
    //! @param[in]  boMotorNotRunning - TRUE = indicates no movement of vehicle
    //! @retval     R_OKAY
    //! @retval     R_PHASE           - function called in a wrong MATCH core phase
    //! @retval     R_RANGE           - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxClearDtcOk( TUint8 const cu8InstNo, TBoolean boIgnitionOn, TBoolean boMotorNotRunning );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - Enable Priority of DM-Requests (DM-Requests interrupt Sending of DM1)
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @param[in]  cu8InstNo    - current instance
    //! @param[in]  boEnable     - TRUE = DM-Requests with higher Priority than Sending of DM1
    //! @retval     R_OKAY
    //! @retval     R_PHASE      - function called in a wrong MATCH core phase
    //! @retval     R_RANGE      - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxPrioEnable( TUint8 const cu8InstNo, TBoolean boEnable );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - modify the DMX transmission SPN - with an pattern.
    //! @pre        Must be called in the phase MAIN_APP_START_UP.
    //! @details    An example with the  eDmxModifySpnWithPattern( 0, 8, 5, 13 );  // 13 -> b1101 \n
    //!               NegtivMask  0b11111111111111111111111100000111 \n
    //!               Pattern     0b00000000000000000000000001101000 \n
    //!               Result      0b-------------xxxxxxxxxxx01101xxx  (only 19 BITS)
    //! @param[in]  cu8InstNo - current instance
    //! @param[in]  u8Pos     - Bit position (19 until x-Len)
    //! @param[in]  u8Size    - Bit position (1 until 8)
    //! @param[in]  u8Pattern - Error Pattern
    //! @retval     R_OKAY
    //! @retval     R_CONFIG  - value for u8Pos/u8Size or their combination is invalid
    //! @retval     R_PHASE   - function called in a wrong MATCH core phase
    //! @retval     R_RANGE   - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eDmxModifySpnWithPattern( TUint8 const cu8InstNo, TUint8 u8Pos, TUint8 u8Size, TUint8 u8Pattern );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - modify the DMX transmission SPN - with an offset.
    //! @pre        Must be called in the phase MAIN_APP_START_UP.
    //! @note       The SPN have 19 BITS (0x7FFFF = 524287). The SPN_orginal + Offset must be smaller or equal as 524287.
    //! @param[in]  cu8InstNo       - current instance
    //! @param[in]  u32Offset       - must be smaller as 0x6FFFF (458751)
    //! @retval     R_OKAY
    //! @retval     R_CONFIG        - u32Offset is bigger than 0x6FFFF (458751)
    //! @retval     R_PHASE         - function called in a wrong MATCH core phase
    //! @retval     R_RANGE         - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal eDmxModifySpnWithOffset( TUint8 const cu8InstNo, TUint32 u32Offset );

    //--------------------------------------------------------------------------------------------------
    //! @brief      DMx protocol - show that a multi frame message is transferring from DMx
    //! @param[in]  cu8InstNo    - current instance
    //! @return     TRUE / FALSE
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boDmxSndMultiMsgActive( TUint8 const cu8InstNo );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return the Dmx Error Status / Error over write control
    //! @param[in]  cu8InstNo       - current instance
    //! @param[in]  ptErrCntl       - (NULL - no error control / invalid instance No
    //! @return     pointer to  TBehErrSta(block error status/behavior), NULL if invalid instance
    //--------------------------------------------------------------------------------------------------
    extern const TBehErrSta *cptPtcDmxErrSta( TUint8 const cu8InstNo, TBehErrCntl *ptErrCntl );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set usage of unprocessed CAN messages(J1939 RQST)
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @param[in]  cu8InstNo                - current instance
    //! @param[in]  boSkipUnhandledMsg  TRUE - unhandled message available in application, FALSE = not
    //! @retval     R_OKAY                   - value set
    //! @retval     R_PHASE                  - value not set, not called after MAIN_CORE_COM_READY
    //! @retval     R_RANGE                  - invalid instance No
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxSetSkipUnhandledMsg( TUint8 const cu8InstNo, TBoolean boSkipUnhandledMsg );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to handle J1939 Requests - RQST(0xEA)
    //! @pre        MATCH core phase >= MAIN_CORE_START_UP
    //! @param[in]  cu8InstNo                - current instance
    //! @param[in]  pfeRequestCallback       - used defined function to handle j1939 requests
    //! @retval     R_OKAY
    //! @retval     R_PHASE                  - function called in a wrong MATCH core phase
    //! @retval     R_RANGE                  - if cu8InstNo is invalid
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcDmxSetRqstCallback( TUint8 const cu8InstNo, TFpeDmxRequestCallback pfeRequestCallback );


    //--------------------------------------------------------------------------------------------------
    //! @brief         DMx protocol - get last sent DMx CAN message(raw)
    //! @details       PtcDmx tries to copy max one DMx CAN message per cycle on the configured Snd-Buffer.
    //!                This message can be retrieved using this function. \n
    //!                Function must be used every cycle to not miss messages. \n
    //!                If original message was not sent due to HW Buffer overflow or other CAN HW issue, the message is still copied.
    //! @example
    //!      // mirror every sent message on CBUS1_HWBUF_SND0:
    //!      if( DMX_TYPE_NOTHING != ePtcDmxGetAllDmxMsg( &tSnd ) ) eCoreSndCanSndHwBuf( CBUS1_HWBUF_SND0, &tSnd );
    //! @param[in]  cu8InstNo        - current instance
    //! @param[out] ptSndMsg         - pointer to a CAN send message where DM1 message will be copied to.
    //! @retval     DMX_TYPE_DM1     - ptSndMsg  is valid, a new DM1 message was copied
    //! @retval     DMX_TYPE_DM2     - ptSndMsg  is valid, a new DM2 message was copied
    //! @retval     DMX_TYPE_DM3     - ptSndMsg  is valid, a new DM3 response(ACK) was copied
    //! @retval     DMX_TYPE_NOTHING - ptSndMsg  is not valid, no new DM message was sent / invalid instance number
    //--------------------------------------------------------------------------------------------------
    extern EDmxType ePtcDmxGetAllDmxMsg( TUint8 const cu8InstNo, TSndMsg* ptSndMsg );

    #endif

#endif
