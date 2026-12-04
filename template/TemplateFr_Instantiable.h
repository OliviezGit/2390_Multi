//************************************************************************************************
//! @file     ${file_name}
//! @brief    Interface of the ${file_base} module.
//!
//! @details  Instance structures and creation, initialization and cyclic interfaces.
//!
//! @author   ARQUUS/OBA
//! @date     ${d:date('dd.MM.yyyy')}
//! @version  1.0.0
//!
//! @par Change log
//! - ${d:date('dd.MM.yyyy')} Initial creation.
//************************************************************************************************

#ifndef ${include_guard_symbol}
#define ${include_guard_symbol}

	/* STANDARD INCLUDES =========================================================== */
	#include <ItfTypes.h>
	#include <App_LibTab.h>

	/* MODULE INCLUDES ============================================================= */

	/* MODULE DEFINES ============================================================== */
	#define MAX_NAME_SIZE_${file_base}		50		//!< [-] - maximum number of characters of the name of an object instance

	/* MODULE ENUMS ================================================================ */

	/* MODULE STRUCTURES =========================================================== */

	//! ${file_base} properties
	typedef struct
	{
		TBoolean boAvailable;						//!< [-] - enable the function
		TChar achName[MAX_NAME_SIZE_${file_base}];	//!< [-] - name of the instance
	} T${file_base}Prp;

	//! ${file_base} inputs
	typedef struct
	{

	} T${file_base}Inp;

	//! ${file_base} internal variables
	typedef struct
	{
		// general
		TBoolean boCreateDone;						//!< [-] - the create function has been called and executed successfully
		TBoolean boParValid;						//!< [-] - initialization arguments are valid; tPar is checked cyclically
		TBoolean boInitFctCalled;					//!< [-] - the initialization function has been called and executed successfully
		TBoolean boFirstCycleFinished;				//!< [-] - first call of the function was done
		// app

	} T${file_base}Var;

	//! ${file_base} elements (instances of blocks, signals...)
	typedef struct
	{

	} T${file_base}Ele;

	//! ${file_base} application parameters, connected cyclically by XfsControl
	typedef struct
	{

	} T${file_base}Par;

	//! ${file_base} outputs
	typedef struct
	{

	} T${file_base}Out;

	//! ${file_base} global structure
	typedef struct
	{
		T${file_base}Prp tPrp;								//!< [STU] - Properties Structure
		T${file_base}Inp tInp;								//!< [STU] - Input Structure
		T${file_base}Var tVar;								//!< [STU] - Internal variables Structure
		T${file_base}Ele tEle;								//!< [STU] - Internal element Structure
		T${file_base}Par tPar;								//!< [STU] - Parameter
		T${file_base}Out tOut;								//!< [STU] - Output Structure
	} T${file_base};

	/* MODULE FUNCTIONS DECLARATIONS =============================================== */

	//--------------------------------------------------------------------------------------------------
	//! @brief Create an instance of the ${file_base} module.
	//!
	//! @details Store the instance name, initialize lifecycle flags and create
	//!          the required MATCH blocks.
	//!
	//! @pre Blocks, list parameters and additional settings are configured in PDT.
	//!
	//! @param[in,out] pct${file_base} Instance to create.
	//! @param[in] cpchName Instance name; must not be NULL.
	//!
	//! @retval R_OKAY         Creation completed successfully.
	//! @retval R_NULL_POINTER Instance or name is NULL.
	//! @retval R_PARAMETER    Instance name does not fit in the name buffer.
	//!
	//! @note Call during eAppStartUp.
	//! @note Add typed Create arguments as required by MATCH blocks;
	//!       keep these arguments separate from application parameters in tPar.
	//! @warning Call only once.
	//!
	//! @testsuite		${file_base}
	//! @testcase		NO
	//! @teststep		1
	//! @testpathes		0
	//! @testid			${file_base}_01
	//! @testrev		-
	//! @testhistory	-
	//--------------------------------------------------------------------------------------------------
	extern ERetVal e${file_base}Create( T${file_base} * const pct${file_base}, const TChar* cpchName );

	//--------------------------------------------------------------------------------------------------
	//! @brief Initialize an instance of the ${file_base} module.
	//!
	//! @details Initialize inputs, internal state and MATCH blocks.
	//!          Preserve application parameters in tPar and output connections.
	//!
	//! @pre Instance creation completed successfully.
	//!
	//! @param[in,out] pct${file_base} Instance to initialize.
	//!
	//! @retval R_OKAY         Initialization completed successfully.
	//! @retval R_NULL_POINTER Instance is NULL.
	//! @retval R_CONFIG       Instance has not been created.
	//! @retval R_PARAMETER    An additional initialization argument is invalid.
	//!
	//! @note Call during eAppInit.
	//! @note Add typed Init arguments as required by MATCH blocks;
	//!       keep these arguments separate from application parameters in tPar.
	//! @note Application parameters in tPar are checked during cyclic execution.
	//! @warning Call only once.
	//!
	//! @testsuite		${file_base}
	//! @testcase		NO
	//! @teststep		1
	//! @testpathes		0
	//! @testid			${file_base}_02
	//! @testrev		-
	//! @testhistory	-
	//--------------------------------------------------------------------------------------------------
	extern ERetVal e${file_base}Init( T${file_base} * const pct${file_base} );

	//--------------------------------------------------------------------------------------------------
	//! @brief Execute one processing cycle of the ${file_base} module.
	//!
	//! @details Check the instance lifecycle, output connections and application
	//!          parameters before executing the module processing.
	//!
	//! @pre Instance creation and initialization completed successfully.
	//! @pre XfsControl supplies current inputs, tPar and output connections.
	//!
	//! @param[in,out] pct${file_base} Instance to execute.
	//!
	//! @retval R_OKAY           Processing cycle completed without error.
	//! @retval R_NULL_POINTER   Instance or a required output pointer is NULL.
	//! @retval R_CONFIG         Instance has not been created.
	//! @retval R_NOT_INITIALIZED Instance has not been initialized.
	//! @retval R_PARAMETER      Initialization validity flag or application parameters are invalid.
	//!
	//! @note Call cyclically during vAppRun.
	//! @note The application defines the behavior when disabled or in degraded mode.
	//!
	//! @testsuite		${file_base}
	//! @testcase		NO
	//! @teststep		1
	//! @testpathes		0
	//! @testid			${file_base}_03
	//! @testrev		-
	//! @testhistory	-
	//--------------------------------------------------------------------------------------------------
	extern ERetVal e${file_base}( T${file_base} * const pct${file_base} );

#endif /* ${include_guard_symbol} */
