//**************************************************************************************************
//! @file ${file_name}
//! @brief Test suites for function !!!ToDelete!!!${file_base}
//! @author HYDAC/FR
//! @date ${d:date('dd.MM.yyyy')}
//! @copyright All rights reserved by HYDAC International.
//**************************************************************************************************

#ifndef ${include_guard_symbol}
#define ${include_guard_symbol}

/* INCLUDES ======================================================================================== */
#include <ItfTypes.h>
#ifdef COMPILER_SWITCH_TAR_PC
#include <CUnit_Basic.h>
#include <!!!ToDelete!!!${file_base}.h>

/* DEFINES ========================================================================================= */

/* ENUMS =========================================================================================== */

/* STRUCTURES ====================================================================================== */

/* GLOBAL VARIABLES DECLARATIONS =================================================================== */

/* FUNCTIONS PROTOTYPES ============================================================================ */

//! @brief Create and register the phase-specific test suites for !!!ToDelete!!!${file_base}.
//!
//! @param[in,out] pTestSuite_AppStartUp Startup suite handle.
//! @param[in,out] pTestSuite_AppInit Initialization suite handle.
//! @param[in,out] pTestSuite_AppRun Cyclic execution suite handle.
//!
//! @pre All pointers refer to valid suite handles initialized to NULL.
//! @note Call only once before executing the phase-specific suites.
extern TVoid vTestMngt_AddSuites_!!!ToDelete!!!${file_base}( CU_pSuite* pTestSuite_AppStartUp, CU_pSuite* pTestSuite_AppInit, CU_pSuite* pTestSuite_AppRun );

#endif /* COMPILER_SWITCH_TAR_PC */

#endif /* ${include_guard_symbol} */
