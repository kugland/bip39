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

#include "bip39.h"
#include "bits.h"
#include "opts.h"
#include "wordlist.h"

#include <assert.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sodium.h>
#include <utf8proc.h>

const char **
bip39_phrase(size_t ent_bits, const char *lang, const uint8_t *ent)
{
    /* BIP-0039 allows 128 to 256 bits of entropy, in multiples of 32 */
    if (ent_bits < 128 || ent_bits > 256 || ent_bits % 32 != 0) {
        errno = EINVAL;
        return NULL;
    }

    const int ent_bytes = ent_bits >> 3;
    const int cs_bits = ent_bits >> 5;
    const int entcs_bits = ent_bits + cs_bits;
    const int entcs_bytes = (entcs_bits + 7) >> 3;
    const int phrase_len = entcs_bits / 11;

    /* Allocate all the memory we need, so we can fail fast in case of
       allocation failure */
    const char *words[2048] = { 0 };
    if (!wordlist_get_index(lang, words)) {
        errno = EINVAL;
        return NULL;
    }
    uint8_t *entcs = sodium_malloc(entcs_bytes);
    const char **phrase = sodium_allocarray(phrase_len + 1, sizeof(char *));
    if (entcs == NULL || phrase == NULL) {
        sodium_free(entcs);
        sodium_free(phrase);
        return NULL;
    }

    /* If entropy is not provided, generate a new random value, otherwise
       copy the provided value */
    if (ent == NULL) {
        randombytes_buf(entcs, ent_bytes);
    } else {
        memcpy(entcs, ent, ent_bytes);
    }

    /* Calculate the checksum (first cs_bits of the hash of the entropy), and
       append it to entcs */
    uint8_t hash[crypto_hash_sha256_BYTES];
    crypto_hash_sha256(hash, entcs, ent_bytes);
    uintmax_t cs = bits_get(0, cs_bits, hash);
    bits_set(ent_bits, cs_bits, entcs, cs);

    /* Build the mnemonic phrase */
    for (int i = 0; i < phrase_len; i++) {
        uintmax_t idx = bits_get(i * 11, 11, entcs);
        phrase[i] = words[idx];
    }
    phrase[phrase_len] = NULL;

    /* Zero out sensitive data and free memory */
    sodium_memzero(hash, crypto_hash_sha256_BYTES);
    sodium_memzero(&cs, sizeof(cs));
    sodium_free(entcs);

    return phrase;
}

#define CHECK_MAX_WORDS 24
#define CHECK_ENTCS_MAX_BYTES 33 /* 24 words * 11 bits = 264 bits */

static const unsigned nfkd_options
    = UTF8PROC_STABLE | UTF8PROC_COMPAT | UTF8PROC_DECOMPOSE;

/* NFKD-normalize `len` bytes of UTF-8 into a new NUL-terminated string
   allocated with sodium_allocarray() (free it with sodium_free()). Returns
   NULL with errno = EILSEQ if the input is not valid UTF-8, or with errno =
   ENOMEM. */
static char *
nfkd(const char *s, size_t len)
{
    const utf8proc_uint8_t *in = (const utf8proc_uint8_t *)s;
    const utf8proc_ssize_t n
        = utf8proc_decompose(in, (utf8proc_ssize_t)len, NULL, 0, nfkd_options);
    if (n < 0) {
        errno = n == UTF8PROC_ERROR_INVALIDUTF8 ? EILSEQ : EINVAL;
        return NULL;
    }
    /* Room for n code points, re-encoded in place as UTF-8 (at most 4 bytes
       each) plus a NUL. The size is a multiple of 4, which keeps
       sodium_malloc's result aligned for int32_t. */
    utf8proc_int32_t *cps = sodium_allocarray((size_t)n + 1, sizeof(*cps));
    if (cps == NULL)
        return NULL;
    utf8proc_decompose(in, (utf8proc_ssize_t)len, cps, n, nfkd_options);
    utf8proc_reencode(cps, n, nfkd_options);
    return (char *)cps;
}

static bool
is_separator(utf8proc_int32_t cp)
{
    /* Unicode White_Space: TAB, LF, VT, FF, CR, NEL, LS and PS, plus Zs */
    return (cp >= 0x09 && cp <= 0x0D) || cp == 0x85 || cp == 0x2028
        || cp == 0x2029 || utf8proc_category(cp) == UTF8PROC_CATEGORY_ZS;
}

/* Split the NUL-terminated UTF-8 string `s` into words in place, writing
   NULs over the separators. Stores pointers to the first `max` words in
   `words`, and returns the total number of words. */
static int
split_words(char *s, const char *words[], int max)
{
    int count = 0;
    bool in_word = false;
    utf8proc_uint8_t *p = (utf8proc_uint8_t *)s;

    while (*p != '\0') {
        utf8proc_int32_t cp;
        const utf8proc_ssize_t n = utf8proc_iterate(p, -1, &cp);
        if (n <= 0) /* can't happen: s came out of utf8proc_reencode() */
            break;
        if (is_separator(cp)) {
            memset(p, 0, (size_t)n);
            in_word = false;
        } else if (!in_word) {
            if (count < max)
                words[count] = (const char *)p;
            count++;
            in_word = true;
        }
        p += n;
    }
    return count;
}

/* Look up `count` words in the wordlist for `lang` (which must exist),
   packing their 11-bit indices into `entcs` (CHECK_ENTCS_MAX_BYTES long).
   Returns how many words were found, and stores the 1-based position of the
   first missing word in *missing (0 if none). If every word was found,
   *valid tells whether the checksum matches. */
static int
check_lang(const char *lang, const char *words[], int count, uint8_t *entcs,
           bool *valid, int *missing)
{
    const char *list[2048];
    wordlist_get_index(lang, list);

    const int ent_bits = count * 32 / 3; /* count * 11 * 32 / 33 */
    const int cs_bits = count / 3;       /* ent_bits / 32 */
    int found = 0;

    *missing = 0;
    *valid = false;
    sodium_memzero(entcs, CHECK_ENTCS_MAX_BYTES);

    for (int i = 0; i < count; i++) {
        int j = 0;
        while (j < 2048 && strcmp(words[i], list[j]) != 0) j++;
        if (j == 2048) {
            if (*missing == 0)
                *missing = i + 1;
            continue;
        }
        bits_set(i * 11, 11, entcs, (uintmax_t)j);
        found++;
    }

    if (found == count) {
        uint8_t hash[crypto_hash_sha256_BYTES];
        crypto_hash_sha256(hash, entcs, (unsigned long long)ent_bits / 8);
        *valid
            = bits_get(0, cs_bits, hash) == bits_get(ent_bits, cs_bits, entcs);
        sodium_memzero(hash, sizeof(hash));
    }
    return found;
}

int
bip39_check(const char *mnemonic, size_t len, const char *lang,
            bip39_check_result_t *res)
{
    *res = (bip39_check_result_t) { .status = BIP39_CHECK_OK };

    bool known = lang == NULL;
    for (int i = 0; !known && wordlists[i].lang != NULL; i++)
        known = strcmp(lang, wordlists[i].lang) == 0;
    if (!known) {
        errno = EINVAL;
        return -1;
    }

    /* A NUL would end the word scan early and hide the bytes after it */
    if (memchr(mnemonic, '\0', len) != NULL) {
        res->status = BIP39_CHECK_BAD_UTF8;
        return 0;
    }

    char *norm = nfkd(mnemonic, len);
    if (norm == NULL) {
        if (errno != EILSEQ)
            return -1;
        res->status = BIP39_CHECK_BAD_UTF8;
        return 0;
    }

    const char *words[CHECK_MAX_WORDS];
    const int count = split_words(norm, words, CHECK_MAX_WORDS);
    if (count < 12 || count > CHECK_MAX_WORDS || count % 3 != 0) {
        res->status = BIP39_CHECK_BAD_COUNT;
        res->position = count;
        sodium_free(norm);
        return 0;
    }

    uint8_t *entcs = sodium_malloc(CHECK_ENTCS_MAX_BYTES);
    if (entcs == NULL) {
        sodium_free(norm);
        return -1;
    }

    /* Try each candidate language and stop at the first that accepts the
       phrase. wordlists[] lists zh_cn before zh_tw, so a phrase valid in both
       Chinese lists is reported as zh_cn. If none accepts it, report the
       first unknown word of the language that matched the most words (ties
       go to the first in wordlists[]). */
    bool all_found = false;
    int best_found = -1, best_missing = 0;
    for (int i = 0; wordlists[i].lang != NULL; i++) {
        if (lang != NULL && strcmp(lang, wordlists[i].lang) != 0)
            continue;
        bool valid;
        int missing;
        const int found = check_lang(wordlists[i].lang, words, count, entcs,
                                     &valid, &missing);
        if (found == count) {
            all_found = true;
            if (valid) {
                res->lang = wordlists[i].lang;
                break;
            }
        } else if (found > best_found) {
            best_found = found;
            best_missing = missing;
        }
    }

    if (res->lang == NULL && all_found) {
        res->status = BIP39_CHECK_BAD_CHECKSUM;
    } else if (res->lang == NULL) {
        res->status = BIP39_CHECK_UNKNOWN_WORD;
        res->position = best_missing;
    }

    sodium_free(entcs);
    sodium_free(norm);
    return 0;
}
