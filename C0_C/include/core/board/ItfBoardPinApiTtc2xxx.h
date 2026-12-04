//**************************************************************************************************
/*!
@file       ItfBoardPinApiTtc2xxx.h
@brief      General layer struct
@note       IF YOU USE THE FUNCTIONS IN THIS H-FILE, THE HYDAC PRODUCT LIABILITY WILL BE EXTINGUISHED
@version    1.0.0
*/
//**************************************************************************************************

#ifndef  __ITFBOARDPINAPITTC2XXX__
    #define __ITFBOARDPINAPITTC2XXX__

    #include <ItfTypes.h>
    #include <autoconfig.h>

    #ifdef COMPILER_SWITCH_PLATFORM_TTC2XXX

    // ==============================================================================================================
    // !! The use of these functions in the application leads immediately to the exclusion of the HYDAC liability. !!
    // !! The use of the entire application with all the components used a call at your own risk.                  !!
    // !! IF YOU USE THE FUNCTIONS IN THIS H-FILE, THE HYDAC PRODUCT LIABILITY WILL BE EXTINGUISHED                !!
    // ==============================================================================================================

    #if defined(COMPILER_SWITCH_CORE_BUILD) || defined(COMPILER_SWITCH_PTC_BUILD)
    // Only for the CORE-Build or for the Protocol-Build usable

        //! Pin Input
        typedef enum
        {
            PININ_NA,                               //!< Type: [-]      Not Available
            PININ_ERR,                              //!< Type: [-]      Pin Init Error
            PININ_STA,                              //!< Type: [DEF]    status
            PININ_DIN,                              //!< Type: [0/1]    Digital Input
            PININ_VIN,                              //!< Type: [U]      Voltage Input
            PININ_RES,                              //!< Type: [R]      Resistive configuration
            PININ_CIN,                              //!< Type: [I]      Current Input
            PININ_CNT,                              //!< Type: [cnt]    incremental input pin
            PININ_INC,                              //!< Type: [cnt+/-] incremental input dual pin
            PININ_CPX,                              //!< Type: [STU]    complex input struct
            PININ_DOU_STA,                          //!< Type: [DEF]    For the dou - the status input
            PININ_DOU_VIN,                          //!< Type: [mV]     For the dou - the vin input
            PININ_DOU_CIN,                          //!< Type: [mA]     TTC5X: For the dou - the cin input - Genau LowSide Cin-Messung mit einen PWM-Pin
            PININ_DOU_VCIN,                         //!< Type: [mV,mA]  For the dou - the vin and cin input
            PININ_PWM_STA,                          //!< Type: [DEF]    For the pwm - the status input
            PININ_PWM_VIN,                          //!< Type: [mV]     For the pwm - the vin input
            PININ_PWM_CIN,                          //!< Type: [mA]     For the pwm - the cin input
            PININ_LED_STA,                          //!< Type: [DEF]    For the led - the status input
            PININ_PVG_STA,                          //!< Type: [DEF]    For the pvg - the status input
            PININ_VOU_STA,                          //!< Type: [DEF]    For the vou - the status input
            PININ_VOU_VIN                           //!< Type: [mV]     For the vou - the vin input
            #ifndef COMPILER_SWITCH_FAM_TTC20XX
            ,PININ_EOU_STA                         //!< Type: [DEF]    For the eso out - the status input
            ,PININ_EOU_VIN                          //!< Type: [mV]     For the eso out - the vin input
            #endif // !COMPILER_SWITCH_FAM_TTC20XX
        } EEcuPinInTyp;

        //! Pin Output
        typedef enum
        {//
             PINOUT_NA                              //!< Type: [-]     Not Available
            ,PINOUT_ERR                             //!< Type: [-]     Pin Init Error
            ,PINOUT_DOU                             //!< Type: [0/1]   Digital Output
            ,PINOUT_PWM                             //!< Type: [duty]  PWM Output
            ,PINOUT_LED                             //!< Type: [0,1]   LED driver
            ,PINOUT_PVG                             //!< Type: [%/100] Percent of UBat
            ,PINOUT_VOU                             //!< Type: [mV]    Voltage Output
            #ifndef COMPILER_SWITCH_FAM_TTC20XX
            ,PINOUT_EOU                             //!< Type: [mV]    Emergency Shutoff Output
            #endif // !COMPILER_SWITCH_FAM_TTC20XX
        } EEcuPinOutTyp;

        //! Digital Input - Update Bits
        #define DIN_UPD_BSP_DIN 0x01                //!< Update Bit - DIN value updated by BSP
        #define DIN_UPD_DIN_STA 0x02                //!< Update Bit - DIN status updated

        //! Digital Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TBoolean   boDin;                       //!< Digital Input Value
        } LDin;

        //! Voltage Input - Update Bits
        #define VIN_UPD_BSP_VIN 0x01                //!< Update Bit - VIN value updated by BSP
        #define VIN_UPD_VIN_STA 0x02                //!< Update Bit - VIN status updated
        #define VIN_UPD_DIN     0x04                //!< Update Bit - DIN value updated (calculated)

        //! Voltage Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TUint16    u16Vin;                      //!< Voltage Input Value
            TBoolean   boDin;                       //!< Digital Input Value (for the schmitt trigger)
        } LVin;

        //! Resistor Input - Update Bits
        #define RES_UPD_BSP_RES 0x01                //!< Update Bit - RES value updated by BSP
        #define RES_UPD_RES_STA 0x02                //!< Update Bit - RES status updated

        //! Resistor Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TUint16    u16Res;                      //!< Resistor Input Value (16-bit)
            TUint32    u32Res;                      //!< Resistor Input Value (32-bit)
        } LRes;

        //! Current Input - Update Bits
        #define CIN_UPD_BSP_CIN 0x01                //!< Update Bit - CIN value updated by BSP
        #define CIN_UPD_CIN_STA 0x02                //!< Update Bit - CIN status updated
        #define CIN_UPD_DIN     0x04                //!< Update Bit - DIN value updated (calculated)

        //! Current Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TUint16    u16Cin;                      //!< Current Input Value
            TBoolean   boDinVal;                    //!< Digital Input Value (for the schmitt trigger)
        } LCin;

        //! Frequency Input - Update Bits
        #define FIN_UPD_VIN          0x01           //!< Update Bit - VIN value updated
        #define FIN_UPD_FIN          0x02           //!< Update Bit - FIN value updated
        #define FIN_UPD_FIN_STA      0x08           //!< Update Bit - FIN status updated

        //! Frequency Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update
            EPinStatus eSta;                        //!< Status (FIN)
            TBoolean   boFresh;                     //!< Fresh Flag (FIN)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (FIN)
            TUint16    u16Fin;                      //!< Frequency Input Value
            EPinStatus eVinSta;                     //!< Voltage Status
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage value
        } LFin;

        //! Pulse Input - Update Bits
        #define PUL_UPD_HT  0x01                    //!< Update Bit - HT value updated

        //! Pulse Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TUint32    u32Ht;                       //!< High Time Value
        } LPul;

        //! Counter Input - Update Bits
        #define CNT_UPD_BSP_CNT  0x01               //!< Update Bit - CNT value updated by BSP
        #define CNT_UPD_BSP_VIN  0x02               //!< Update Bit - VIN value updated by BSP (HW read with one call)
        #define CNT_UPD_BSP_DIN  0x04               //!< Update Bit - DIN value updated by BSP (HW read with one call)
        #define CNT_UPD_CNT_STA  0x08               //!< Update Bit - CNT status updated
        #define CNT_UPD_VIN      0x10               //!< Update Bit - VIN value updated (HW read with one call)
        #define CNT_UPD_DIN      0x20               //!< Update Bit - DIN value updated (HW read with one call)

        //! Counter Input
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TUint32    u32Cnt;                      //!< Counter Input Value
            TUint16    u16Vin;                      //!< Voltage Input Value
        } LCnt;

        //! PWM Output - Update Bits
        #define PWM_UPD_BSP_PWM  0x01               //!< Update Bit - PWM value updated by BSP
        #define PWM_UPD_BSP_CIN  0x02               //!< Update Bit - CIN value updated by BSP
        #define PWM_UPD_BSP_FIN  0x04               //!< Update Bit - FIN value updated by BSP
        #define PWM_UPD_CIN_STA  0x08               //!< Update Bit - CIN status updated
        #define PWM_UPD_HT       0x10               //!< Update Bit - HT value updated
        #define PWM_UPD_PER      0x20               //!< Update Bit - Period value updated
        #define PWM_UPD_VIN      0x40               //!< Update Bit - VIN value updated

        //! PWM Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update
            EPinStatus eSta;                        //!< Status (PWM)
            TBoolean   boFresh;                     //!< Fresh Flag (PWM)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (PWM)
            TUint16    u16Pwm;                      //!< PWM Output Value
            // Input Values
            TUint16    u16Ht;                       //!< High Time Value
            TUint16    u16Periode;                  //!< Period Value

            EPinStatus eCinSta;                     //!< Status (CIN)
            TBoolean   boCinFresh;                  //!< Fresh Flag (CIN)
            TUint8     u8CinFreshCnt;               //!< Fresh Counter (CIN)
            TUint32    u32CinVal;                   //!< Current Input Value

            EPinStatus eVinSta;                     //!< Status (VIN)
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage Input Value

            TUint16    u16Fin;                      //!< Frequency Input Value
            TBoolean   boProtectTimeReport;         //!< Protection Time Report
            TBoolean   boResolveFinish;             //!< Resolve Finish
        } LPwm;

        //! Digital Output - Update Bits
        #define DOU_UPD_BSP_DOU    0x01             //!< Update Bit - DOU value requested to be set by BSP
        #define DOU_UPD_BSP_VIN    0x02             //!< Update Bit - VIN value updated by BSP
        #define DOU_UPD_BSP_CIN    0x08             //!< Update Bit - CIN value updated by BSP
        #define DOU_UPD_VIN_STA    0x10             //!< Update Bit - VIN status updated
        #define DOU_UPD_CIN_STA    0x20             //!< Update Bit - CIN status updated

        //! Digital Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status (DOU)
            TBoolean   boFresh;                     //!< Fresh Flag (DOU)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (DOU)
            TBoolean   boDou;                       //!< Digital Output Value
            // Input Values
            EPinStatus eVinSta;                     //!< Status (VIN)
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage Input Value
            EPinStatus eCinSta;                     //!< Status (CIN)
            TBoolean   boCinFresh;                  //!< Fresh Flag (CIN)
            TUint8     u8CinFreshCnt;               //!< Fresh Counter (CIN)
            TUint16    u16CinVal;                   //!< Current Input Value

            TBoolean   boProtectTimeReport;         //!< Protection Time Report
        } LDou;

        //! LED Output - Update Bits
        #define LED_UPD_BSP_LED    0x01             //!< Update Bit - LED value requested to be set by BSP
        #define LED_UPD_BSP_VAL    0x02             //!< Update Bit - Not Used for TTC2xxx
        #define LED_UPD_VAL_STA    0x04             //!< Update Bit - LED status updated

        //! LED Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status
            TBoolean   boFresh;                     //!< Fresh Flag
            TUint8     u8FreshCnt;                  //!< Fresh Counter
            TBoolean   boLed;                       //!< LED Output Value
        } LLed;

        //! PVG Output - Update Bits
        #define PVG_UPD_BSP_PVG    0x01             //!< Update Bit - PVG value requested to be set by BSP
        #define PVG_UPD_BSP_VIN    0x02             //!< Update Bit - VIN value updated by BSP
        #define PVG_UPD_PVG_STA    0x04             //!< Update Bit - PVG status updated
        #define PVG_UPD_VIN_STA    0x08             //!< Update Bit - VIN status updated

        //! PVG Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status (PVG)
            TBoolean   boFresh;                     //!< Fresh Flag (PVG)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (PVG)
            TUint16    u16Pvg;                      //!< PVG Output Value

            EPinStatus eVinSta;                     //!< Status (VIN)
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage Input Value
        } LPvg;

        //! Voltage Output - Update Bits
        #define VOU_UPD_BSP_VOU    0x01             //!< Update Bit - VOU value requested to be set by BSP
        #define VOU_UPD_BSP_VIN    0x02             //!< Update Bit - VIN value updated by BSP
        #define VOU_UPD_VIN_STA    0x04             //!< Update Bit - VIN status updated

        //! Voltage Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask
            EPinStatus eSta;                        //!< Status (VOU)
            TBoolean   boFresh;                     //!< Fresh Flag (VOU)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (VOU)
            TUint16    u16Vou;                      //!< Voltage Output Value

            EPinStatus eVinSta;                     //!< Status (VIN)
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage Input Value
        } LVou;

        //! Complex Input - Update Bits
        #define CPX_UPD_BSP       0x01              //!< Update Bit
        #define CPX_UPD_BSP_CIN   0x02              //!< Update Bit
        #define CPX_UPD_FIN_STA   0x04              //!< Update Bit
        #define CPX_UPD_PULWID    0x08              //!< Update Bit - 32-Bit
        #define CPX_UPD_VIN       0x10              //!< Update Bit
        #define CPX_UPD_CNT       0x20              //!< Update Bit
        #define CPX_UPD_FINMIL    0x40              //!< Update Bit
        #define CPX_UPD_CIN_STA   0x80              //!< Update Bit

        //! Complex Input
        typedef struct
        {
            TUint8      u8Upd;                      //!< Update Mask
            ERetVal     eRetVal;                    //!< Return Value
             // Fresh counter +boVinFresh only internal values for SC compatibility
            TUint8      u8FreshCnt;                 //!< [NUM]  Fresh Counter
            TBoolean    boVinFresh;                 //!< [Bit]  Fresh Flag (VIN)
            TUint8      u8VinFreshCnt;              //!< [NUM]  Fresh Counter (VIN)
            TUint8      u8CinFreshCnt;              //!< [NUM]  Fresh Counter (CIN)
            TComplexVal tCpx;                       //!< Complex Structure
        } LXCpx;

        //! Increment Input - Update Bits
        #define INC_UPD_BSP     0x01                //!< Update Bit
        #define INC_UPD_CNT_STA 0x02                //!< Update Bit
        #define INC_UPD_VINMAS  0x04                //!< Update Bit
        #define INC_UPD_VINSLA  0x08                //!< Update Bit
        #define INC_UPD_DINMAS  0x10                //!< Update Bit
        #define INC_UPD_DINSLA  0x20                //!< Update Bit

        //! Increment Input
        typedef struct
        {
            TUint8        u8Upd;                    //!< Update Mask
            ERetVal       eRetVal;                  //!< Return Value
             // Fresh counter only internal values
            TUint8        u8FreshCnt;               //!< [NUM] Fresh Counter
            TFinIncValue  tInc;                     //!< Increment Structure
        } LXInc;

         #ifndef COMPILER_SWITCH_FAM_TTC20XX
        //! Emergency Shutoff Output - Update Bits
        #define EOU_UPD_BSP_EOU    0x01             //!< Update Bit - EOU value requested to be set by BSP
        #define EOU_UPD_BSP_VIN    0x02             //!< Update Bit - VIN value updated by BSP
        #define EOU_UPD_VIN_STA    0x04             //!< Update Bit - VIN status updated

        //! Emergency Shutoff Output
        typedef struct
        {
            TUint8     u8Upd;                       //!< Update Mask

            EPinStatus eSta;                        //!< Status (EOU)
            TBoolean   boFresh;                     //!< Fresh Flag (EOU)
            TUint8     u8FreshCnt;                  //!< Fresh Counter (EOU)
            TUint16    u16Eou;                      //!< Emergency Shutoff Output Value

            EPinStatus eVinSta;                     //!< Status (VIN)
            TBoolean   boVinFresh;                  //!< Fresh Flag (VIN)
            TUint8     u8VinFreshCnt;               //!< Fresh Counter (VIN)
            TUint16    u16VinVal;                   //!< Voltage Input Value
        } LEou;
        #endif // !COMPILER_SWITCH_FAM_TTC20XX

        //! Pin Union (NOTE: 'L' stand for Layer of the Union)
        typedef union
        {
            // Inputs
            LDin    lDin;                           //!< Digital input layer
            LVin    lVin;                           //!< Voltage input layer
            LRes    lRes;                           //!< Resister input layer
            LCin    lCin;                           //!< Current input layer
            LFin    lFin;                           //!< Frequenzy input layer
            LCnt    lCnt;                           //!< Count input layer
            LPul    lPul;                           //!< Pull input layer
            LXInc   lXInc;                          //!< Extended Increment input layer
            LXCpx   lXCpx;                          //!< Extended Complexe input layer
            // Outputs                              //!<
            LPwm    lPwm;                           //!< PWM output layer
            LDou    lDou;                           //!< Digital output layer
            LLed    lLed;                           //!< LED output layer
            LPvg    lPvg;                           //!< PVG output layer
            LVou    lVou;                           //!< Voltage output layer
            #ifndef COMPILER_SWITCH_FAM_TTC20XX
            LEou    lEou;                           //!< Emergency shutOff output
            #endif // !COMPILER_SWITCH_FAM_TTC20XX
        } UPinLast;

        //! STB Pin (K15/Wake-Up)
        typedef struct
        {
            TUint16     u16Timestamp;               //!< Timestamp
            TBoolean    boUpdate;                   //!< Update flag
            TBoolean    boFresh;                    //!< Fresh flag
            EPinStatus  eSta;                       //!< Pin status

            TBoolean    boDin;                      //!< Digital input value
            TUint16     u16Vin;                     //!< Voltage input value
            TBoolean    boStartUp;                  //!< State of pin during start-up
        } LSysStb;

        //! Safety Switch
        typedef struct
        {
            TUint16     u16Timestamp;               //!< Timestamp
            TBoolean    boUpdate;                   //!< Update flag
            TBoolean    boFresh;                    //!< Fresh flag
            EPinStatus  eSta;                       //!< Pin status

            TBoolean    boDou;                      //!< Digital output value
            TBoolean    boDin;                      //!< Digital input value
        } LSysSsw;

        //! Sensor supply
        typedef struct
        {
            TUint16     u16Timestamp;               //!< Timestamp
            TBoolean    boUpdate;                   //!< Update flag
            TBoolean    boFresh;                    //!< Fresh flag
            EPinStatus  eSta;                       //!< Pin status

            TBoolean    boDou;                      //!< Digital output value
            #ifdef COMPILER_SWITCH_SSP_VAR
            TUint16     u16Vou;                     //!< Voltage output value (only for variable supply)
            #endif // COMPILER_SWITCH_SSP_VAR
            TUint16     u16Vin;                     //!< Voltage input value
        } LSysSsp;

        //! Battery voltage
        typedef struct
        {
            TUint16     u16Timestamp;               //!< Timestamp
            TBoolean    boUpdate;                   //!< Update flag
            TBoolean    boFresh;                    //!< Fresh flag
            EPinStatus  eSta;                       //!< Pin status

            TUint16     u16Vin;                     //!< Voltage input value
        } LSysBat;

        //! Temperature
        typedef struct
        {
            TUint16     u16Timestamp;               //!< Timestamp
            TBoolean    boUpdate;                   //!< Update flag
            TBoolean    boFresh;                    //!< Fresh flag
            EPinStatus  eSta;                       //!< Pin status

            TUint16     u16Temperature;             //!< Temperature value Kelvin
        } LSysTemp;

        //! System pin union
        typedef union
        {
            LSysStb     lStb;                       //!< STB Pin (K15/Wake-Up) Layer
            LSysSsw     lSsw;                       //!< Safety Switch Layer
            LSysSsp     lSsp;                       //!< Sensor Supply Layer
            LSysBat     lBat;                       //!< Battery Voltage Layer
            LSysTemp    lTemp;                      //!< Temperature Layer
        } USysPinLast;

        #define SYS_UPD_TEMP        0x01            //!< Update mask bit for forcing temperature
        #define SYS_UPD_BAT         0x02            //!< Update mask bit for forcing battery voltage
        #define SYS_UPD_K15         0x04            //!< Update mask bit for forcing k15 status
        #define SYS_UPD_SAFE        0x08            //!< Update mask bit for forcing safestate
        #define SYS_UPD_SEN0        0x10            //!< Update mask bit for forcing sensory supply 0
        #define SYS_UPD_SEN1        0x20            //!< Update mask bit for forcing sensory supply 1
        #define SYS_UPD_SEN2        0x40            //!< Update mask bit for forcing sensory supply 2
        #define SYS_UPD_POWSTAGE    0x80            //!< Update mask bit for forcing power stage enable[d]

#ifdef COMPILER_SWITCH_FAM_TTC27XX
        #define SYS_UPD_SEN3        0x100           //!< Update mask bit for forcing sensory supply 3
        #define SYS_UPD_SEN4        0x200           //!< Update mask bit for forcing sensory supply 4
#endif // COMPILER_SWITCH_FAM_TTC27XX

    #endif // defined(COMPILER_SWITCH_CORE_BUILD) || defined(COMPILER_SWITCH_PTC_BUILD)

 #endif // COMPILER_SWITCH_PLATFORM_TTC2XXX

#endif //__ITFBOARDPINAPITTC2XXX__
