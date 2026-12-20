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

#ifndef BIPS39_INPUT_H
#define BIPS39_INPUT_H

#include <stdbool.h>
#include <stddef.h>

/** @brief Size of the buffer a mnemonic is read into. */
#define INPUT_CAP 4096

/** @brief Prompt shown when reading from a terminal. */
#define INPUT_PROMPT "Mnemonic: "

/** @brief What the caller should do after input_feed(). */
typedef enum {
    INPUT_CONTINUE, /**< Keep reading. */
    INPUT_DONE,     /**< Enter was pressed. */
    INPUT_ABORT,    /**< Ctrl-C, or Ctrl-D on empty input. */
} input_action_t;

/** @brief Receives echo output (stars and cursor movement). */
typedef void (*input_echo_fn)(void *ctx, const char *s, size_t n);

/** @brief State of the masked line editor. */
typedef struct {
    char *buf;          /**< Bytes typed so far (not NUL-terminated). */
    size_t cap;         /**< Size of buf. */
    size_t len;         /**< Bytes in buf. */
    size_t stars;       /**< Stars on screen: one per code point. */
    bool overflow;      /**< Input was dropped because buf was full. */
    int esc;            /**< 0: normal, 1: after ESC, 2: in CSI/SS3. */
    char csi[8];        /**< Parameter bytes of the CSI being read. */
    size_t csi_len;     /**< Bytes in csi (extra ones are dropped). */
    bool paste;         /**< Inside a bracketed paste: Enter is a space. */
    size_t width;       /**< Terminal width in columns, 0 if unknown. */
    size_t prompt_len;  /**< Columns taken by the prompt. */
    input_echo_fn echo; /**< Where echo output goes. */
    void *echo_ctx;     /**< Passed to echo. */
} input_state_t;

/**

    @brief Start editing a line.

    @param st         The state to initialize.
    @param buf        Where the input goes.
    @param cap        Size of buf.
    @param width      Terminal width in columns, or 0 if unknown.
    @param prompt_len Columns taken by the prompt (already printed).
    @param echo       Called with the bytes to show on the terminal.
    @param echo_ctx   Passed to echo.

*/
void input_init(input_state_t *st, char *buf, size_t cap, size_t width,
                size_t prompt_len, input_echo_fn echo, void *echo_ctx);

/**

    @brief Process one byte typed by the user.

    Printable bytes are stored, and one '*' is echoed per code point.
    Backspace (DEL or Ctrl-H) removes the last code point, Ctrl-U clears the
    line, Enter finishes, Ctrl-C aborts, and Ctrl-D aborts on empty input.
    Escape sequences and other control characters are ignored; tab is kept.
    Between the bracketed paste markers (ESC [ 200 ~ and ESC [ 201 ~), line
    breaks are stored as spaces instead of finishing the line.
    Input past `cap` is dropped with a bell and sets `overflow`.

    @return What the caller should do next.

*/
input_action_t input_feed(input_state_t *st, unsigned char c);

/** @brief Result of input_read_mnemonic(). */
typedef enum {
    INPUT_READ_OK,       /**< A line was read. */
    INPUT_READ_ERROR,    /**< I/O error (errno is set). */
    INPUT_READ_ABORTED,  /**< The user aborted at the prompt. */
    INPUT_READ_TOO_LONG, /**< The line didn't fit in the buffer. */
} input_read_t;

/**

    @brief Read a mnemonic phrase.

    If stdin is a terminal, prompts on the controlling terminal and echoes
    '*' for each character typed (see input_feed()). The terminal settings
    are restored before returning, and also if SIGHUP, SIGINT or SIGTERM
    arrives meanwhile, in which case the buffer is wiped and the signal is
    raised again. Bracketed paste is enabled while prompting, so a multi-line
    paste is joined with spaces on terminals that support it. Otherwise reads
   one line from stdin, without a prompt, dropping the line ending.

    @param buf Where the phrase goes (not NUL-terminated).
    @param cap Size of buf.
    @param len Set to the number of bytes read.

    @return INPUT_READ_OK, or why no phrase was read.

*/
input_read_t input_read_mnemonic(char *buf, size_t cap, size_t *len);

#endif /* BIPS39_INPUT_H */
