#include "../src/opts.h"

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <CUnit/Basic.h>

/* Parse the command line `bip39 <option>` in a child process with stdout
   redirected to `path` (and stderr silenced). For options that exit (-h, -V),
   returns the child's exit status, or -1 if it didn't exit normally. */
static int
option_exit_status(const char *option, const char *path)
{
    fflush(stdout);
    fflush(stderr);
    pid_t pid = fork();
    CU_ASSERT_FATAL(pid != -1);
    if (pid == 0) {
        int out = open(path, O_WRONLY);
        int null = open("/dev/null", O_WRONLY);
        if (out == -1 || null == -1 || dup2(out, STDOUT_FILENO) == -1
            || dup2(null, STDERR_FILENO) == -1)
            _exit(127);
        opts_t opts;
        opts_from_cmdline(2, (char *[]) { "bip39", (char *)option, NULL },
                          &opts);
        _exit(126); /* not reached: -h and -V always exit */
    }
    int status;
    CU_ASSERT_FATAL(waitpid(pid, &status, 0) == pid);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

#define TEST_BITS(x)                                                 \
    {                                                                \
        opts_t o;                                                    \
        opts_from_cmdline(3, (char *[]) { "bips39", "-b", #x }, &o); \
        CU_ASSERT_EQUAL(o.bits, x);                                  \
    }

#define TEST_LANG(x)                                                \
    {                                                               \
        opts_t o;                                                   \
        opts_from_cmdline(3, (char *[]) { "bips39", "-l", x }, &o); \
        CU_ASSERT_STRING_EQUAL(o.lang, x);                          \
    }

static void
test__opts(void)
{
    opts_t opts;

    opts_from_cmdline(1, (char *[]) { "bips39" }, &opts);
    CU_ASSERT_EQUAL(opts.bits, OPTS_DEFAULT_BITS);
    CU_ASSERT_STRING_EQUAL(opts.lang, OPTS_DEFAULT_LANG);

    TEST_BITS(128);
    TEST_BITS(160);
    TEST_BITS(192);
    TEST_BITS(224);
    TEST_BITS(256);

    TEST_LANG("cs");
    TEST_LANG("en");
    TEST_LANG("es");
    TEST_LANG("fr");
    TEST_LANG("it");
    TEST_LANG("pt");
    TEST_LANG("ja");
    TEST_LANG("ko");
    TEST_LANG("zh_cn");
    TEST_LANG("zh_tw");

    /* -h and -V succeed when their output is written, and fail when it can't
       be */
    CU_ASSERT_EQUAL(option_exit_status("-h", "/dev/null"), EXIT_SUCCESS);
    CU_ASSERT_EQUAL(option_exit_status("-V", "/dev/null"), EXIT_SUCCESS);
    if (access("/dev/full", W_OK) == 0) {
        CU_ASSERT_EQUAL(option_exit_status("-h", "/dev/full"), EXIT_FAILURE);
        CU_ASSERT_EQUAL(option_exit_status("-V", "/dev/full"), EXIT_FAILURE);
    }
}

/* Parse `argv` in a child process with stderr silenced. Returns the child's
   exit status: 0 if opts_from_cmdline() returned, otherwise the status it
   exited with (-1 if the child didn't exit normally). */
static int
args_exit_status(int argc, char *argv[])
{
    fflush(stdout);
    fflush(stderr);
    pid_t pid = fork();
    CU_ASSERT_FATAL(pid != -1);
    if (pid == 0) {
        int null = open("/dev/null", O_WRONLY);
        if (null == -1 || dup2(null, STDERR_FILENO) == -1)
            _exit(127);
        opts_t opts;
        opts_from_cmdline(argc, argv, &opts);
        _exit(0);
    }
    int status;
    CU_ASSERT_FATAL(waitpid(pid, &status, 0) == pid);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static void
test__opts_check(void)
{
    opts_t o;

    opts_from_cmdline(1, (char *[]) { "bip39", NULL }, &o);
    CU_ASSERT_FALSE(o.check);
    CU_ASSERT_FALSE(o.lang_given);

    opts_from_cmdline(2, (char *[]) { "bip39", "-c", NULL }, &o);
    CU_ASSERT_TRUE(o.check);
    CU_ASSERT_FALSE(o.lang_given);

    opts_from_cmdline(4, (char *[]) { "bip39", "-c", "-l", "ja", NULL }, &o);
    CU_ASSERT_TRUE(o.check);
    CU_ASSERT_TRUE(o.lang_given);
    CU_ASSERT_STRING_EQUAL(o.lang, "ja");

    /* -l is recorded without -c too */
    opts_from_cmdline(3, (char *[]) { "bip39", "-l", "en", NULL }, &o);
    CU_ASSERT_FALSE(o.check);
    CU_ASSERT_TRUE(o.lang_given);

    /* -b and -n only make sense when generating */
    CU_ASSERT_EQUAL(
        args_exit_status(4, (char *[]) { "bip39", "-c", "-b", "256", NULL }),
        EXIT_FAILURE);
    CU_ASSERT_EQUAL(
        args_exit_status(3, (char *[]) { "bip39", "-c", "-n", NULL }),
        EXIT_FAILURE);
    CU_ASSERT_EQUAL(
        args_exit_status(3, (char *[]) { "bip39", "-n", "-c", NULL }),
        EXIT_FAILURE);
    CU_ASSERT_EQUAL(
        args_exit_status(4, (char *[]) { "bip39", "-c", "-l", "en", NULL }), 0);
}
