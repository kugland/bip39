#include "../src/bip39.h"
#include "../src/wordlist.h"
#include "vectors.h"

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <CUnit/Basic.h>
#include <sodium.h>
#include <utf8proc.h>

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
static void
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

static unsigned
hex_nibble(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    CU_FAIL_FATAL("invalid hex digit in test vector");
    return 0;
}

/* Official BIP-0039 test vectors (see vectors.h) */
static void
test__bip39_vectors(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    for (size_t v = 0; v < sizeof(bip39_vectors) / sizeof(bip39_vectors[0]);
         v++) {
        const char *hex = bip39_vectors[v].entropy;
        const size_t ent_bytes = strlen(hex) / 2;
        uint8_t entropy[32];
        CU_ASSERT_FATAL(ent_bytes <= sizeof(entropy));
        for (size_t i = 0; i < ent_bytes; i++)
            entropy[i]
                = hex_nibble(hex[2 * i]) << 4 | hex_nibble(hex[2 * i + 1]);

        const char **phrase
            = bip39_phrase(ent_bytes * 8, bip39_vectors[v].lang, entropy);
        CU_ASSERT_PTR_NOT_NULL(phrase);
        if (phrase == NULL)
            continue;

        /* Join the words with single spaces and compare the whole phrase,
           which also checks the number of words */
        char joined[1024] = "";
        size_t len = 0;
        for (int i = 0; phrase[i] != NULL; i++) {
            const size_t wlen = strlen(phrase[i]);
            CU_ASSERT_FATAL(len + wlen + 2 <= sizeof(joined));
            if (i > 0)
                joined[len++] = ' ';
            memcpy(joined + len, phrase[i], wlen);
            len += wlen;
        }
        joined[len] = '\0';
        CU_ASSERT_STRING_EQUAL(joined, bip39_vectors[v].phrase);

        sodium_free(phrase);
    }
}

#define ABOUT_12                                                       \
    "abandon abandon abandon abandon abandon abandon abandon abandon " \
    "abandon abandon abandon about"

/* Run bip39_check() on a NUL-terminated string. The call itself must
   succeed. The result starts out invalid, so no test passes by accident. */
static bip39_check_result_t
check_str(const char *s, const char *lang)
{
    bip39_check_result_t r;
    memset(&r, 0xff, sizeof(r));
    CU_ASSERT_EQUAL_FATAL(bip39_check(s, strlen(s), lang, &r), 0);
    return r;
}

/* Copy `phrase` into `out`, replacing each ASCII space with `sep` */
static void
replace_spaces(const char *phrase, const char *sep, char *out, size_t size)
{
    const size_t sep_len = strlen(sep);
    size_t len = 0;
    for (const char *p = phrase; *p != '\0'; p++) {
        const char *add = *p == ' ' ? sep : p;
        const size_t n = *p == ' ' ? sep_len : 1;
        CU_ASSERT_FATAL(len + n < size);
        memcpy(out + len, add, n);
        len += n;
    }
    out[len] = '\0';
}

/* The phrase of the first test vector for `lang` */
static const char *
first_vector(const char *lang)
{
    for (size_t v = 0; v < sizeof(bip39_vectors) / sizeof(bip39_vectors[0]);
         v++)
        if (strcmp(bip39_vectors[v].lang, lang) == 0)
            return bip39_vectors[v].phrase;
    CU_FAIL_FATAL("no test vector for language");
    return "";
}

/* Every official vector is valid: in its own language, with auto-detection,
   and typed in composed form (NFC), as keyboards and IMEs produce it */
static void
test__bip39_check_vectors(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    size_t composed_differs = 0;
    for (size_t v = 0; v < sizeof(bip39_vectors) / sizeof(bip39_vectors[0]);
         v++) {
        const char *lang = bip39_vectors[v].lang;
        const char *phrase = bip39_vectors[v].phrase;

        bip39_check_result_t r = check_str(phrase, lang);
        CU_ASSERT_EQUAL_FATAL(r.status, BIP39_CHECK_OK);
        CU_ASSERT_STRING_EQUAL(r.lang, lang);

        /* Auto-detection finds the same language, except that a phrase valid
           in both Chinese lists is reported as zh_cn */
        const char *expected = lang;
        if (strcmp(lang, "zh_tw") == 0
            && check_str(phrase, "zh_cn").status == BIP39_CHECK_OK)
            expected = "zh_cn";
        r = check_str(phrase, NULL);
        CU_ASSERT_EQUAL_FATAL(r.status, BIP39_CHECK_OK);
        CU_ASSERT_STRING_EQUAL(r.lang, expected);

        char *nfc = (char *)utf8proc_NFC((const utf8proc_uint8_t *)phrase);
        CU_ASSERT_PTR_NOT_NULL_FATAL(nfc);
        if (strcmp(nfc, phrase) != 0)
            composed_differs++;
        r = check_str(nfc, lang);
        CU_ASSERT_EQUAL(r.status, BIP39_CHECK_OK);
        free(nfc);
    }
    /* Not vacuous: NFC changes the es, fr, ja and ko vectors */
    CU_ASSERT(composed_differs > 0);
}

/* Words may be separated by any Unicode space, tab, CR or LF */
static void
test__bip39_check_separators(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    static const char *const seps[] = {
        "\t",           /* tab */
        "\v",           /* U+000B VERTICAL TAB */
        "\f",           /* U+000C FORM FEED */
        "\xc2\x85",     /* U+0085 NEXT LINE */
        "\xe2\x80\xa8", /* U+2028 LINE SEPARATOR */
        "\xe2\x80\xa9", /* U+2029 PARAGRAPH SEPARATOR */
        "  ",           /* two spaces */
        "\xc2\xa0",     /* U+00A0 NO-BREAK SPACE */
        "\xe1\x9a\x80", /* U+1680 OGHAM SPACE MARK (unchanged by NFKD) */
        "\xe2\x80\x83", /* U+2003 EM SPACE */
        "\xe2\x80\xaf", /* U+202F NARROW NO-BREAK SPACE */
        "\xe2\x81\x9f", /* U+205F MEDIUM MATHEMATICAL SPACE */
        "\xe3\x80\x80", /* U+3000 IDEOGRAPHIC SPACE */
        " \t\xe3\x80\x80 ",
    };
    char buf[2048];
    bip39_check_result_t r;

    for (size_t i = 0; i < sizeof(seps) / sizeof(seps[0]); i++) {
        replace_spaces(ABOUT_12, seps[i], buf, sizeof(buf));
        r = check_str(buf, "en");
        CU_ASSERT_EQUAL(r.status, BIP39_CHECK_OK);
    }

    /* Leading and trailing separators, and a CR LF line ending */
    r = check_str("  \t" ABOUT_12 " \r\n", "en");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_OK);

    /* Japanese with ASCII spaces (as in vectors.h) and with U+3000 */
    const char *ja = first_vector("ja");
    r = check_str(ja, "ja");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_OK);
    replace_spaces(ja, "\xe3\x80\x80", buf, sizeof(buf));
    r = check_str(buf, "ja");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_OK);
}

/* Auto-detection reports the first language that accepts the phrase */
static void
test__bip39_check_auto(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    bip39_check_result_t r = check_str(ABOUT_12, NULL);
    CU_ASSERT_EQUAL_FATAL(r.status, BIP39_CHECK_OK);
    CU_ASSERT_STRING_EQUAL(r.lang, "en");

    /* The all-zero 128-bit vector is the same in both Chinese lists, and is
       reported as Simplified Chinese */
    r = check_str("的 的 的 的 的 的 的 的 的 的 的 在", NULL);
    CU_ASSERT_EQUAL_FATAL(r.status, BIP39_CHECK_OK);
    CU_ASSERT_STRING_EQUAL(r.lang, "zh_cn");

    /* An explicit language restricts the check to that list */
    r = check_str("的 的 的 的 的 的 的 的 的 的 的 在", "zh_tw");
    CU_ASSERT_EQUAL_FATAL(r.status, BIP39_CHECK_OK);
    CU_ASSERT_STRING_EQUAL(r.lang, "zh_tw");
}

static void
test__bip39_check_errors(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    bip39_check_result_t r;

    /* Wrong number of words; the count is reported */
    r = check_str("", NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_COUNT);
    CU_ASSERT_EQUAL(r.position, 0);
    r = check_str(" \t\xe3\x80\x80 ", NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_COUNT);
    CU_ASSERT_EQUAL(r.position, 0);
    r = check_str(
        "abandon abandon abandon abandon abandon abandon abandon "
        "abandon abandon abandon about",
        NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_COUNT);
    CU_ASSERT_EQUAL(r.position, 11);
    r = check_str(ABOUT_12 " about", NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_COUNT);
    CU_ASSERT_EQUAL(r.position, 13);
    r = check_str(ABOUT_12 " " ABOUT_12 " about", NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_COUNT);
    CU_ASSERT_EQUAL(r.position, 25);

    /* A word not in the wordlist; its 1-based position is reported */
    r = check_str(
        "abandon abandon abandon abandon abandon abandon zzzz "
        "abandon abandon abandon abandon about",
        "en");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_UNKNOWN_WORD);
    CU_ASSERT_EQUAL(r.position, 7);
    r = check_str(
        "abandon abandon abandon abandon abandon abandon zzzz "
        "abandon abandon abandon abandon about",
        NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_UNKNOWN_WORD);
    CU_ASSERT_EQUAL(r.position, 7);

    /* Auto-detection picks the language matching the most words, so a typo
       in word 1 is still reported at 1 (English matches 11 words; French,
       which also has "abandon", matches 10) */
    r = check_str(
        "abandn abandon abandon abandon abandon abandon abandon "
        "abandon abandon abandon abandon about",
        NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_UNKNOWN_WORD);
    CU_ASSERT_EQUAL(r.position, 1);

    /* No case folding */
    r = check_str(
        "ABANDON abandon abandon abandon abandon abandon abandon "
        "abandon abandon abandon abandon about",
        "en");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_UNKNOWN_WORD);
    CU_ASSERT_EQUAL(r.position, 1);

    /* A Japanese phrase is not English */
    r = check_str(first_vector("ja"), "en");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_UNKNOWN_WORD);
    CU_ASSERT_EQUAL(r.position, 1);

    /* All words known, wrong checksum (all-zero entropy needs "about") */
    r = check_str(
        "abandon abandon abandon abandon abandon abandon abandon "
        "abandon abandon abandon abandon abandon",
        "en");
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_CHECKSUM);

    /* A NUL byte is rejected, not treated as the end of the input */
    r = (bip39_check_result_t) { .status = BIP39_CHECK_OK };
    CU_ASSERT_EQUAL(bip39_check(ABOUT_12 "\0garbage",
                                sizeof(ABOUT_12 "\0garbage") - 1, NULL, &r),
                    0);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_UTF8);
    r = (bip39_check_result_t) { .status = BIP39_CHECK_OK };
    CU_ASSERT_EQUAL(
        bip39_check(ABOUT_12 "\0", sizeof(ABOUT_12 "\0") - 1, NULL, &r), 0);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_UTF8);

    /* Invalid UTF-8 */
    r = check_str("abandon \xff", NULL);
    CU_ASSERT_EQUAL(r.status, BIP39_CHECK_BAD_UTF8);

    /* An unknown language is an error, not a result */
    errno = 0;
    CU_ASSERT_EQUAL(bip39_check(ABOUT_12, strlen(ABOUT_12), "xx", &r), -1);
    CU_ASSERT_EQUAL(errno, EINVAL);
}
