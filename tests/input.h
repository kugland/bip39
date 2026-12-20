#include "../src/input.h"

#include <stdbool.h>
#include <string.h>
#include <CUnit/Basic.h>

/* Collects echo output, NUL-terminated */
typedef struct {
    char s[4096];
    size_t n;
} echo_capture_t;

static void
capture_echo(void *ctx, const char *s, size_t n)
{
    echo_capture_t *e = ctx;
    CU_ASSERT_FATAL(e->n + n < sizeof(e->s));
    memcpy(e->s + e->n, s, n);
    e->n += n;
    e->s[e->n] = '\0';
}

static void
echo_reset(echo_capture_t *e)
{
    e->n = 0;
    e->s[0] = '\0';
}

/* Feed every byte of `s`; returns the action for the last one */
static input_action_t
feed(input_state_t *st, const char *s)
{
    input_action_t action = INPUT_CONTINUE;
    for (; *s != '\0'; s++) action = input_feed(st, (unsigned char)*s);
    return action;
}

static void
test__input_typing(void)
{
    char buf[64];
    echo_capture_t e = { .n = 0 };
    input_state_t st;
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);

    /* One star per code point, however many bytes it takes ("ab" + が) */
    CU_ASSERT_EQUAL(feed(&st, "ab\xe3\x81\x8c"), INPUT_CONTINUE);
    CU_ASSERT_STRING_EQUAL(e.s, "***");
    CU_ASSERT_EQUAL(st.len, 5);
    CU_ASSERT_EQUAL(memcmp(buf, "ab\xe3\x81\x8c", 5), 0);

    /* Tab is kept (it separates words); other control characters are not */
    echo_reset(&e);
    feed(&st, "\t\x01\x02");
    CU_ASSERT_STRING_EQUAL(e.s, "*");
    CU_ASSERT_EQUAL(st.len, 6);
    CU_ASSERT_EQUAL(buf[5], '\t');

    /* Escape sequences (Up, F1, Ctrl-Right) and ESC + one byte vanish */
    echo_reset(&e);
    feed(&st,
         "\x1b"
         "[A"
         "\x1b"
         "OP"
         "\x1b"
         "[1;5C"
         "\x1b"
         "x");
    CU_ASSERT_STRING_EQUAL(e.s, "");
    CU_ASSERT_EQUAL(st.len, 6);

    /* ... and typing goes on normally after them */
    feed(&st, "c");
    CU_ASSERT_STRING_EQUAL(e.s, "*");
    CU_ASSERT_EQUAL(st.len, 7);
    CU_ASSERT_EQUAL(buf[6], 'c');
}

static void
test__input_editing(void)
{
    static const char zeros[8] = { 0 };
    char buf[64];
    echo_capture_t e = { .n = 0 };
    input_state_t st;
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);

    /* Backspace removes a whole code point, erases one star, and wipes
       the removed bytes */
    feed(&st, "a\xe3\x81\x8c");
    echo_reset(&e);
    CU_ASSERT_EQUAL(feed(&st, "\x7f"), INPUT_CONTINUE);
    CU_ASSERT_STRING_EQUAL(e.s, "\b \b");
    CU_ASSERT_EQUAL(st.len, 1);
    CU_ASSERT_EQUAL(buf[0], 'a');
    CU_ASSERT_EQUAL(memcmp(buf + 1, zeros, 3), 0);

    /* Ctrl-H is a backspace too */
    echo_reset(&e);
    feed(&st, "\x08");
    CU_ASSERT_STRING_EQUAL(e.s, "\b \b");
    CU_ASSERT_EQUAL(st.len, 0);

    /* Backspace on empty input does nothing */
    echo_reset(&e);
    feed(&st, "\x7f");
    CU_ASSERT_STRING_EQUAL(e.s, "");
    CU_ASSERT_EQUAL(st.len, 0);

    /* Ctrl-U erases every star and wipes the buffer */
    feed(&st, "xy\xe3\x81\x8c");
    echo_reset(&e);
    feed(&st, "\x15");
    CU_ASSERT_STRING_EQUAL(e.s, "\b \b\b \b\b \b");
    CU_ASSERT_EQUAL(st.len, 0);
    CU_ASSERT_EQUAL(memcmp(buf, zeros, 5), 0);
}

static void
test__input_finish(void)
{
    char buf[64];
    echo_capture_t e = { .n = 0 };
    input_state_t st;

    /* Enter (CR or LF) finishes */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "ab\r"), INPUT_DONE);
    CU_ASSERT_STRING_EQUAL(e.s, "**\n");
    CU_ASSERT_EQUAL(st.len, 2);

    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "ab\n"), INPUT_DONE);

    /* Ctrl-C aborts */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "ab\x03"), INPUT_ABORT);

    /* Ctrl-D aborts on empty input, and is ignored otherwise */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "\x04"), INPUT_ABORT);
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "a\x04"), INPUT_CONTINUE);
    CU_ASSERT_EQUAL(st.len, 1);
}

static void
test__input_overflow(void)
{
    char buf[4];
    echo_capture_t e = { .n = 0 };
    input_state_t st;

    /* Bytes past the end are dropped with a bell, and the flag is set */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "abcde"), INPUT_CONTINUE);
    CU_ASSERT_STRING_EQUAL(e.s, "****\a");
    CU_ASSERT_EQUAL(st.len, 4);
    CU_ASSERT_TRUE(st.overflow);
    CU_ASSERT_EQUAL(memcmp(buf, "abcd", 4), 0);

    /* Enter still finishes; the caller sees the flag */
    CU_ASSERT_EQUAL(feed(&st, "\r"), INPUT_DONE);
    CU_ASSERT_TRUE(st.overflow);

    /* Ctrl-U starts over and clears the flag */
    echo_reset(&e);
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    feed(&st, "abcde\x15");
    CU_ASSERT_FALSE(st.overflow);
    CU_ASSERT_EQUAL(st.len, 0);
}

static void
test__input_wrap(void)
{
    char buf[64];
    echo_capture_t e = { .n = 0 };
    input_state_t st;

    /* 10 columns, 7 taken by the prompt: the 3rd star fills the row, and a
       space + backspace forces the wrap */
    input_init(&st, buf, sizeof(buf), 10, 7, capture_echo, &e);
    feed(&st, "ab");
    CU_ASSERT_STRING_EQUAL(e.s, "**");
    echo_reset(&e);
    feed(&st, "c");
    CU_ASSERT_STRING_EQUAL(e.s, "* \b");

    /* Erasing it goes up a row, to the last column, and clears it */
    echo_reset(&e);
    feed(&st, "\x7f");
    CU_ASSERT_STRING_EQUAL(e.s, "\x1b[A\x1b[10G\x1b[K");

    /* The star before it is on the same row as the cursor */
    echo_reset(&e);
    feed(&st, "\x7f");
    CU_ASSERT_STRING_EQUAL(e.s, "\b \b");

    /* Unknown width: no forced wrap, always \b \b */
    echo_reset(&e);
    input_init(&st, buf, sizeof(buf), 0, 7, capture_echo, &e);
    feed(&st, "abc");
    CU_ASSERT_STRING_EQUAL(e.s, "***");
    echo_reset(&e);
    feed(&st, "\x7f");
    CU_ASSERT_STRING_EQUAL(e.s, "\b \b");
}

/* Bracketed paste: line breaks inside a paste become spaces instead of
   finishing the input */
static void
test__input_paste(void)
{
    char buf[64];
    echo_capture_t e = { .n = 0 };
    input_state_t st;

    /* A multi-line paste is joined with spaces, and Enter afterwards ends */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st,
                         "\x1b"
                         "[200~"
                         "abandon\nabout\r\n"
                         "\x1b"
                         "[201~"),
                    INPUT_CONTINUE);
    CU_ASSERT_FALSE(st.paste);
    CU_ASSERT_EQUAL(st.len, 15);
    CU_ASSERT_EQUAL(memcmp(buf, "abandon about  ", 15), 0);
    CU_ASSERT_EQUAL(st.stars, 15);
    CU_ASSERT_EQUAL(feed(&st, "\r"), INPUT_DONE);

    /* Outside a paste, LF still finishes */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st, "a\n"), INPUT_DONE);

    /* An unrelated CSI with parameters is swallowed */
    input_init(&st, buf, sizeof(buf), 0, 0, capture_echo, &e);
    CU_ASSERT_EQUAL(feed(&st,
                         "\x1b"
                         "[1;5C"),
                    INPUT_CONTINUE);
    CU_ASSERT_FALSE(st.paste);
    CU_ASSERT_EQUAL(st.len, 0);

    /* So is one with more parameter bytes than the buffer holds */
    CU_ASSERT_EQUAL(feed(&st,
                         "\x1b"
                         "[2000000000~"),
                    INPUT_CONTINUE);
    CU_ASSERT_FALSE(st.paste);
    CU_ASSERT_EQUAL(st.len, 0);

    /* Ctrl-C aborts inside a paste */
    CU_ASSERT_EQUAL(feed(&st,
                         "\x1b"
                         "[200~"
                         "ab\x03"),
                    INPUT_ABORT);
}
