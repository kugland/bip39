#include "bip39.h"
#include "bits.h"
#include "input.h"
#include "opts.h"
#include "print.h"
#include "wordlist.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <CUnit/Basic.h>

#define ADD_TEST(name)                                    \
    if (CU_add_test(pSuite, #name, test__##name) == NULL) \
        goto finish;

int
main(void)
{
    CU_pSuite pSuite = NULL;
    unsigned int failures = 0;
    CU_ErrorCode err = CUE_SUCCESS;

    /* initialize the CUnit test registry */
    if (CUE_SUCCESS != CU_initialize_registry())
        return CU_get_error();

    /* add a suite to the registry */
    pSuite = CU_add_suite("bip39", NULL, NULL);
    if (NULL == pSuite)
        goto finish;

    /* Add the tests to the suite */
    ADD_TEST(opts);
    ADD_TEST(opts_check);
    ADD_TEST(bits);
    ADD_TEST(wordlist);
    ADD_TEST(bip39);
    ADD_TEST(bip39_vectors);
    ADD_TEST(bip39_check_vectors);
    ADD_TEST(bip39_check_separators);
    ADD_TEST(bip39_check_auto);
    ADD_TEST(bip39_check_errors);
    ADD_TEST(input_typing);
    ADD_TEST(input_editing);
    ADD_TEST(input_finish);
    ADD_TEST(input_overflow);
    ADD_TEST(input_wrap);
    ADD_TEST(input_paste);
    ADD_TEST(print);

    /* Run all tests using the CUnit Basic interface */
    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    failures = CU_get_number_of_failures();

finish:
    err = CU_get_error();
    CU_cleanup_registry();
    return failures > 0 ? 1 : (int)err;
}
