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

#include <errno.h>
#include <signal.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#include <sodium.h>
#include <sys/ioctl.h>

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
        st->csi_len = 0;
        return INPUT_CONTINUE;
    }
    if (st->esc == 2) {
        if (c >= 0x20 && c <= 0x3F) {
            if (st->csi_len < sizeof(st->csi))
                st->csi[st->csi_len++] = (char)c;
        } else if (c >= 0x40 && c <= 0x7E) {
            st->esc = 0;
            if (c == '~' && st->csi_len == 3) {
                if (memcmp(st->csi, "200", 3) == 0)
                    st->paste = true;
                else if (memcmp(st->csi, "201", 3) == 0)
                    st->paste = false;
            }
        }
        return INPUT_CONTINUE;
    }

    switch (c) {
    case '\r':
    case '\n':
        if (st->paste) {
            append(st, ' ');
            return INPUT_CONTINUE;
        }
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

/* Read one byte, retrying on EINTR. Returns 1, 0 at end of file, or -1. */
static int
read_byte(int fd, unsigned char *c)
{
    for (;;) {
        const ssize_t n = read(fd, c, 1);
        if (n == -1 && errno == EINTR)
            continue;
        return (int)n;
    }
}

/* input_echo_fn writing to the fd pointed to by ctx. Errors are ignored:
   the echo is cosmetic. */
static void
write_echo(void *ctx, const char *s, size_t n)
{
    const int fd = *(const int *)ctx;
    while (n > 0) {
        const ssize_t w = write(fd, s, n);
        if (w == -1 && errno == EINTR)
            continue;
        if (w <= 0)
            return;
        s += w;
        n -= (size_t)w;
    }
}

/* Read up to a newline or end of file; no prompt, no echo */
static input_read_t
read_line(int fd, char *buf, size_t cap, size_t *len)
{
    size_t n = 0;
    for (;;) {
        unsigned char c;
        const int r = read_byte(fd, &c);
        if (r == -1)
            return INPUT_READ_ERROR;
        if (r == 0 || c == '\n')
            break;
        if (n == cap)
            return INPUT_READ_TOO_LONG;
        buf[n++] = (char)c;
    }
    if (n > 0 && buf[n - 1] == '\r')
        n--;
    *len = n;
    return INPUT_READ_OK;
}

/* What the signal handler restores and wipes */
static int tty_fd = -1;
static int tty_out_fd = -1;
static struct termios tty_saved;
static char *wipe_buf;
static size_t wipe_cap;

/* Enable and disable bracketed paste */
#define PASTE_ON "\x1b[?2004h"
#define PASTE_OFF "\x1b[?2004l"

static const int caught_signals[] = { SIGHUP, SIGINT, SIGTERM };
#define N_CAUGHT (sizeof(caught_signals) / sizeof(caught_signals[0]))

static void
restore_and_reraise(int sig)
{
    const ssize_t w = write(tty_out_fd, PASTE_OFF, sizeof(PASTE_OFF) - 1);
    (void)w;
    tcsetattr(tty_fd, TCSAFLUSH, &tty_saved);
    sodium_memzero(wipe_buf, wipe_cap);
    signal(sig, SIG_DFL);
    raise(sig);
}

static void
restore_signals(const struct sigaction old[N_CAUGHT])
{
    for (size_t i = 0; i < N_CAUGHT; i++)
        sigaction(caught_signals[i], &old[i], NULL);
}

/* Read with a masked prompt: `in` is the terminal, `out` gets the echo */
static input_read_t
read_tty(int in, int out, char *buf, size_t cap, size_t *len)
{
    if (tcgetattr(in, &tty_saved) == -1)
        return INPUT_READ_ERROR;
    struct termios raw = tty_saved;
    /* No echo, byte at a time, and Ctrl-C/Ctrl-Z arrive as bytes */
    raw.c_lflag &= ~(tcflag_t)(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;

    tty_fd = in;
    tty_out_fd = out;
    wipe_buf = buf;
    wipe_cap = cap;
    struct sigaction sa, old[N_CAUGHT];
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = restore_and_reraise;
    sigemptyset(&sa.sa_mask);
    for (size_t i = 0; i < N_CAUGHT; i++)
        sigaction(caught_signals[i], &sa, &old[i]);

    if (tcsetattr(in, TCSAFLUSH, &raw) == -1) {
        const int saved_errno = errno;
        restore_signals(old);
        errno = saved_errno;
        return INPUT_READ_ERROR;
    }

    size_t width = 0;
    struct winsize ws;
    if (ioctl(out, TIOCGWINSZ, &ws) == 0)
        width = ws.ws_col;

    input_state_t st;
    input_init(&st, buf, cap, width, strlen(INPUT_PROMPT), write_echo, &out);
    write_echo(&out, INPUT_PROMPT, strlen(INPUT_PROMPT));
    write_echo(&out, PASTE_ON, strlen(PASTE_ON));

    input_read_t ret;
    for (;;) {
        unsigned char c;
        const int r = read_byte(in, &c);
        if (r == -1) {
            ret = INPUT_READ_ERROR;
            break;
        }
        if (r == 0) { /* the terminal went away */
            ret = INPUT_READ_ABORTED;
            break;
        }
        const input_action_t action = input_feed(&st, c);
        if (action == INPUT_DONE) {
            ret = st.overflow ? INPUT_READ_TOO_LONG : INPUT_READ_OK;
            break;
        }
        if (action == INPUT_ABORT) {
            ret = INPUT_READ_ABORTED;
            break;
        }
    }
    *len = st.len;

    const int saved_errno = errno;
    write_echo(&out, PASTE_OFF, strlen(PASTE_OFF));
    tcsetattr(in, TCSAFLUSH, &tty_saved);
    restore_signals(old);
    errno = saved_errno;
    return ret;
}

input_read_t
input_read_mnemonic(char *buf, size_t cap, size_t *len)
{
    *len = 0;
    if (!isatty(STDIN_FILENO))
        return read_line(STDIN_FILENO, buf, cap, len);

    /* Like getpass(): use the controlling terminal directly, so the prompt
       shows even if stdout or stderr is redirected */
    const int fd = open("/dev/tty", O_RDWR | O_CLOEXEC);
    if (fd == -1)
        return read_tty(STDIN_FILENO, STDERR_FILENO, buf, cap, len);
    const input_read_t ret = read_tty(fd, fd, buf, cap, len);
    const int saved_errno = errno;
    close(fd);
    errno = saved_errno;
    return ret;
}
