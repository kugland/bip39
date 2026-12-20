/*

Copyright (c) 2026 André Kugland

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

#include "input.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <sodium.h>

static bool
is_continuation(unsigned char c)
{
    return (c & 0xC0) == 0x80;
}

static void
emit(input_state_t *st, const char *s, size_t n)
{
    st->echo(st->echo_ctx, s, n);
}

/* Whether the prompt and the stars exactly fill whole rows, i.e. the cursor
   is at column 0 of the row after the last star */
static bool
at_row_start(const input_state_t *st)
{
    return st->width > 0 && (st->prompt_len + st->stars) % st->width == 0;
}

static void
add_star(input_state_t *st)
{
    st->stars++;
    emit(st, "*", 1);
    /* After a character in the last column, some terminals wait to wrap and
       others have already wrapped. Printing a space and backing over it puts
       every terminal at column 0 of the next row. */
    if (at_row_start(st))
        emit(st, " \b", 2);
}

static void
erase_star(input_state_t *st)
{
    if (at_row_start(st)) {
        /* The star is in the last column of the row above */
        char seq[32];
        const int n
            = snprintf(seq, sizeof(seq), "\x1b[A\x1b[%zuG\x1b[K", st->width);
        emit(st, seq, (size_t)n);
    } else {
        emit(st, "\b \b", 3);
    }
    st->stars--;
}

static void
append(input_state_t *st, unsigned char c)
{
    if (st->len == st->cap) {
        st->overflow = true;
        emit(st, "\a", 1);
        return;
    }
    st->buf[st->len++] = (char)c;
    if (!is_continuation(c))
        add_star(st);
}

/* Remove the last code point (a lead byte and its continuation bytes) and
   wipe the bytes removed */
static void
drop_code_point(input_state_t *st)
{
    const size_t old_len = st->len;
    while (st->len > 0 && is_continuation((unsigned char)st->buf[st->len - 1]))
        st->len--;
    if (st->len > 0) {
        st->len--;
        erase_star(st);
    }
    sodium_memzero(st->buf + st->len, old_len - st->len);
}

static void
clear_line(input_state_t *st)
{
    while (st->stars > 0) erase_star(st);
    sodium_memzero(st->buf, st->len);
    st->len = 0;
    st->overflow = false;
}

void
input_init(input_state_t *st, char *buf, size_t cap, size_t width,
           size_t prompt_len, input_echo_fn echo, void *echo_ctx)
{
    *st = (input_state_t) { .buf = buf,
                            .cap = cap,
                            .width = width,
                            .prompt_len = prompt_len,
                            .echo = echo,
                            .echo_ctx = echo_ctx };
}

input_action_t
input_feed(input_state_t *st, unsigned char c)
{
    /* Swallow escape sequences: ESC [ ... final, ESC O final, ESC x */
    if (st->esc == 1) {
        st->esc = (c == '[' || c == 'O') ? 2 : 0;
        return INPUT_CONTINUE;
    }
    if (st->esc == 2) {
        if (c >= 0x40 && c <= 0x7E)
            st->esc = 0;
        return INPUT_CONTINUE;
    }

    switch (c) {
    case '\r':
    case '\n':
        emit(st, "\n", 1);
        return INPUT_DONE;
    case 0x03: /* Ctrl-C */
        emit(st, "\n", 1);
        return INPUT_ABORT;
    case 0x04: /* Ctrl-D */
        if (st->len > 0)
            return INPUT_CONTINUE;
        emit(st, "\n", 1);
        return INPUT_ABORT;
    case 0x08: /* Ctrl-H */
    case 0x7F: /* DEL (Backspace) */
        drop_code_point(st);
        return INPUT_CONTINUE;
    case 0x15: /* Ctrl-U */
        clear_line(st);
        return INPUT_CONTINUE;
    case 0x1B: /* ESC */
        st->esc = 1;
        return INPUT_CONTINUE;
    case '\t':
        append(st, c);
        return INPUT_CONTINUE;
    default:
        if (c >= 0x20)
            append(st, c);
        return INPUT_CONTINUE;
    }
}
