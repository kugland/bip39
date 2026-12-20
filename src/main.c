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
#include "input.h"
#include "opts.h"
#include "print.h"
#include "wordlist.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sodium.h>

/* Exit status when the user aborts at the prompt (as for SIGINT) */
#define EXIT_ABORTED 130

/* Stack to wipe after generating or checking a mnemonic: covers the frames of
   bip39_phrase() and print_phrase(), or of input_read_mnemonic() and
   bip39_check(), the deepest of which hold a 16 KiB wordlist index, with
   room to spare */
#define STACK_WIPE_BYTES (64 * 1024)

/* Read a mnemonic, check it, and report. Returns the exit status. */
static int
check_mnemonic(const opts_t *opts)
{
    int ret = EXIT_FAILURE;
    size_t len = 0;
    char *buf = sodium_malloc(INPUT_CAP);
    if (buf == NULL) {
        perror("bip39");
        return EXIT_FAILURE;
    }

    switch (input_read_mnemonic(buf, INPUT_CAP, &len)) {
    case INPUT_READ_OK:
        break;
    case INPUT_READ_ABORTED:
        ret = EXIT_ABORTED;
        goto out;
    case INPUT_READ_TOO_LONG:
        fputs("bip39: input too long\n", stderr);
        goto out;
    case INPUT_READ_ERROR:
        perror("bip39");
        goto out;
    }

    bip39_check_result_t res;
    if (bip39_check(buf, len, opts->lang_given ? opts->lang : NULL, &res)
        == -1) {
        perror("bip39");
        goto out;
    }

    switch (res.status) {
    case BIP39_CHECK_OK: {
        const char *sep = "";
        fputs("valid (", stdout);
        for (int i = 0; wordlists[i].lang != NULL; i++) {
            if (res.langs & (1u << i)) {
                printf("%s%s", sep, wordlists[i].lang);
                sep = ", ";
            }
        }
        fputs(")\n", stdout);
        if (fflush(stdout) == EOF || ferror(stdout))
            perror("bip39");
        else
            ret = EXIT_SUCCESS;
        break;
    }
    case BIP39_CHECK_BAD_UTF8:
        fputs("bip39: input is not valid UTF-8\n", stderr);
        break;
    case BIP39_CHECK_BAD_COUNT:
        fprintf(stderr, "bip39: wrong number of words (%d)\n", res.position);
        break;
    case BIP39_CHECK_UNKNOWN_WORD:
        fprintf(stderr, "bip39: word %d is not in the wordlist\n",
                res.position);
        break;
    case BIP39_CHECK_BAD_CHECKSUM:
        fputs("bip39: bad checksum\n", stderr);
        break;
    }

out:
    sodium_free(buf); /* zeroes it */
    /* Wipe what the reader and the check left on the stack (bytes read,
       code points, word indices) */
    sodium_stackzero(STACK_WIPE_BYTES);
    return ret;
}

#ifdef CUNIT_TESTING /* main() shouldn't be compiled if testing with CUnit */
__attribute__((weak))
#endif

int
main(int argc, char *argv[])
{
    if (sodium_init() == -1)
        return 1;

    opts_t opts;
    const char **phrase = NULL;

    opts_from_cmdline(argc, argv, &opts);
    if (opts.check)
        return check_mnemonic(&opts);

    if ((phrase = bip39_phrase(opts.bits, opts.lang, NULL)) == NULL)
        goto failure;
    if (print_phrase(opts.lang, opts.numbered, phrase) != 0)
        goto failure;

    sodium_free(phrase);
    /* Wipe what generating and printing left on the stack (word indices,
       pointers to the words) */
    sodium_stackzero(STACK_WIPE_BYTES);
    return EXIT_SUCCESS;

failure:
    sodium_free(phrase);
    perror("bip39");
    sodium_stackzero(STACK_WIPE_BYTES);
    return EXIT_FAILURE;
}
