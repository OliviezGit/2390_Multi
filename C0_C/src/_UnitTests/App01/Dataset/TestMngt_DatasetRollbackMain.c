/**
 * @file TestMngt_DatasetRollbackMain.c
 * @brief Run one CUnit AppRun case per process to reset the owner RAM between scenarios.
 */

#include "TestMngt_DatasetRollback.h"

#if defined(COMPILER_SWITCH_TAR_PC) && defined(TTC2390_DATASET_ROLLBACK_TESTS)
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        return EXIT_FAILURE;
    }
    if (CU_initialize_registry() != CUE_SUCCESS)
    {
        return EXIT_FAILURE;
    }

    CU_pSuite pSuite = CU_add_suite("TestSuite_AppRun_DatasetRollback", NULL, NULL);
    int status = EXIT_FAILURE;
    if ((pSuite != NULL) && (eTestMngtAddDatasetRollback(pSuite) == CUE_SUCCESS))
    {
        CU_pTest pTest = CU_get_test_by_name(argv[1], pSuite);
        if (pTest != NULL)
        {
            CU_basic_set_mode(CU_BRM_NORMAL);
            if ((CU_basic_run_test(pSuite, pTest) == CUE_SUCCESS)
                && (CU_get_number_of_tests_run() == 1U)
                && (CU_get_number_of_failures() == 0U))
            {
                status = EXIT_SUCCESS;
            }
        }
        else
        {
            fprintf(stderr, "Cas CUnit inconnu : %s\n", argv[1]);
        }
    }

    CU_cleanup_registry();
    return status;
}
#endif /* COMPILER_SWITCH_TAR_PC && TTC2390_DATASET_ROLLBACK_TESTS */
