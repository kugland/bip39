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

#include "print.h"

#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <sodium.h>

#define MAX_WORDS 24

static const char nums[MAX_WORDS][5]
    = { " 1. ", " 2. ", " 3. ", " 4. ", " 5. ", " 6. ", " 7. ", " 8. ",
        " 9. ", "10. ", "11. ", "12. ", "13. ", "14. ", "15. ", "16. ",
        "17. ", "18. ", "19. ", "20. ", "21. ", "22. ", "23. ", "24. " };

static const char nums_cjk[MAX_WORDS][10]
    = { "　１　", "　２　", "　３　", "　４　", "　５　", "　６　",
        "　７　", "　８　", "　９　", "１０　", "１１　", "１２　",
        "１３　", "１４　", "１５　", "１６　", "１７　", "１８　",
        "１９　", "２０　", "２１　", "２２　", "２３　", "２４　" };

/* Write all of buf to stdout, retrying on short writes and EINTR.
   Returns 0 on success, -1 on error (with errno set). */
static int
write_all(const char *buf, size_t len)
{
    while (len > 0) {
        ssize_t n = write(STDOUT_FILENO, buf, len);
        if (n == -1) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0) {
            errno = EIO;
            return -1;
        }
        buf += n;
        len -= (size_t)n;
    }
    return 0;
}

int
print_phrase(const char *lang, bool numbered, const char **phrase)
{
    errno = 0;

    bool cjk = strcmp(lang, "ja") == 0 || strcmp(lang, "ko") == 0
            || strcmp(lang, "zh_cn") == 0 || strcmp(lang, "zh_tw") == 0;

    /* Refuse phrases longer than the number table, before printing anything */
    for (int i = 0; phrase[i]; i++) {
        if (i >= MAX_WORDS) {
            errno = EINVAL;
            return -1;
        }
    }

    for (int i = 0; phrase[i]; i++) {
        if (i > 0) {
            /* Add a space between words */
            const char *pre = numbered ? "\n" : (cjk ? "　" : " ");
            if (write_all(pre, strlen(pre)) == -1)
                return -1;
        }
        if (numbered) {
            /* Print the word number */
            const char *num = !cjk ? nums[i] : nums_cjk[i];
            if (write_all(num, strlen(num)) == -1)
                return -1;
        }
        /* Print the word */
        if (write_all(phrase[i], strlen(phrase[i])) == -1)
            return -1;
        sodium_memzero(&phrase[i], sizeof(phrase[i]));
    }
    if (write_all("\n", 1) == -1) /* Final newline */
        return -1;

    return 0;
}
