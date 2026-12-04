/**
 * @file ${file_name}
 * @brief Test suites for function !!!ToDelete!!!${file_base}
 * @author HYDAC/FR
 * @date ${d:date('dd.MM.yyyy')}
 * @copyright All rights reserved by HYDAC International.
 */

/* INCLUDES ======================================================================================== */
#include <${file_base}.h>

#ifdef COMPILER_SWITCH_TAR_PC
#include <stdlib.h>
#include <string.h>

/* LOCAL PROTOTYPES DECLARATIONS =================================================================== */

/* GLOBAL VARIABLES DECLARATIONS =================================================================== */

/* LOCAL VARIABLES DEFINITIONS ===================================================================== */
T!!!ToDelete!!!${file_base} t!!!ToDelete!!!${file_base};								// [-] - instance of !!!ToDelete!!!${file_base}

/* SOURCE CODE ===================================================================================== */

/*
 * When extending Create/Init signatures for MATCH blocks, adapt all calls below
 * and add tests for invalid arguments. Application parameters in tPar are
 * connected and validated in the cyclic tests, independently of these arguments.
 */

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Create - error null pointer
 * @note Do function call in eAppStartUp
 */
TVoid vTest_!!!ToDelete!!!${file_base}Create_ErrorNullPointer( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Create( NULL, "!!!ToDelete!!!${file_base} instance" );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boCreateDone, FALSE);
	CU_ASSERT_STRING_EQUAL(t!!!ToDelete!!!${file_base}.tPrp.achName, "");
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Create - error null name
 * @note Do function call in eAppStartUp
 */
TVoid vTest_!!!ToDelete!!!${file_base}Create_ErrorNullName( TVoid )
{
	// Use an independent, zero-initialized instance
	static T!!!ToDelete!!!${file_base} tInstance;
	ERetVal eRetVal;

	// Call the function with a valid instance and a null name
	eRetVal = e!!!ToDelete!!!${file_base}Create( &tInstance, NULL );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
	CU_ASSERT_EQUAL(tInstance.tVar.boCreateDone, FALSE);
	CU_ASSERT_STRING_EQUAL(tInstance.tPrp.achName, "");
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Create - error name too long
 * @note Do function call in eAppStartUp
 */
TVoid vTest_!!!ToDelete!!!${file_base}Create_ErrorNameTooLong( TVoid )
{
	// Use the actual instance name capacity, independently of the test file name
	static T!!!ToDelete!!!${file_base} tInstance;
	TChar achName[sizeof(tInstance.tPrp.achName) + 1U];
	ERetVal eRetVal;

	// Build a terminated string that cannot fit in the instance name buffer
	memset(achName, 'x', sizeof(achName));
	achName[sizeof(achName) - 1U] = '\0';
	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Create( &tInstance, achName );
	// Check the result: a truncated name must not complete creation
	CU_ASSERT_EQUAL(eRetVal, R_PARAMETER);
	CU_ASSERT_EQUAL(tInstance.tVar.boCreateDone, FALSE);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Create - OK
 * @note Do function call in eAppStartUp
 */
TVoid vTest_!!!ToDelete!!!${file_base}Create_OK( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Seed the flags to check that Create initializes them
	t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled = TRUE;
	t!!!ToDelete!!!${file_base}.tVar.boParValid = TRUE;
	t!!!ToDelete!!!${file_base}.tVar.boFirstCycleFinished = TRUE;

	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Create( &t!!!ToDelete!!!${file_base}, "!!!ToDelete!!!${file_base} instance" );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_OKAY);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boCreateDone, TRUE);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled, FALSE);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boParValid, FALSE);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boFirstCycleFinished, FALSE);
	CU_ASSERT_STRING_EQUAL(t!!!ToDelete!!!${file_base}.tPrp.achName, "!!!ToDelete!!!${file_base} instance");
}

/**
 * @brief Optional test for rejection of Create outside the startup phase.
 * @todo Activate only if an explicit phase check is specified and implemented.
 * @note Do function call in eAppInit
 */
TVoid vTest_!!!ToDelete!!!${file_base}Create_IncorrectPhase( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Create( &t!!!ToDelete!!!${file_base}, "!!!ToDelete!!!${file_base} instance" );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_DEFAULT);
	CU_ASSERT_STRING_EQUAL(t!!!ToDelete!!!${file_base}.tPrp.achName, "!!!ToDelete!!!${file_base} instance");
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Init - error null pointer
 * @note Do function call in eAppInit
 */
TVoid vTest_!!!ToDelete!!!${file_base}Init_ErrorNullPointer( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Init( NULL );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled, FALSE);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Init - create not done
 * @note Do function call in eAppInit
 */
TVoid vTest_!!!ToDelete!!!${file_base}Init_CreateNotDone( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Reset the flag
	t!!!ToDelete!!!${file_base}.tVar.boCreateDone = FALSE;
	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Init( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_CONFIG);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled, FALSE);
	// Restore the flag
	t!!!ToDelete!!!${file_base}.tVar.boCreateDone = TRUE;
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base}Init - OK
 * @note Do function call in eAppInit
 */
TVoid vTest_!!!ToDelete!!!${file_base}Init_OK( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	/*
	 * Supply additional MATCH Init arguments in the call below, when required.
	 * Init must preserve application parameters in tPar and output connections.
	 */
	// Call the function
	eRetVal = e!!!ToDelete!!!${file_base}Init( &t!!!ToDelete!!!${file_base} );
	// Check return value
	CU_ASSERT_EQUAL(eRetVal, R_OKAY);
	// Check the result
	// CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tInp..., ...);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boParValid, TRUE);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled, TRUE);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boFirstCycleFinished, FALSE);
	// CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar..., ...);

}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - error null pointer
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_ErrorNullPointer( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( NULL );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - create not done
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_CreateNotDone( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Reset the flag
	t!!!ToDelete!!!${file_base}.tVar.boCreateDone = FALSE;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_CONFIG);
	// Restore the flag
	t!!!ToDelete!!!${file_base}.tVar.boCreateDone = TRUE;
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - initialization not done
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_InitNotDone( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Reset the flag
	t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled = FALSE;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NOT_INITIALIZED);
	// Restore the flag
	t!!!ToDelete!!!${file_base}.tVar.boInitFctCalled = TRUE;
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - error flag parameters valid
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_ErrorFlagParValid( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Reset the flag
	t!!!ToDelete!!!${file_base}.tVar.boParValid = FALSE;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_PARAMETER);
	// Restore the flag
	t!!!ToDelete!!!${file_base}.tVar.boParValid = TRUE;
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - error null pointer output 1
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_ErrorNullPointerOutput1( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Set outputs pointers
	// t!!!ToDelete!!!${file_base}.tOut... = NULL;
	// t!!!ToDelete!!!${file_base}.tOut... = &gDb_tRam...;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - error null pointer output 2
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_ErrorNullPointerOutput2( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Set outputs pointers
	// t!!!ToDelete!!!${file_base}.tOut... = &gDb_tRam...;
	// t!!!ToDelete!!!${file_base}.tOut... = NULL;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_NULL_POINTER);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - first cycle
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_FirstCycle( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Set properties
	t!!!ToDelete!!!${file_base}.tPrp.boAvailable = TRUE;
	// Set parameters
	// t!!!ToDelete!!!${file_base}.tPar... = gDb_tNvParam...;
	// Set outputs pointers
	// t!!!ToDelete!!!${file_base}.tOut... = &gDb_tRam...;
	// Set inputs
	// t!!!ToDelete!!!${file_base}.tInp... = ...;
	// Set output values according to the application policy
	// gDb_tRam... = ...;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_OKAY);
	CU_ASSERT_EQUAL(t!!!ToDelete!!!${file_base}.tVar.boFirstCycleFinished, TRUE);
	// CU_ASSERT_EQUAL(gDb_tRam..., ...);
}

/**
 * @brief Test for function e!!!ToDelete!!!${file_base} - function not available
 * @note Do function call in eAppRun
 */
TVoid vTest_!!!ToDelete!!!${file_base}_FunctionNotAvailable( TVoid )
{
	// Declare local variables
	ERetVal eRetVal;							// [-] - return value

	// Set properties
	t!!!ToDelete!!!${file_base}.tPrp.boAvailable = FALSE;
	// Set inputs
	// t!!!ToDelete!!!${file_base}.tInp... = ...;
	// Set output values according to the application policy
	// gDb_tRam... = ...;
	// Call function
	eRetVal = e!!!ToDelete!!!${file_base}( &t!!!ToDelete!!!${file_base} );
	// Check the result
	CU_ASSERT_EQUAL(eRetVal, R_OKAY);
	// CU_ASSERT_EQUAL(gDb_tRam..., ...);
}

/**
 * @details Create one CUnit suite for each application phase and register
 *          the corresponding tests. Reject existing suite handles before
 *          registration.
 */
TVoid vTestMngt_AddSuites_!!!ToDelete!!!${file_base}( CU_pSuite* pTestSuite_AppStartUp, CU_pSuite* pTestSuite_AppInit, CU_pSuite* pTestSuite_AppRun )
{
	// If suites already created
	if ( *pTestSuite_AppStartUp != NULL || *pTestSuite_AppInit != NULL || *pTestSuite_AppRun != NULL )
	{
		// Display an error message
		vPrint("Error test suite already created. Missing increment in vTestMngt_AddSuites ?");
		// Stop the application
		exit(0);
	} // Else do nothing

	// Creates test suite for phase AppStartUp
	*pTestSuite_AppStartUp = CU_add_suite("TestSuite_AppStartUp_!!!ToDelete!!!${file_base}", NULL, NULL);
	// Add tests to the suite
	CU_ADD_TEST(*pTestSuite_AppStartUp, vTest_!!!ToDelete!!!${file_base}Create_ErrorNullPointer);
	CU_ADD_TEST(*pTestSuite_AppStartUp, vTest_!!!ToDelete!!!${file_base}Create_ErrorNullName);
	CU_ADD_TEST(*pTestSuite_AppStartUp, vTest_!!!ToDelete!!!${file_base}Create_ErrorNameTooLong);
	CU_ADD_TEST(*pTestSuite_AppStartUp, vTest_!!!ToDelete!!!${file_base}Create_OK);

	// Creates test suite for phase AppInit
	*pTestSuite_AppInit = CU_add_suite("TestSuite_AppInit_!!!ToDelete!!!${file_base}", NULL, NULL);
	// Add tests to the suite
	// Optional: enable only if an explicit phase check is specified and implemented.
	// CU_ADD_TEST(*pTestSuite_AppInit, vTest_!!!ToDelete!!!${file_base}Create_IncorrectPhase);
	CU_ADD_TEST(*pTestSuite_AppInit, vTest_!!!ToDelete!!!${file_base}Init_ErrorNullPointer);
	CU_ADD_TEST(*pTestSuite_AppInit, vTest_!!!ToDelete!!!${file_base}Init_CreateNotDone);
	CU_ADD_TEST(*pTestSuite_AppInit, vTest_!!!ToDelete!!!${file_base}Init_OK);

	// Creates test suite for phase AppRun
	*pTestSuite_AppRun = CU_add_suite("TestSuite_AppRun_!!!ToDelete!!!${file_base}", NULL, NULL);
	// Add tests to the suite
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_ErrorNullPointer);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_CreateNotDone);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_InitNotDone);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_ErrorFlagParValid);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_ErrorNullPointerOutput1);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_ErrorNullPointerOutput2);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_FirstCycle);
	CU_ADD_TEST(*pTestSuite_AppRun, vTest_!!!ToDelete!!!${file_base}_FunctionNotAvailable);
}

#endif /* COMPILER_SWITCH_TAR_PC */
