//**************************************************************************************************
/*!
@file           ItfPtcUds.h
@brief          Protocol interface
@date           17.12.2025
@version        3.0.2.0
@changelog
-#  1.0.0.0 01.06.2018  Initial version of separate PtcUds
-#  2.0.0.0 19.12.2018  ISO TP handling adapted,Functional addressing\n
                        Application defined seed/key, configurable access level mapping\n
                        New Services($14, $19$2, $2f, $31)\n
                        Lockout time for security access, reported P2* fixed \n
                        Autoswitch to bootloader programming session(Ttc3x) \n
                        rudimentary support $19$4 \n
                        added itf to access error status
-#  2.1.0.0 01.03.2019  fix for handling user callback for service $22
-#  2.1.2.0 08.05.2019  adapted to core 7.3.3.6, ignore CAN J1939 prio on requests
-#  2.1.3.0 11.11.2019  rcrrp handling for $2E, byte order fix for $10 session timings
-#  2.1.4.0 08.05.2020  fixed positive response of $2E after RCRRP
-#  2.1.5.0 27.05.2020  fixed/restructured $2E handling, less busy cycles
-#  2.1.6.0 12.04.2021  fixed changing access level mapping for active security level\n
                        changed type/parameter names to match hydac coding rules
-#  2.3.0.0 26.10.2020  reset/switch to Bootloader behavior adapted, ICU specific handling added
-#  2.3.0.0 24.11.2020  condition function takes u8 as SID
-#  2.3.0.0 19.01.2021  snapshot callback gets TCoreErrRecExt pointer instead of u32Code
-#  2.3.0.0 05.03.2021  added vPtcUdsReInitCanIds/vPtcUdsSetCanIds, 11bit IDs composition changed
-#  2.3.1.0 22.03.2021  added vPtcUdsSetCtrlDtcFunction to overwrite default behavior
-#  2.3.2.0 25.05.2021  For ICU: $22: don't read version information if user func returned ROOR
-#  2.3.3.0 09.07.2021  For ICU: changed DTC format and DTC status to match AGCO
-#  2.3.4.1 10.08.2021  fix wrongly assigned parameters in vPtcUdsSetCanIds
-#  2.3.4.2 24.09.2021  For ICU: m_vPtcUdsDiagnosticSessionControl(..) -> send "negative" response and trigger reset
-#  2.2.0.0 16.08.2022  multi instance, multi client capable
-#  2.2.3.0 28.04.2023  added $28/$85 [user] handling
-#  2.2.4.0 20.10.2023  fix $28/$85 handling description, ignore invalid ISO-TP SingleFrames
-#  2.2.5.0 29.11.2023  adding request download, transfer data & request transfer exit services
-#  2.2.5.0 10.04.2024  2xxx Bootloader switch 
-#  2.2.5.0 10.04.2024  Bootloader switch settings global(not per instance)
-#  2.2.6.0 30.05.2024  adding request upload, edited transfer data services, ePtcUdsReInitCanIds & ePtcUdsSetCanIds
-#  2.2.6.0 08.10.2024  adding check current up-/download status (in progress or not) & enable/disable up-/downloads from application
-#  2.2.7.0 13.12.2024  based on V2.2.4.0, boPtcUdsVersionCheck uses boCorePtcItfCheckMajorMinor
-#  2.4.0.0 24.03.2025  make DTC format, maximum length of UDS request message and response message configurable
-#  2.4.1.0 30.10.2025  Rework UNJO UDS Part, change AppCall loop over created instances instead of all possible instances
-#  3.0.0.0 17.12.2025  2xxx uses MATCH core function for ePtcUdsSwitchToBl
-#  3.0.1.0 24.02.2026  update UDS_SID_CDTCI, add UDS_LEV_RDTCI_RNODTCBSM handling, other small fixes
-#  3.0.2.0 16.03.2026  SC/MC compatibility
*/
//**************************************************************************************************



#ifndef __ITFPTCUDS__
    #define __ITFPTCUDS__

    #include <ItfCore.h>
    #include <ItfBasEleErr.h>

    #ifdef COMPILER_SWITCH_CANBUS

    #define DM_PTC_UDS_OVERFLOW     0   //!< UDS overflow fault
    #define DM_PTC_UDS_FAULT_MAX    1   //!< Max fault count


    #define UDS_ACCESS_MAPPING_TABLE_LEN 8  //!< Number of entries in mapping table

    enum
    {//diagnostic sessions defined by standard
        UDS_LEV_DS_ISOSAERESRVD = 0x00, //!< This value is reserved by ISO 14229-1
        UDS_LEV_DS_DS           = 0x01, //!< Default Session
        UDS_LEV_DS_PRGS         = 0x02, //!< Programming Session
        UDS_LEV_DS_EXTDS        = 0x03, //!< Extended Diagnostic Session
        UDS_LEV_DS_SSDS         = 0x04, //!< Safety System Diagnostic Session
        UDS_LEV_DS_EOL          = 0x40  //!< End of Line Session
        // 0x05-0x3F, 0x7F reserved                 ISOSAEReserved
        // 0x40-0x5F vehicleManufacturerSpecific    VMS
        // 0x60-0x7E systemSupplierSpecific         SSS
    };

    enum
    {//predefined security levels($27)
        UDS_LOCKED_SECURITYLEVEL    = 0x00,    //!< default(locked) access/securitylevel
        UDS_UNDEF_SECURITYLEVEL     = 0x7f     //!< reserved value used for undefined state
    };

    enum
    {//reset types for EcuReset($10)
        UDS_LEV_ER_HW_RESET         = 0x01,    //!< Hardware Reset
        UDS_LEV_ER_K15_RESET        = 0x02,    //!< ignition(k15) Off/On Reset
        UDS_LEV_ER_SW_RESET         = 0x03     //!< Software Reset
    };

    enum
    {//RoutineControl($31) subfunctions
        UDS_LEV_RCTP_STR   = 0x01,    //! Start Routine
        UDS_LEV_RCTP_STPR  = 0x02,    //! Stop Routine
        UDS_LEV_RCTP_RRR   = 0x03     //! Request Routine Results
    };

    typedef enum
    {
       UDS_FIX_REQ     = 0,                //! only react to requests from configured source ID(target address from ecu perspective)
       UDS_FIRST_1_REQ = 1,                //! react to further requests from first source ID that sent requests
       UDS_FIRST_2_REQ = 2,                //! react to further requests from first two source IDs that sent requests
       UDS_FIRST_3_REQ = 3,                //! react to further requests from first three source IDs that sent requests
       UDS_FIRST_4_REQ = 4,                //! react to further requests from first four source IDs that sent requests
       UDS_ALL_REQ                         //! react to requests from any source ID
    } EUdsRequestMode;

    typedef enum
    {// Negative Response Codes
        UDS_COM_GR      = 0x10, //!< General reject
        UDS_COM_SNS     = 0x11, //!< Service not supported
        UDS_COM_SFNS    = 0x12, //!< Sub-Function not supported
        UDS_COM_IMLOIF  = 0x13, //!< Incorrect message length or invalid format
        UDS_COM_RTL     = 0x14, //!< Response too long
        UDS_COM_BRR     = 0x21, //!< Busy repeat request
        UDS_COM_CNC     = 0x22, //!< Conditions not correct
        UDS_COM_RSE     = 0x24, //!< Request sequence error
        UDS_COM_NRFSC   = 0x25, //!< No response from sub-net component
        UDS_COM_FPEORA  = 0x26, //!< Failure prevents execution of requested action
        UDS_COM_ROOR    = 0x31, //!< Request out of range
        UDS_COM_SAD     = 0x33, //!< Security access denied
        UDS_COM_IK      = 0x35, //!< Invalid key
        UDS_COM_ENOA    = 0x36, //!< Exceeded number of attempts
        UDS_COM_RTDNE   = 0x37, //!< Required time delay not expired

        UDS_COM_UDNA    = 0x70, //!< Upload/Download not accepted
        UDS_COM_TDS     = 0x71, //!< Transfer data suspended
        UDS_COM_GPF     = 0x72, //!< General programming failure
        UDS_COM_WBSC    = 0x73, //!< Wrong Block Sequence Counter
        UDS_COM_RCRRP   = 0x78, //!< Request correctly received, but response is pending
        UDS_COM_SFNSIAS = 0x7E, //!< Sub-Function not supported in active session
        UDS_COM_SNSIAS  = 0x7F, //!< Service not supported in active session
    
    
        // Specific conditions driven Response Codes (set from the application !!!)
        UDS_COM_RPMTH  = 0x81, //!< rpm too high
        UDS_COM_RPMTL  = 0x82, //!< rpm too low
        UDS_COM_EIR    = 0x83, //!< Engine is running
        UDS_COM_EINR   = 0x84, //!< Engine is not running
        UDS_COM_ERTTL  = 0x85, //!< Engine run-time too low
        UDS_COM_TEMPTH = 0x86, //!< Temperature too high
        UDS_COM_TEMPTL = 0x87, //!< Temperature too low
        UDS_COM_VSTH   = 0x88, //!< Vehicle speed too high
        UDS_COM_VSTL   = 0x89, //!< Vehicle speed too low
        UDS_COM_TPTH   = 0x8A, //!< Throttle/Pedal too high
        UDS_COM_TPTL   = 0x8B, //!< Throttle/Pedal too low
        UDS_COM_TRNIN  = 0x8C, //!< Transmission range not i
        UDS_COM_TRNIG  = 0x8D, //!< Transmission range not i
        UDS_COM_BSNC   = 0x8F, //!< Brake switch(es) not closed
        UDS_COM_SLNIP  = 0x90, //!< Shifter lever not in park
        UDS_COM_TCCL   = 0x91, //!< Torque converter clutch l
        UDS_COM_VTH    = 0x92, //!< Voltage too high
        UDS_COM_VTL    = 0x93, //!< Voltage too low
        UDS_COM_UDR    = 0x94, //!< UNJO file API error
    
        UDS_COM_PR     = 0x0  //!< positive response inside application
    
    } EUdsResponseCode;

    typedef enum
    {//service identifier
        UDS_SID_DIAGNOSTIC_SESSION_CONTROL = 0x10, //!< Session Switch
        UDS_SID_ECU_RESET                  = 0x11, //!< ecu reset
        UDS_SID_CDTCI                      = 0x14, //!< clear diagnostic information(error memory)
        UDS_SID_RDTCI                      = 0x19, //!< Read DTC information(error memory)
        UDS_SID_READ_DATA_BY_IDENTIFIER    = 0x22, //!< read ecu values(by comid)
        UDS_SID_READ_MEMORY_BY_ADDRESS     = 0x23, //!< read from memory by address
        UDS_SID_RSDBI                      = 0x24, //!< read scaling data by identifier
        UDS_SID_SECURITY_ACCESS            = 0x27, //!< unlock security levels by seed&key
        UDS_SID_COMMUNICATION_CONTROL      = 0x28, //!< switch communication off/on
        UDS_SID_RDBPI                      = 0x2A, //!< read data by periodic identifier
        UDS_SID_DDDI                       = 0x2C, //!< dynamically define data identifier
        UDS_SID_WRITE_DATA_BY_IDENTIFIER   = 0x2E, //!< write ecu values(by comid)
        UDS_SID_IOCBI                      = 0x2F, //!< force output/input signal
        UDS_SID_ROUTINE_CONTROL            = 0x31, //!< start/stop routines in ecu
        UDS_SID_REQUEST_DOWNLOAD           = 0x34, //!< initialize data download
        UDS_SID_REQUEST_UPLOAD             = 0x35, //!< initialize data upload
        UDS_SID_TRANSFER_DATA              = 0x36, //!< upload/download configured data
        UDS_SID_REQUEST_TRANSFER_EXIT      = 0x37, //!< finish data transfer
        UDS_SID_WRITE_MEMORY_BY_ADDRESS    = 0x3D, //!< write to memory by address
        UDS_SID_TESTER_PRESENT             = 0x3E, //!< Keep-Alive-Message
        UDS_SID_ACCESS_TIMING_PARAMETER    = 0x83, //!< r/w default timing parameters
        UDS_SID_SECURED_DATA_TRANSMISSION  = 0x84, //!< encrypted service data transfer
        UDS_SID_CONTROL_DTC_SETTING        = 0x85, //!< stop/resume updating DTCs
        UDS_SID_RESPONSE_ON_EVENT          = 0x86, //!< configure event triggered service
        UDS_SID_LINK_CONTROL               = 0x87, //!<

        UDS_NR_SI                          = 0x7F //!< negative response code

    } EUdsServiceIdentifier;



    typedef enum
    {//subfunctions of service $19, reading error memory
        UDS_LEV_RDTCI_RNODTCBSM     = 0x01, //!< reportNumberOfDTCByStatusMask
        UDS_LEV_RDTCI_RDTCBSM       = 0x02, //!< reportDTCByStatusMask
        UDS_LEV_RDTCI_RDTCSSI       = 0x03, //!< reportDTCSnapshotIdentification
        UDS_LEV_RDTCI_RDTCSSBDTC    = 0x04, //!< reportDTCSnapshotRecordByDTCNumber
        UDS_LEV_RDTCI_RDTCSDBRN     = 0x05, //!< reportDTCStoredDataByRecordNumber
        UDS_LEV_RDTCI_RDTCEDRBDN    = 0x06, //!< reportDTCExtDataRecordByDTCNumber
        UDS_LEV_RDTCI_RNODTCBSMR    = 0x07, //!< reportNumberOfDTCBySeverityMaskRecord
        UDS_LEV_RDTCI_RDTCBSMR      = 0x08, //!< reportDTCBySeverityMaskRecord
        UDS_LEV_RDTCI_RSIODTC       = 0x09, //!< reportSeverityInformationOfDTC
        UDS_LEV_RDTCI_RSUPDTC       = 0x0A, //!< reportSupportedDTC
        UDS_LEV_RDTCI_RFTFDTC       = 0x0B, //!< reportFirstTestFailedDTC
        UDS_LEV_RDTCI_RFCDTC        = 0x0C, //!< reportFirstConfirmedDTC
        UDS_LEV_RDTCI_RMRTFDTC      = 0x0D, //!< reportMostRecentTestFailedDTC
        UDS_LEV_RDTCI_RMRCDTC       = 0x0E, //!< reportMostRecentConfirmedDTC
        UDS_LEV_RDTCI_RMMDTCBSM     = 0x0F, //!< reportMirrorMemoryDTCByStatusMask
        UDS_LEV_RDTCI_RMDEDRBDN     = 0x10, //!< reportMirrorMemoryDTCExtDataRecordByDTCNumber
        UDS_LEV_RDTCI_RNOMMDTCBSM   = 0x11  //!< reportNumberOfMirrorMemoryDTCByStatusMask
        //.....
    } EUdsRdtcSf;


    typedef enum
    {//subfunctions/controltype of service $28, CommunicationControl
        UDS_LEV_CTRLTP_ERXTX        = 0x00, //!< enable reception/transmission of messages for specified communicationType
        UDS_LEV_CTRLTP_ERXDTX       = 0x01, //!< enable reception, disable transmission of messages for specified communicationType
        UDS_LEV_CTRLTP_DRXETX       = 0x02, //!< disable reception, enable transmission of messages for specified communicationType
        UDS_LEV_CTRLTP_DRXTX        = 0x03, //!< disable reception/transmission of messages for specified communicationType
        UDS_LEV_CTRLTP_ERXDTXWEAI   = 0x04, //!< not supported, "... switch the related sub-bus segment to the diagnostic-only scheduling mode.", see ISO14229-1
        UDS_LEV_CTRLTP_ERXTXWEAI    = 0x05, //!< "... switch the related sub-bus segment to the application scheduling mode.", see ISO14229-1
        // 0x06-0x3F reserved                       ISOSAEReserved
        // 0x40-0x5F vehicleManufacturerSpecific    VMS
        // 0x60-0x7E systemSupplierSpecific         SSS
        UDS_LEV_CTRLTP_ISOSAERESRVD = 0x7F  //!< ISOSAEReserved
    } EUdsComCtrlSf;

    typedef enum
    { // communication type, bits 0,1
        UDS_LEV_CTP_ISOSAERESRVD    = 0x0, //!< ISOSAEReserved
        UDS_LEV_CTP_NCM             = 0x1, //!< normalCommunicationMessages
        UDS_LEV_CTP_NWMCM           = 0x2, //!< networkManagementCommunicationMessages
        UDS_LEV_CTP_NWMCM_NCM       = 0x3  //!< networkManagementCommunicationMessages and normalCommunicationMessages
    } EUdsComCtrlComType;

    typedef enum
    {//subfunctions of service $85, ControlDTCSetting
        UDS_LEV_DTCSTP_ISOSAERESRVD = 0x00, //!< ISOSAEReserved
        UDS_LEV_DTCSTP_ON           = 0x01, //!< on
        UDS_LEV_DTCSTP_OFF          = 0x02 //!< off
        // 0x03-0x3F, 0x7F reserved                 ISOSAEReserved
        // 0x40-0x5F vehicleManufacturerSpecific    VMS
        // 0x60-0x7E systemSupplierSpecific         SSS
    } EUdsCdtcsSf;

    typedef enum
    {//InputOutputControlParameter for $2F
        UDS_LEV_IOCBI_RCTECU    = 0x00, //!< returnControlToECU
        UDS_LEV_IOCBI_RTD       = 0x01, //!< resetToDefault
        UDS_LEV_IOCBI_FCS       = 0x02, //!< freezeCurrentState
        UDS_LEV_IOCBI_STA       = 0x03  //!< shortTermAdjustment
        //.....
    } EUdsIoCbICp;


    typedef enum
    {//programming session switch options
        UDS_BLSWITCH_MANUAL     = 0x0,    //! no automatic switch, prg session handled by application
        UDS_BLSWITCH_AUTO_DSC   = 0x1,    //! switch directly after uds service $10 $02
        UDS_BLSWITCH_AUTO_SA    = 0x2     //! switch after positive uds service $27 when in prg session
    } EUdsBlSwitchMode;

    typedef enum
    {//write data by identifier DB List store mode
        UDS_DBSTORE_MODE_SHUTDOWN   = 0x0,  //! store the full ram list of member during shut down phase in nvm (ecu default)
        UDS_DBSTORE_MODE_DIRECT     = 0x1,  //! store the value directly in nvm
        UDS_DBSTORE_MODE_NOSTORE    = 0x2   //! no storage to nvm is initiated by UDS stack
    } EUdsDbStoreMode;

    typedef struct
    {//struct for mapping from uds security level to match access level
        TUint8 u8UdsSecurityLevel;      //! uds security level, 0 marks "invalid" entry
        EAccLevel eMatchAccessLevel;    //! match access level
    } TUdsAccessLevelMapping;


    //! - UDS protocol (J1939)
    typedef struct
    {
        //! Common
        TChar      achName[PTC_NAME_STR_LEN];    //!< [STR] - Block name
        //! Setting
        TBoolean   boUdsActiv;                   //!< [DEF] Protocol active
        EUdsRequestMode eUdsReqMode;             //!< [ENU] Uds request mode for multiple client handling
        ECBusHwBuf eUdsSndHwBufNo;               //!< [ENU] CAN send buffer position connection link
        ECBusHwBuf eUdsRcvHwBufNo;               //!< [ENU] CAN receive buffer position connection link
        TBoolean   boUdsCanExt;                  //!< [DEF] Extended CAN ID
        TUint16    u16UdsPhyStartAdr;            //!< [NUM] Phys. start address
        TUint8     u8UdsPhyTaAdr;                //!< [NUM] Phys. target address
        TUint8     u8UdsPhySaAdr;                //!< [NUM] Phys. source address
        TUint8     u8UdsPhyRaAdr;                //!< [NUM] Phys. remote address
        TUint16    u16UdsFuncStartAdr;           //!< [NUM] Func. start address
        TUint8     u8UdsFuncTaAdr;               //!< [NUM] Func. target address
        TUint8     u8UdsFuncSaAdr;               //!< [NUM] Func. source address
        TUint8     u8UdsFuncRaAdr;               //!< [NUM] Func. remote address

        ECanFormat eUdsDatIdForm;                //!< [ENU] Read/write data identifier
        ECanFormat eUdsDatValForm;               //!< [ENU] Read/write data values
        ECanFormat eUdsSevValForm;               //!< [ENU] Other service values
        TUint8     u8UdsVersion;                 //!< [NUM] UDS version setting

        ECanFormat eDtcFormat;                   //!< [ENU] DTC Format
        TUint16 u16BufInLen;                     //!< [NUM] Maximum length of uds request message
        TUint16 u16BufOutLen;                    //!< [NUM] Maximum length of uds response message, min 3+32*dtc+status=128

        TUint8     u8UdsFillByte;                //!< [NUM] value used to fill CAN msg to 8 Bytes

        TUdsAccessLevelMapping atAccessLevelMapping[UDS_ACCESS_MAPPING_TABLE_LEN];
        // Error
        TErrCfgFea   atErrFea[1];                //!< [CLA] - Error configuration
    }TPtcUds;


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for seed generation to be used in service $27
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  u8RequestSeedValue          request seed subfunction value(LEV_SAT_RSD)
    //! @param[in]  u8AccessDataRecordLength    length of optional parameter for service
    //! @param[in]  au8AccessDataRecord         optional parameter for service
    //! @param[in]  u8SeedBufferMaxSize         max length for seed value
    //! @param[out] au8SeedBuffer               array for seed value
    //! @param[out] pu8SeedSize                 length of seed value
    //! @return     UDS_COM_PR if everything ok otherwise the appropriate NRC
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsSeedFunction)( TUint8 const cu8UdsInstanceNumber,
                                                     TUint8 u8RequestSeedValue,
                                                     TUint8 au8AccessDataRecord[],
                                                     TUint8 u8AccessDataRecordLength,
                                                     TUint8 u8SeedBufferMaxSize,
                                                     TUint8 au8SeedBuffer[],
                                                     TUint8* pu8SeedSize );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for key generation to be used in uds service $27
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  u8SendKeyValue  sendkey subfunction value (LEV_SAT_SK)
    //! @param[in]  u8SeedSize      length of seed
    //! @param[in]  au8SeedBuffer   buffer containing seed
    //! @param[in]  u8KeyMaxSize    max length for key value
    //! @param[out] au8KeyBuffer    array for key value
    //! @param[out] pu8KeySize      length of key
    //! @return     UDS_COM_PR if everything ok, otherwise the appropriate NRC
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsKeyFunction)( TUint8 const cu8UdsInstanceNumber,
                                                    TUint8 u8SendKeyValue,
                                                    TUint8 u8SeedSize,
                                                    TUint8 au8SeedBuffer[],
                                                    TUint8 u8KeyMaxSize,
                                                    TUint8 au8KeyBuffer[],
                                                    TUint8* pu8KeySize );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used to check conditions when executing uds service
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  u16ServiceId    id of service to be executed
    //! @param[in]  au8Data         input data for service, READONLY
    //! @param[in]  u16DataLen      length of input data for service
    //! @return     UDS_COM_PR if conditions are ok, otherwise the appropriate NRC
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsConditionFunction)( TUint8 const cu8UdsInstanceNumber,
                                                          TUint16 u16ServiceId,
                                                          TUint8 au8Data[], TUint16 u16DataLen );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used to read data identifier($22)
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  u16Did          Data Identifier
    //! @param[in]  u16MDataMaxLen  Maximum available length for data in buffer
    //! @param[out] au8DataBuffer   Output buffer for Data
    //! @param[out] pu16DataSize    Length of output data
    //! @return     UDS_COM_PR if data successfully read, otherwise proper NRC. \n
    //!             If Function not responsible, return UDS_COM_SFNS to try comid lookup
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsReadDidFunction)( TUint8 const cu8UdsInstanceNumber,
                                                        TUint16 u16Did, TUint16 u16MDataMaxLen,
                                                        TUint8 au8DataBuffer[],
                                                        TUint16* pu16DataSize );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used to write data identifier($2E)
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]      u16Did          Data Identifier
    //! @param[in]      u16DataLen      Length of data in buffer
    //! @param[in]      au8DataBuffer   Input buffer of Data
    //! @param[inout]   pu8State        Pointer to u8 value from stack that is initialized with 0 if service is triggered.\n
    //!                                 Can be used by user to keep track of state in case of multicycle handling.
    //! @return     UDS_COM_PR if writing successful, otherwise proper NRC.
    //!             If Function not responsible, return UDS_COM_SFNS to try comid lookup
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsWriteDidFunction)( TUint8 const cu8UdsInstanceNumber, TUint16 u16Did, TUint16 u16DataLen,
                                                         TUint8 au8DataBuffer[], TUint8* pu8State );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used to control routines($31)
    //! @param[in]  cu8UdsInstanceNumber                   - UDS instance number(0..3)
    //! @param[in]  u8RoutineControlType        - Start/Stop/Result cmd
    //! @param[in]  u16RoutineIdentifier        - Routine identifier
    //! @param[in]  au8RoutineControlOptionRec  - Parameter data
    //! @param[in]  pu16DataSize                - Length of parameter data
    //! @param[out] au8RoutineStatusRec         - Output data, including routineInfo
    //! @param[out] pu16RoutineStatusRecLen     - Length of output data
    //! @return     UDS_COM_PR if data successfully read, otherwise NRC.
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsRoutineControlFunction)( TUint8 const cu8UdsInstanceNumber,
                                                               TUint8 u8RoutineControlType,
                                                               TUint16 u16RoutineIdentifier,
                                                               TUint8 au8RoutineControlOptionRec[],
                                                               TUint16 u16RecordLen,
                                                               TUint8 au8RoutineStatusRec[],
                                                               TUint16* pu16RoutineStatusRecLen );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used for input output control($2F)
    //! @param[in]  cu8UdsInstanceNumber               - UDS instance number(0..3)
    //! @param[in]  u16DataIdentifier           - Data identifier
    //! @param[in]  eIOControlParameter         - Control parameter
    //! @param[in]  au8ControlStateMask         - Input data
    //! @param[in]  u8ControlStateMaskLength    - Length of input data
    //! @param[out] au8ControlStatusRecord      - Control status record(without IOControlParameter)
    //! @param[out] pu8ControlStatusLength      - Length of control status record
    //! @return     UDS_COM_PR if successful, otherwise NRC.
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsIOControlFunction)( TUint8 const cu8UdsInstanceNumber,
                                                          TUint16 u16DataIdentifier,
                                                          EUdsIoCbICp eIOControlParameter,
                                                          TUint8 au8ControlStateMask[],
                                                          TUint8 u8ControlStatusMaskLength,
                                                          TUint8 au8ControlStatusRecord[],
                                                          TUint8* pu8ControlStatusLength );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used for CommunicationControl($28)
    //! @note       EnhancedAddressInformation and therefore nodeIdentifiactionNumber not supported
    //! @param[in]  cu8UdsInstanceNumber               - UDS instance number(0..3)
    //! @param[in]  u8ComControlType        - control type(see EUdsComCtrlSf for common values)
    //! @param[in]  u8ComType               - communication type(see EUdsComCtrlComType for common values)
    //! @return     UDS_COM_PR if successful, otherwise NRC.
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsCommCtrlFunc)( TUint8 const cu8UdsInstanceNumber,
                                                     TUint8 u8ComControlType,
                                                     TUint8 u8ComType );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used for ControlDTCSetting ($85)
    //! @param[in]  cu8UdsInstanceNumber               - UDS instance number(0..3)
    //! @param[in]  u8SettingType           - setting type(e.g. on=0x01/off=0x02)
    //! @param[in]  au8ControlOptionRecord  - control option record
    //! @param[in]  u8ControlOptionLength   - length of control option record
    //! @return     UDS_COM_PR if successful, otherwise NRC.
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsCtrlDtcFunc)( TUint8 const cu8UdsInstanceNumber,
                                                    TUint8 u8SettingType,
                                                    TUint8* pu8ControlOptionRecord,
                                                    TUint8 u8ControlOptionLength );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function used retrieve snapshot data($19 $4)
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  ptRecExt            - Match core error record
    //! @param[in]  u8DtcSnapshotRecNo  - DTCSnapshotRecordNumber(e.g. identifying first/last)
    //! @param[in]  u16MaxDataLen       - Max allowed snapshot data length
    //! @param[out] au8Data             - Output buffer for snapshot data
    //! @param[out] pu16DataLen         - Length of snapshot data
    //! @retval     UDS_COM_PR      - successful
    //! @retval     UDS_COM_ROOR    - snapshot data not found
    //! @retval     UDS_COM_SFNS    - if snapshot retrieval not supported
    //! @details
    //! The data to be written has to contain:
    //!     u8DtcSnapshotRecordNumber, u8DtcSnapshotRecordNumberOfIdentifiers, DTCSnapshotRecord. \n
    //!     DTCSnapshotRecord has to start with the associated data identifier(s) \n 
    //! see Table Iso 14229-1:2013, T 274
    //--------------------------------------------------------------------------------------------------
    typedef EUdsResponseCode (*TFpeUdsDtcSnapshotFunc)( TUint8 const cu8UdsInstanceNumber, 
                                                        TCoreErrRecExt* ptRecExt, TUint8 u8DtcSnapshotRecNo,
                                                        TUint16 u16MaxDataLen,
                                                        TUint8 au8Data[], TUint16* pu16DataLen );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Prototype for function that is called when a session switch occurs
    //! @details    This could happen with $10 or by timeout(S3)
    //! @param[in]  cu8UdsInstanceNumber           - UDS instance number(0..3)
    //! @param[in]  u8NewSession        Session that is switched to
    //! @param[in]  u8OldSession        Session that was active before
    //--------------------------------------------------------------------------------------------------
    typedef TVoid (*TFpvUdsSessionSwitchFunction)( TUint8 const cu8UdsInstanceNumber, 
                                                   TUint8 u8NewSession, TUint8 u8OldSession );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Return the UDS Error Status / Error over write control
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  ptErrCntl (NULL - no error control)
    //! @return     const ptr to error status struct or NULL if cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern const TBehErrSta *cptPtcUdsErrSta( TUint8 const cu8UdsInstanceNumber, TBehErrCntl *ptErrCntl );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - version information [function call for the eCorePtcRegistry(..)]
    //! @retval     *cptVer - Pointer of versions information
    //--------------------------------------------------------------------------------------------------
    extern const TVerChapCom *cptPtcUdsVersionsInfo( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - Version check [function call for the eCorePtcRegistry(..)]
    //! @retval     TRUE   - is correct
    //! @retval     FALSE  - is incorrect
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsVersionCheck( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - application call - function call for the eCorePtcRegistry(..)
    //! @param[in]  eMainPhase  - show the MainPhase
    //--------------------------------------------------------------------------------------------------
    extern TVoid vPtcUdsAppCall( EMainPhase eMainPhase );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - shut down call [function call for the eCorePtcRegistry(..)]
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsShutDown( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - Receive function call [function call for the eCorePtcRegistry(..)]
    //! @param[in]  eHwBuf    - CAN hardware buffer
    //! @param[in]  ptRcvMsg  - receive message
    //! @retval     TRUE      - consume the message - message doesn't affect the system any more
    //! @retval     FALSE     - the message will be handled by the system
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsRcvHwBuf( ECBusHwBuf eHwBuf, TRcvMsg* ptRcvMsg );

    //--------------------------------------------------------------------------------------------------
    //! @brief     Uds protocol - send function call [function call for the eCorePtcRegistry(..)]
    //! @param[in] eHwBuf    - CAN hardware buffer
    //! @param[in] ptSndMsg  - send message
    //! @retval    TRUE      - send ptSndMsg out
    //! @retval    FALSE     - dont't send ptSndMsg out
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsSndHwBuf( ECBusHwBuf eHwBuf, TSndMsg* ptSndMsg );

    // Service function ===============================================================================

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the UDS-Stack "write by identifier" mode
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber - UDS instance number(0..3)
    //! @param[in]  eUdsDbStoreMode     - look EUdsDbStoreMode
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8InstNo is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetWriteDataByIdentifierMode( TUint8 const cu8UdsInstanceNumber, EUdsDbStoreMode eUdsDbStoreMode );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the start position for the number part of the 'Vehicle serial number'
    //!             Used for default seed algorithm.
    //!             e.g. Vehicle serial number:7RM32YG4M00007328
    //!                           Bit position:01234567890123456
    //!             The start position for 7328 is u8Pos=13
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  u8Pos   - position start in the achVehSerNo [Default is 0]
    //! @retval     R_OKAY  - valid parameter
    //! @retval     R_RANGE - u8Pos is to high or cu8UdsInstanceNumber out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetKeyVehSerNoPosition( TUint8 const cu8UdsInstanceNumber, TUint8 u8Pos );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function used to handle request seed for service $27
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfePtcUdsSeedFunction - user function to handle request seed
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetSeedFunction( TUint8 const cu8UdsInstanceNumber,TFpeUdsSeedFunction pfePtcUdsSeedFunction );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function used to handle send key for service $27
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfePtcUdsKeyFunction - user function to handle send key
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetKeyFunction( TUint8 const cu8UdsInstanceNumber,TFpeUdsKeyFunction pfePtcUdsKeyFunction );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function used to check conditions for UDS services
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfePtcUdsConditionFunction - user function to check conditions
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetConditionFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsConditionFunction pfePtcUdsConditionFunction );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to read DID
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfePtcUdsReadDidFunction - user function to read DID
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetReadDidFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsReadDidFunction pfePtcUdsReadDidFunction );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to write DID
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfePtcUdsWriteDidFunction - user function to write DID
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetWriteDidFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsWriteDidFunction pfePtcUdsWriteDidFunction );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function for routine control callback
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfeRoutineControlFunc - user function for routine control
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetRoutineControlFunc( TUint8 const cu8UdsInstanceNumber, TFpeUdsRoutineControlFunction pfeRoutineControlFunc );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function for io control callback
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfeIOControlFunc - user function for io control
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetIOControlFunc( TUint8 const cu8UdsInstanceNumber, TFpeUdsIOControlFunction pfeIOControlFunc );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function for session switch callback
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param [in] pfvSessionSwitchFunc - user function for session switch
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetSessionSwitchFunc( TUint8 const cu8UdsInstanceNumber, TFpvUdsSessionSwitchFunction pfvSessionSwitchFunc );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Returns currently active diagnostic session(int value)
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @return     TUint8, active diagnostic session or 0xff if cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8PtcUdsGetDiagnosticSession( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Returns currently unlocked key level(raw value)
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @return     TUint8, unlocked security level, always uneven or 0 or 0xff if cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8PtcUdsGetUnlockedSecurityLevel( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the mapping for a security level to a match access level,
    //!             To overwrite PDT settings, call in eAppStartUp or later
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  u8EntryIndex        table index to use for given mapping
    //! @param[in]  u8UdsSecurityLevel  Security level set by UDS-SecurityAccess service
    //! @param[in]  eMatchAccessLevel   EAccLevel to be used if u8UdsSecurityLevel is active
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - u8EntryIndex is too high or cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetAccessLevelMapping( TUint8 const cu8UdsInstanceNumber, TUint8 u8EntryIndex, 
                                                 TUint8 u8UdsSecurityLevel, EAccLevel eMatchAccessLevel );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Returns currently used MATCH AccLevel in UDS
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @return     EAccLevel    - currently used MATCH AccLevel, ACC_UNDEF if cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern EAccLevel ePtcUdsGetAccessLevel( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the access level used to handle error list
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  eAcc        Match access level used to handle error list
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetErrListAccess( TUint8 const cu8UdsInstanceNumber, EAccLevel eAcc );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set timeout/attempts parameter for SecurityAccess service
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @details    If this function is called in FixInit, the timeout is also used immediately after reset
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  u32SecurityLockoutTime          - [ms] time to wait after reset/x invalid keys
    //! @param[in]  u8MaxSecurityAccessAttempts     - number of allowed attempts before lockout
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetSecurityAccessTimeout( TUint8 const cu8UdsInstanceNumber, TUint32 u32SecurityLockoutTime,
                                                    TUint8 u8MaxSecurityAccessAttempts );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to retrieve snapshot information
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfeDtcSnapShotFunc          -used defined function to retrieve snapshot data
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetDtcSnapshotFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsDtcSnapshotFunc pfeDtcSnapShotFunc );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to handle communication control($28)
    //! @note       Application has to handle actual control and session handling for this service.\n
    //!             (e.g. reenable communication after session changes)
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfeComControlFunc          -user defined function to handle communication control
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetCommCtrlFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsCommCtrlFunc pfeComControlFunc );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Set the user function to handle control dtc setting($85)
    //! @note       Application has to handle actual control and session handling for this service.\n
    //!             (e.g. reenable setting dtc changes)
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  cu8UdsInstanceNumber    - UDS instance number(0..3)
    //! @param[in]  pfeCtrlDtcFunc  - user defined function to handle service ControlDtcSetting
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //! @details    For HyICU: If this function is not set by user, the stack will handle $85 service automatically.\n
    //!             The stack will disable/enable error state machine on request and re-enable
    //!             error state machine if session switched to default session.
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetCtrlDtcFunction( TUint8 const cu8UdsInstanceNumber, TFpeUdsCtrlDtcFunc pfeCtrlDtcFunc );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Configure mode of switch to bootloader programming session
    //! @pre        phase > MAIN_CORE_COM_READY
    //! @param[in]  eSwitchMode        Defines time of switch(default: UDS_BLSWITCH_AUTO_DSC): \n
    //!                                - UDS_BLSWITCH_MANUAL: no automatic switch, handled by app \n
    //!                                - UDS_BLSWITCH_AUTO_DSC: switch directly after service $10 $02 \n 
    //!                                - UDS_BLSWITCH_AUTO_SA: switch after service $27 when in prg sess \n 
    //! @param[in]  boBootloaderResponse    defines if bootloader finishes the associated uds response(default: FALSE)
    //!                                     - TRUE: bootloader sends response to request
    //!                                     - FALSE: ptcuds stack sends response
    //! @param[in]  boSoftBlSwitch          defines if soft reset/shutdown is done before switch to BL(default: FALSE)
    //!                                     - TRUE: shutdown phase executed before switch(e.g. to store Err/DBs first)
    //!                                     - FALSE: immediate switch without shutdown phases
    //! @retval     R_OKAY      - ok
    //! @retval     R_PARAMETER - invalid parameter
    //--------------------------------------------------------------------------------------------------
    ERetVal ePtcUdsConfigureBootloaderSwitch( EUdsBlSwitchMode eSwitchMode,
                                              TBoolean boBootloaderResponse, TBoolean boSoftBlSwitch );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Return if extended CAN IDs are used
    //! @retval     TRUE    - using extended(29bit) CAN IDs
    //! @retval     FALSE   - using standard(11bit) CAN IDs
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsIsCanExt( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return configured CAN ID for physically received messages
    //! @return     Phy Rcv CAN ID
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32PtcUdsGetPhyRcvId( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return configured CAN ID for sending messages
    //! @return     Snd CAN ID
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32PtcUdsGetPhySndId( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return configured CAN ID for functionally received messages
    //! @return     Func Rcv CAN ID
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32PtcUdsGetFuncRcvId( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Return current number of failed security access attempts
    //! @return     failed attempts
    //--------------------------------------------------------------------------------------------------
    extern TUint8 u8PtcUdsGetFailedAttempts( TUint8 const cu8UdsInstanceNumber );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set current number of failed security access attempts
    //! @param   u8NumberOfFailedAttempts   - number of failed attempts
    //--------------------------------------------------------------------------------------------------
    extern TVoid vPtcUdsSetFailedAttempts( TUint8 const cu8UdsInstanceNumber, TUint8 u8NumberOfFailedAttempts );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Reinit Can Ids
    //! @details    Example for boExt=TRUE, physical request: \n
    //!              Tester->ECU: <18DA><u8Sa><u8Ta> \n
    //!              ECU->Tester: <18DA><u8Ta><u8Sa>
    //!              First 13 bits depend on u16UdsPhyStartAdr setting in autocode
    //! @param[in]  cu8UdsInstanceNumber   - UDS instance number(0..3)
    //! @param      boExt       - use extended CAN IDs
    //! @param      u8Sa        - ECU source address
    //! @param      u8Ta        - ECU target address(tester source address)
    //! @param      u8FunSa     - ECU functional source address(normally 0xFF!)
    //! @param      u8FunTa     - ECU functional target address(normally same as u8Ta!)
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsReInitCanIds( TUint8 const cu8UdsInstanceNumber, TBoolean boExt, TUint8 u8Sa, TUint8 u8Ta, TUint8 u8FuncSa, TUint8 u8FuncTa );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Set used CAN IDs
    //! @param[in]  cu8UdsInstanceNumber   - UDS instance number(0..3)
    //! @param      boExt       - use extended CAN IDs
    //! @param      u32Rcv      - CAN ID for physically addressed receive messages(Tester->ECU)
    //! @param      u32Snd      - CAN ID for transmitting messages (ECU->Tester)
    //! @param      u32RcvFunc  - CAN ID for functionally addressed receive messages(Tester->ECU/Broadcast)
    //! @retval     R_OKAY  - ok
    //! @retval     R_RANGE - cu8UdsInstanceNumber is out of range
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSetCanIds( TUint8 const cu8UdsInstanceNumber, TBoolean boExt, TUint32 u32Rcv, TUint32 u32Snd, TUint32 u32RcvFunc );

    #endif//CANBUS


    /////////////////////////////// BSP dependent functionality ////////////////////////////////////////

    //--------------------------------------------------------------------------------------------------
    //! @brief      Validate Brandingblock, mandatory to call once at start before using BRBL
    //! @details    Hardware dependent - works on TTC3x and TTC2xxx
    //! @retval     R_OKAY      - ok
    //! @retval     R_CONFIG    - Branding block inconsistent, CRC wrong
    //! @retval     R_BSP       - Branding block does not match with bootloader
    //! @retval     R_SUPPORT   - functionality not supported on target platform
    //! @retval     R_UNKNOWN   - Undocumented function behavior
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsValidateBrbl( TVoid );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Get Data By Identifier(DID) from branding block
    //! @param[in]  u16Did          Data Identifier
    //! @param[in]  u16MaxDataLen   Max data length to be received
    //! @param[out] au8Data         Output buffer(size >= u16MaxDataLen, for 2xxx>=16Byts)
    //! @param[out] pu16DataLen     Output length
    //! @retval     UDS_COM_PR      - ok
    //! @retval     UDS_COM_ROOR    - did not found
    //! @retval     UDS_COM_RTL     - data too long
    //! @retval     UDS_COM_GPF     - branding block function error
    //--------------------------------------------------------------------------------------------------
    EUdsResponseCode ePtcUdsGetDataFromBrbl( TUint16 u16Did, TUint16 u16MaxDataLen,
                                             TUint8 au8Data[], TUint16* pu16DataLen );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Create random seed [with io driver if possible]
    //! @return     32bit seed value
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32PtcUdsCreateSeed( TVoid );


    //--------------------------------------------------------------------------------------------------
    //! @brief      Create key by enciphering seed [using io driver function if possible]
    //! @note       XTEA with 64 feistel rounds, see TTC3X C API manual 
    //! @param[in]  u32Seed             seed(data) to be encrypted
    //! @param[in]  au32KeyMask         secret 128bit mask(4*32bit)
    //! @param[in]  boMaskBrblEncrypted TRUE: au32KeyMask is encrypted in branding block, FALSE = plain
    //! @return                     32Bit encrypted Key
    //! @warning    make sure au32KeyMask contains accessible 128bit
    //--------------------------------------------------------------------------------------------------
    extern TUint32 u32PtcUdsCreateKey( TUint32 u32Seed, TUint32 au32KeyMask[], TBoolean boMaskBrblEncrypted );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Check if Bootloader uses same UDS CAN settings as application UDS stack/given parameters
    //! @param[in]  u32RcvId      - phys rcv can id
    //! @param[in]  u32SndId      - snd can id
    //! @param[in]  u32FuncRcvId  - func rcv can id
    //! @retval     R_OKAY      - ok
    //! @retval     R_CONFIG    - configuration mismatch
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsCheckBlConsistency( TUint32 u32RcvId, TUint32 u32SndId, TUint32 u32FuncRcvId );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Get  secret key(mask) from bootloader branding block(encrypted on TTC3x)
    //! @param[in]  u8KeyNum         Index within key table to read from
    //! @param[out] pcu32KeyBuffer   U32-Array with [at least] 4 elements( -> 16 Byte) to store the key to.
    //! @param[in]  u8KeyBufferLen   Length of array pcu32KeyBuffer
    //! @retval     R_OKAY      - ok
    //! @retval     R_PARAMETER - invalid parameter(index wrong or nullpointer)
    //! @retval     R_CONFIG    - branding block not configured
    //! @retval     R_SUPPORT   - function not supported on target platform
    //! @retval     R_UNKNOWN   - unexpected bsp error
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsGetSecretKey( TUint8 u8KeyNum, TUint32* const pcu32KeyBuffer, TUint8 u8KeyBufferLen );



    //--------------------------------------------------------------------------------------------------
    //! @brief      Direct switch to bootloader
    //! @pre        Successful call to ePtcUdsPrepSwitchToProgs for some HW needed, so always call before
    //! @details    Hardware dependent - works on TTC3x, ICU and TTC2xxx
    //! @param[in]  eSwitchMode   - UDS_BLSWITCH_MANUAL - switch to bootloader and stay there(default session)
    //!                           - UDS_BLSWITCH_AUTO_DSC - after switch to bootloader the UDS programming session is active,
    //!                                                     but security access has to be performed  
    //!                           - UDS_BLSWITCH_AUTO_SA - after switch to bootloader the UDS programming session is active
    //!                                                    and security level 1 unlocked
    //! @param[in]  boBlResponse  - TRUE - bootloader sends UDS response message depending on eSwitchMode
    //!                                     -# UDS_BLSWITCH_AUTO_DSC: Diagnostic SessionControl, switch to ProgrammingSession( $50 $02),
    //!                                     -# UDS_BLSWITCH_AUTO_SA:  SecurityAccess SendKey for security level 1( e.g. $67 $62 )
    //!                                     -# UDS_BLSWITCH_MANUAL:   no message sent   
    //!                           - FALSE - no message sent by bootloader
    //! @retval     R_OKAY              - OK, normally switch already occurs, so function does not return to application
    //! @retval     R_CONFIG            - io driver init was not called before
    //! @retval     R_PARAMETER         - invalid parameter
    //! @retval     R_NOT_INITIALIZED   - driver tasks not initialized(wrong phase)
    //! @retval     R_MEMORY            - out of os resources
    //! @retval     R_LOCKED            - task does not have permissions
    //! @retval     R_UNKNOWN           - undocumented return from bsp function
    //! @retval     R_SUPPORT           - functionality not supported
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsSwitchToBl( EUdsBlSwitchMode eSwitchMode, TBoolean boBlResponse );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Prepare switch to BL programming session, e.g. by writing flag to NVMEM
    //! @return     HW dependent, R_OKAY -> okay, R_BUSY -> call again next cycle, others=ERROR
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsPrepSwitchToProgs( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Do a hard reset
    //! @details    Hardware dependent - works on TTC3x and ICU
    //! @retval     R_OKAY - ok, usually reset already triggered
    //! @retval     R_SUPPORT -  not supported
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsHardReset( TVoid );

#ifdef COMPILER_SWITCH_FAM_UNJO
    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - Check current download status
    //! @details    Hardware dependent - only for UNJO
    //! @retval     TRUE   - download is in progress
    //! @retval     FALSE  - no current download
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsDownloadStatus( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - Check current upload status
    //! @details    Hardware dependent - only for UNJO
    //! @retval     TRUE   - upload is in progress
    //! @retval     FALSE  - no current upload
    //--------------------------------------------------------------------------------------------------
    extern TBoolean boPtcUdsUploadStatus( TVoid );

    //--------------------------------------------------------------------------------------------------
    //! @brief      Uds protocol - disable upload & download services
    //! @details    Hardware dependent - only for UNJO
    //!                            if disabled a negative response with UDS_COM_SNSIAS is sent on service request
    //! @param[in]  boDisable    - TRUE  -  up-/download disabled
    //!                          - FALSE -  up-/download enabled
    //! @retval     R_OKAY       - disabled
    //! @retval     R_CONFIG     - up-/download in progress
    //! @retval     R_SUPPORT    - functionality not supported 
    //--------------------------------------------------------------------------------------------------
    extern ERetVal ePtcUdsDisableUpDownload( TBoolean boDisable );
#endif

#endif
