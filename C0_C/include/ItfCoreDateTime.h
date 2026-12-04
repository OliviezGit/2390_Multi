//**************************************************************************************************
/*!
@file       ItfCoreDateTime.h
@brief      Core Date & Time Interface
@date       22.04.2025
@author     HYDAC/BSC
*/
//**************************************************************************************************

#ifndef __ITFCOREDATETIME__
    #define __ITFCOREDATETIME__

    #include <autoconfig.h>

    #include <ItfTypes.h>
    #include <ItfCoreBoard.h>

    #ifdef COMPILER_SWITCH_USR_CHNG_MNGMNT_FEATURE

        //--------------------------------------------------------------------------------------------------
        //! @brief      Init Date & Time
        //!             Should come in as a timestamp like UTC from NTP or equal
        //! @param[in]  u32Timestamp     - UTC or custom
        //! @retval    R_OKAY            - everything fine
        //! @retval    R_BUSY            - a get or set transfer is still ongoing, wait to be complete
        //! @retval    R_PARAMETER       - an invalid parameter has been passed
        //! @retval    R_SUPPORT         - The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreDateTimeInitTsp( TUint32 u32Timestamp );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Init Date & Time
        //!             Should come in as a real DateTime
        //! @param[in] u8Seconds         -  Seconds (0..59)
        //! @param[in] u8Minutes         -  Minutes (0..59)
        //! @param[in] u8Hours           -  Hours (0..23)
        //! @param[in] u8Days            -  Days (1..31)
        //! @param[in] u8Months          -  Months (1..12)
        //! @param[in] u8Years           -  Years (0..99)
        //! @retval    R_OKAY            -  everything fine
        //! @retval    R_BUSY            -  a get or set transfer is still ongoing, wait to be complete
        //! @retval    R_PARAMETER       -  an invalid parameter has been passed
        //! @retval    R_SUPPORT         -  The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreDateTimeInit( TUint8 u8Seconds, TUint8 u8Minutes, TUint8 u8Hours, TUint8 u8Days, TUint8 u8Months, TUint8 u8Years );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Get Years from Timestamp
        //! @param[in]  u32Year      -  full year, like 2023
        //! @retval u8Years      -  Years (0..99)
        //--------------------------------------------------------------------------------------------------
        extern TUint8 u8CoreDateTimeGetYearsFromTsp( TUint32 u32Year );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Get Date Time Now in Seconds
        //! @retval u32DateTimeNowInSeconds - date time now in seconds
        //--------------------------------------------------------------------------------------------------
        extern TUint32 u32CoreDateTimeGetNow( TVoid );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Use Engine Time As Get Date Time Now in Seconds
        //! @param[in] boUseEngineTime - use engine time as date time now in seconds
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreDateTimeUseEngineTime( TBoolean boUseEngineTime );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Sets the date and time of the real time clock
        //! @param[in] u8Seconds         -  Seconds (0..59)
        //! @param[in] u8Minutes         -  Minutes (0..59)
        //! @param[in] u8Hours           -  Hours (0..23)
        //! @param[in] u8Days            -  Days (1..31)
        //! @param[in] u8Months          -  Months (1..12)
        //! @param[in] u8Years           -  Years (0..99)
        //! @retval    R_OKAY            -  everything fine
        //! @retval    R_BUSY            -  a get or set transfer is still ongoing, wait to be complete
        //! @retval    R_PARAMETER       -  Invalid address offset or length
        //! @retval    R_SUPPORT         -  The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreDateTimeSet( TUint8 u8Seconds, TUint8 u8Minutes, TUint8 u8Hours, TUint8 u8Days, TUint8 u8Months, TUint8 u8Years );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Gets the date and time of the real time clock
        //! @param[in/out] pcu8Seconds       -  Seconds (0..59)
        //! @param[in/out] pcu8Minutes       -  Minutes (0..59)
        //! @param[in/out] pcu8Hours         -  Hours (0..23)
        //! @param[in/out] pcu8Days          -  Days (1..31)
        //! @param[in/out] pcu8Months        -  Months (1..12)
        //! @param[in/out] pcu8Years         -  Years (0..99)
        //! @retval        R_OKAY            -  everything fine
        //! @retval        R_BUSY            -  a get or set transfer is still ongoing, wait to be complete
        //! @retval        R_PARAMETER       -  Invalid address offset or length
        //! @retval        R_SUPPORT         -  The RTC module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreDateTimeGet( TUint8* const pcu8Seconds, TUint8* const pcu8Minutes, TUint8* const pcu8Hours, TUint8* const pcu8Days, TUint8* const pcu8Months, TUint8* const pcu8Years );

        //--------------------------------------------------------------------------------------------------
        //! @brief      Formats the date and time timestamp to real date & time
        //! @param[in]     u32Timestamp      -  UTC or custom
        //! @param[in/out] pcu8Seconds       -  Seconds (0..59)
        //! @param[in/out] pcu8Minutes       -  Minutes (0..59)
        //! @param[in/out] pcu8Hours         -  Hours (0..23)
        //! @param[in/out] pcu8Days          -  Days (1..31)
        //! @param[in/out] pcu8Months        -  Months (1..12)
        //! @param[in/out] pcu8Years         -  Years (0..99)
        //--------------------------------------------------------------------------------------------------
        extern TVoid vCoreDateTimeFormatFrmTsp( TUint32 u32Timestamp, TUint8* const pcu8Seconds, TUint8* const pcu8Minutes, TUint8* const pcu8Hours, TUint8* const pcu8Days, TUint8* const pcu8Months, TUint8* const pcu8Years );

        //--------------------------------------------------------------------------------------------------
        //! @brief     Returns the status of the date time operation
        //! @retval    R_OKAY         - everything fine
        //! @retval    R_BUSY         - Driver is busy, last operation is still ongoing
        //! @retval    R_SUPPORT      - The date time module has not been initialized
        //--------------------------------------------------------------------------------------------------
        extern ERetVal eCoreDateTimeGetStatus ( TVoid );

    #endif // COMPILER_SWITCH_USR_CHNG_MNGMNT_FEATURE

#endif //__ITFCOREDATETIME__
