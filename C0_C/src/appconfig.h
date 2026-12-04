//**************************************************************************************************
/*!
@file       appconfig.h
@brief      MATCH Application config file (only for ' COMPILER_SWITCHES')
@see        open
@created    21.05.2019  HYDAC/NJP
*/
//**************************************************************************************************

    #include <autoconfig.h>

    #ifdef COMPILER_SWITCH_ENV_CEN

    #endif

    #ifdef COMPILER_SWITCH_OEM_TTC
       #define COMPILER_VERIFICATION_FRAMEWORK          //!< Compile the framework
    #endif

	#ifdef COMPILER_SWITCH_TAR_PC
	//#define CUNIT_TEST
	//#define SCRIPT_TEST
	#endif

    // #define cplusplus
    //   --cpp_default


