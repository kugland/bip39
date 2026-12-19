#include "../src/print.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <CUnit/Basic.h>

/* Run print_phrase() with stdout redirected to `fd`. Returns its result and
   stores errno in *err. */
static int
print_phrase_to_fd(int fd, const char *lang, bool numbered, const char **phrase,
                   int *err)
{
    fflush(stdout);
    int saved = dup(STDOUT_FILENO);
    CU_ASSERT_FATAL(saved != -1);
    CU_ASSERT_FATAL(dup2(fd, STDOUT_FILENO) != -1);
    int ret = print_phrase(lang, numbered, phrase);
    *err = errno;
    CU_ASSERT_FATAL(dup2(saved, STDOUT_FILENO) != -1);
    close(saved);
    return ret;
}

/* Run print_phrase() capturing stdout into buf (NUL-terminated). */
static int
print_phrase_capture(const char *lang, bool numbered, const char **phrase,
                     char *buf, size_t bufsize, int *err)
{
    int fds[2];
    CU_ASSERT_FATAL(pipe(fds) == 0);
    int ret = print_phrase_to_fd(fds[1], lang, numbered, phrase, err);
    close(fds[1]);

    size_t len = 0;
    ssize_t n;
    while (len < bufsize - 1
           && (n = read(fds[0], buf + len, bufsize - 1 - len)) > 0)
        len += n;
    buf[len] = '\0';
    close(fds[0]);
    return ret;
}

#define TEST_PRINT(lang, numbered, expect, ...)                            \
    {                                                                      \
        const char *phrase[] = { __VA_ARGS__, NULL };                      \
        const size_t nwords = sizeof(phrase) / sizeof(phrase[0]) - 1;      \
        char out[1024];                                                    \
        int err;                                                           \
        CU_ASSERT_EQUAL(print_phrase_capture(lang, numbered, phrase, out,  \
                                             sizeof(out), &err),           \
                        0);                                                \
        CU_ASSERT_STRING_EQUAL(out, expect);                               \
        /* The word pointers are wiped after printing */                   \
        for (size_t i = 0; i < nwords; i++) CU_ASSERT_PTR_NULL(phrase[i]); \
    }

static void
test__print(void)
{
    TEST_PRINT("en", false, "abandon ability able\n", "abandon", "ability",
               "able");
    TEST_PRINT("en", true, " 1. abandon\n 2. ability\n 3. able\n", "abandon",
               "ability", "able");
    TEST_PRINT("ja", false, "あいこくしん\u3000あいさつ\n", "あいこくしん",
               "あいさつ");
    TEST_PRINT("ja", true,
               "\u3000１\u3000あいこくしん\n\u3000２\u3000あいさつ\n",
               "あいこくしん", "あいさつ");

    {
        /* 24 words, numbered: the last number is printed correctly */
        const char *phrase[25];
        for (int i = 0; i < 24; i++) phrase[i] = "w";
        phrase[24] = NULL;
        char out[1024];
        int err;
        CU_ASSERT_EQUAL(
            print_phrase_capture("en", true, phrase, out, sizeof(out), &err),
            0);
        CU_ASSERT_PTR_NOT_NULL(strstr(out, "\n24. w\n"));
    }

    {
        /* More than 24 words is rejected before anything is written */
        const char *phrase[26];
        for (int i = 0; i < 25; i++) phrase[i] = "w";
        phrase[25] = NULL;
        char out[1024];
        int err;
        CU_ASSERT_EQUAL(
            print_phrase_capture("en", true, phrase, out, sizeof(out), &err),
            -1);
        CU_ASSERT_EQUAL(err, EINVAL);
        CU_ASSERT_STRING_EQUAL(out, "");
    }

    {
        /* Write errors are reported as -1 with errno set */
        int fd = open("/dev/full", O_WRONLY);
        if (fd != -1) {
            const char *phrase[] = { "abandon", NULL };
            int err;
            CU_ASSERT_EQUAL(print_phrase_to_fd(fd, "en", false, phrase, &err),
                            -1);
            CU_ASSERT_EQUAL(err, ENOSPC);
            close(fd);
        }
    }
}
