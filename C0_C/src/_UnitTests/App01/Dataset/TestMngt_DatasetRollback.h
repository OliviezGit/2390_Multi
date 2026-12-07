//**************************************************************************************************
//! @file TestMngt_DatasetRollback.h
//! @brief Registration of the AppRun CUnit rollback cases for both Dataset owners.
//**************************************************************************************************

#ifndef TESTMNGT_DATASET_ROLLBACK_H
#define TESTMNGT_DATASET_ROLLBACK_H

#include <ItfTypes.h>

#if defined(COMPILER_SWITCH_TAR_PC) && defined(TTC2390_DATASET_ROLLBACK_TESTS)
#include <CUnit_Basic.h>

//! @brief Register the rollback cases in the current AppRun suite.
//! @param[in,out] pSuite Valid CUnit suite in the current registry.
//! @return CUE_SUCCESS or the native registration error.
extern CU_ErrorCode eTestMngtAddDatasetRollback(CU_pSuite pSuite);
#endif

#endif /* TESTMNGT_DATASET_ROLLBACK_H */
