/*

Copyright (c) 2021-2024 André Kugland

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

#ifndef BIP39_BIP39_H
#define BIP39_BIP39_H

#include <stdint.h>
#include <stdlib.h>

/**

    @brief Generate a BIP-0039 mnemonic phrase.

    This function generates a BIP-0039 mnemonic phrase from a given entropy
    value, or generates a new entropy value if none is provided.

    @param ent_bits The number of bits of entropy to use. Must be 128, 160,
                    192, 224, or 256.
    @param lang     The language of the wordlist to use.
    @param ent      A pointer to the entropy value to use, or NULL to generate
                    a new entropy value. If provided, the entropy value must
                    be ent_bits bits long.

    @return A pointer to the generated mnemonic phrase, or NULL if an error
            occurred (errno is set to EINVAL for an invalid ent_bits or an
            unknown language, or ENOMEM on allocation failure). The phrase
            is a NULL-terminated array of words. The caller is responsible
            for freeing it with sodium_free().

*/
const char **bip39_phrase(size_t ent_bits, const char *lang,
                          const uint8_t *ent);

/** @brief Outcome of bip39_check(). */
typedef enum {
    BIP39_CHECK_OK,           /**< Valid in at least one language. */
    BIP39_CHECK_BAD_UTF8,     /**< The input is not valid UTF-8. */
    BIP39_CHECK_BAD_COUNT,    /**< Not 12, 15, 18, 21 or 24 words. */
    BIP39_CHECK_UNKNOWN_WORD, /**< A word is not in the wordlist. */
    BIP39_CHECK_BAD_CHECKSUM, /**< Every word is known; checksum is wrong. */
} bip39_check_status_t;

/** @brief Result of bip39_check(). */
typedef struct {
    bip39_check_status_t status;
    int position;     /**< BAD_COUNT: the word count. UNKNOWN_WORD: 1-based
                           position of the first unknown word. */
    const char *lang; /**< OK: the first language in wordlists[] that
                           accepts the phrase (zh_cn for a phrase valid in
                           both Chinese lists). */
} bip39_check_result_t;

/**

    @brief Check a BIP-0039 mnemonic phrase.

    The phrase is normalized to NFKD, so composed and decomposed input both
    match. Words are separated by any Unicode white space. A NUL byte in the
    input is reported as BIP39_CHECK_BAD_UTF8. Every word must be in the
    wordlist, and the checksum must be valid.

    @param mnemonic The phrase, in UTF-8 (need not be NUL-terminated).
    @param len      Length of the phrase in bytes.
    @param lang     The language to check, or NULL to try every language.
    @param res      Filled in with the result.

    @return 0 if `res` was filled in, or -1 on error (errno is EINVAL for an
            unknown language, or ENOMEM on allocation failure). An invalid
            phrase is not an error: it returns 0 and says why in `res`.

*/
int bip39_check(const char *mnemonic, size_t len, const char *lang,
                bip39_check_result_t *res);

#endif /* BIP39_BIP39_H */
