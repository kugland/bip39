#include "../src/bip39.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <CUnit/Basic.h>
#include <sodium.h>

#define TEST_BIP39(bits, lang, ...)                                    \
    {                                                                  \
        const char *expect[] = { __VA_ARGS__, NULL };                  \
        uint8_t entropy[bits / 8];                                     \
        for (unsigned i = 0; i < sizeof(entropy); i++) entropy[i] = i; \
        const char **phrase = bip39_phrase(bits, lang, entropy);       \
        CU_ASSERT_PTR_NOT_NULL(phrase);                                \
        if (phrase != NULL) {                                          \
            unsigned i;                                                \
            for (i = 0; expect[i] != NULL && phrase[i] != NULL; i++)   \
                CU_ASSERT_STRING_EQUAL(phrase[i], expect[i]);          \
            /* Both must end at the same index (same length) */        \
            CU_ASSERT_PTR_NULL(expect[i]);                             \
            CU_ASSERT_PTR_NULL(phrase[i]);                             \
            sodium_free(phrase);                                       \
        }                                                              \
    }

#define TEST_BIP39_INVALID(bits, lang)                         \
    {                                                          \
        uint8_t entropy[64] = { 0 };                           \
        errno = 0;                                             \
        CU_ASSERT_PTR_NULL(bip39_phrase(bits, lang, entropy)); \
        CU_ASSERT_EQUAL(errno, EINVAL);                        \
    }

/* Entropy 00 01 02 ... (not official vectors; they cover the 160- and
   224-bit sizes and were cross-checked against python-mnemonic) */
void
test__bip39(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    /* Invalid entropy sizes and unknown languages are rejected */
    TEST_BIP39_INVALID(0, "en");
    TEST_BIP39_INVALID(96, "en");
    TEST_BIP39_INVALID(127, "en");
    TEST_BIP39_INVALID(129, "en");
    TEST_BIP39_INVALID(136, "en");
    TEST_BIP39_INVALID(288, "en");
    TEST_BIP39_INVALID(512, "en");
    TEST_BIP39_INVALID(128, "xx");
    TEST_BIP39_INVALID(128, "");

    TEST_BIP39(128, "en", "abandon", "amount", "liar", "amount", "expire",
               "adjust", "cage", "candy", "arch", "gather", "drum", "buyer");
    TEST_BIP39(160, "en", "abandon", "amount", "liar", "amount", "expire",
               "adjust", "cage", "candy", "arch", "gather", "drum", "bullet",
               "absurd", "math", "exhibit");
    TEST_BIP39(192, "en", "abandon", "amount", "liar", "amount", "expire",
               "adjust", "cage", "candy", "arch", "gather", "drum", "bullet",
               "absurd", "math", "era", "live", "bid", "rib");
    TEST_BIP39(224, "en", "abandon", "amount", "liar", "amount", "expire",
               "adjust", "cage", "candy", "arch", "gather", "drum", "bullet",
               "absurd", "math", "era", "live", "bid", "rhythm", "alien",
               "crouch", "saddle");
    TEST_BIP39(256, "en", "abandon", "amount", "liar", "amount", "expire",
               "adjust", "cage", "candy", "arch", "gather", "drum", "bullet",
               "absurd", "math", "era", "live", "bid", "rhythm", "alien",
               "crouch", "range", "attend", "journey", "unaware");
    TEST_BIP39(128, "pt", "abacate", "afivelar", "inativo", "afivelar",
               "donzela", "achatar", "barulho", "beber", "albergue", "exalar",
               "cuidado", "banir");
    TEST_BIP39(160, "pt", "abacate", "afivelar", "inativo", "afivelar",
               "donzela", "achatar", "barulho", "beber", "albergue", "exalar",
               "cuidado", "baioneta", "abotoar", "joia", "divulgar");
    TEST_BIP39(192, "pt", "abacate", "afivelar", "inativo", "afivelar",
               "donzela", "achatar", "barulho", "beber", "albergue", "exalar",
               "cuidado", "baioneta", "abotoar", "joia", "dever", "informal",
               "argola", "penhasco");
    TEST_BIP39(224, "pt", "abacate", "afivelar", "inativo", "afivelar",
               "donzela", "achatar", "barulho", "beber", "albergue", "exalar",
               "cuidado", "baioneta", "abotoar", "joia", "dever", "informal",
               "argola", "peneira", "aditivo", "celebrar", "pivete");
    TEST_BIP39(256, "pt", "abacate", "afivelar", "inativo", "afivelar",
               "donzela", "achatar", "barulho", "beber", "albergue", "exalar",
               "cuidado", "baioneta", "abotoar", "joia", "dever", "informal",
               "argola", "peneira", "aditivo", "celebrar", "ouvido", "amarelo",
               "gritaria", "toalha");
}
