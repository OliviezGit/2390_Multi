/**
 * @file     ${file_name}
 * @brief    Implementation of the ${file_base} module.
 *
 * @details  Creation, initialization and cyclic processing of module instances.
 *
 * @author   ARQUUS/OBA
 * @date     ${d:date('dd.MM.yyyy')}
 * @version  1.0.0
 *
 * @par Change log
 * - ${d:date('dd.MM.yyyy')} Initial creation.
 */

/* INCLUDES ======================================================================================== */
#include <${file_base}.h>

/* GLOBAL VARIABLE DECLARATIONS ==================================================================== */

/* LOCAL DEFINES =================================================================================== */

/* LOCAL TYPE DECLARATIONS ========================================================================= */

/* LOCAL VARIABLE DEFINITIONS ====================================================================== */

/* LOCAL PROTOTYPES DECLARATIONS =================================================================== */

/* SOURCE CODE ===================================================================================== */

/**
 * @details Reset lifecycle flags before copying the instance name.
 *          Mark creation complete after the MATCH blocks have been created.
 */
ERetVal e${file_base}Create( T${file_base} * const pct${file_base}, const TChar* cpchName )
{
	/*
	 * Initial checks
	 */
	// Check null pointers to the instance and its name
	if ( ( NULL == pct${file_base} ) || ( NULL == cpchName ) )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}Create: null pointer");
		return R_NULL_POINTER;
	}

	/*
	 * Initialize lifecycle flags
	 */
	pct${file_base}->tVar.boCreateDone = FALSE;
	pct${file_base}->tVar.boInitFctCalled = FALSE;
	pct${file_base}->tVar.boParValid = FALSE;
	pct${file_base}->tVar.boFirstCycleFinished = FALSE;

	/*
	 * Check additional Create arguments required by MATCH blocks.
	 * Add argument checks here when extending the Create signature.
	 */

	/*
	 * Instance name
	 */
	// Memorize the name of the instance and reject an incomplete copy
	if ( FALSE == boStringCopy(pct${file_base}->tPrp.achName, cpchName, MAX_NAME_SIZE_${file_base}) )
	{
		vPrint("ERR e${file_base}Create: instance name too long");
		return R_PARAMETER;
	}

	/*
	 * Create the instances of the blocks and signals
	 */

	/*
	 * Create MATCH blocks using the Create arguments.
	 * Check each MATCH function return value.
	 */

	/*
	 * Create done
	 */
	// Set create done flag
	pct${file_base}->tVar.boCreateDone = TRUE;

	return R_OKAY;
}

/**
 * @details Initialize inputs and internal state while preserving tPar and
 *          output connections. Initialize MATCH blocks before marking
 *          initialization complete.
 */
ERetVal e${file_base}Init( T${file_base} * const pct${file_base} )
{
	// Declare return variables when adding MATCH calls.

	/*
	 * Initial checks
	 */
	// Check null pointer to the global structure
	if ( NULL == pct${file_base} )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}Init: null pointer");
		return R_NULL_POINTER;
	}

	// Check flag create done
	if ( FALSE == pct${file_base}->tVar.boCreateDone )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}Init: create not done");
		return R_CONFIG;
	}

	/*
	 * Check initialization arguments
	 */

	/*
	 * Check consistency of additional Init arguments.
	 * Application parameters in tPar are checked cyclically.
	 */
	if ( ... )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}Init: invalid argument, inst %s", pct${file_base}->tPrp.achName );
		return R_PARAMETER;
	}

	/*
	 * Initialize the variables
	 */
	// Set initial value of inputs
	pct${file_base}->tInp...

	// Preserve tPar: application parameters are connected cyclically by XfsControl.

	// Set initial value of internal variables
	pct${file_base}->tVar.boParValid = FALSE;
	pct${file_base}->tVar.boInitFctCalled = FALSE;
	pct${file_base}->tVar.boFirstCycleFinished = FALSE;
	pct${file_base}->tVar...

	/*
	 * Initialize the blocks and signal instances
	 */

	/*
	 * Initialize MATCH blocks using the Init arguments.
	 * Check each MATCH function return value.
	 */

	/*
	 * Init done
	 */
	// Set the flags
	pct${file_base}->tVar.boInitFctCalled = TRUE;
	pct${file_base}->tVar.boParValid = TRUE;

	return R_OKAY;
}

/**
 * @details Check lifecycle flags, output pointers and application parameters
 *          before first-cycle processing and the availability branch.
 */
ERetVal e${file_base}( T${file_base} * const pct${file_base} )
{
	/*
	 * Initial checks global
	 */
	// Check null pointer to the global structure
	if ( NULL == pct${file_base} )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}: null pointer");
		return R_NULL_POINTER;
	}

	// Check flag create done
	if ( FALSE == pct${file_base}->tVar.boCreateDone )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}: create not done");
		return R_CONFIG;
	}

	// Check flag init function called
	if ( FALSE == pct${file_base}->tVar.boInitFctCalled )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}: init not done, inst %s", pct${file_base}->tPrp.achName );
		return R_NOT_INITIALIZED;
	}

	// Check initialization argument validity
	if ( FALSE == pct${file_base}->tVar.boParValid )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}: init param not valid, inst %s", pct${file_base}->tPrp.achName );
		return R_PARAMETER;
	}

	/*
	 * Initial checks application
	 */
	// Check output null pointers
	if ( NULL == pct${file_base}->tOut... )
	{
		// Print an error message and exit the function
		vPrint("ERR e${file_base}: output null pointer, inst %s", pct${file_base}->tPrp.achName );
		return R_NULL_POINTER;
	}

	// Check application parameters supplied through tPar by XfsControl.
	if ( pct${file_base}->tPar... )
	{
		// Print an error message
		vPrint("ERR e${file_base}: inconsistent param, inst %s", pct${file_base}->tPrp.achName );
		// Apply the output behavior defined by the application.
		*pct${file_base}->tOut...
		// Exit the function with an error
		return R_PARAMETER;
	}

	/*
	 * First cycle
	 */
	if ( FALSE == pct${file_base}->tVar.boFirstCycleFinished )
	{
		// Initialize the outputs
		*pct${file_base}->tOut...
	}

	/*
	 * Application
	 */
	// Function available
	if ( TRUE == pct${file_base}->tPrp.boAvailable )
	{

	}
	// Function not available
	else
	{

	}

	/*
	 * End
	 */
	// Set flag first cycle done
	if ( FALSE == pct${file_base}->tVar.boFirstCycleFinished )
	{
		pct${file_base}->tVar.boFirstCycleFinished = TRUE;
	}

	return R_OKAY;
}
