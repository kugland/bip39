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
    Input past `cap` is dropped with a bell and sets `overflow`.

    @return What the caller should do next.

*/
input_action_t input_feed(input_state_t *st, unsigned char c);

#endif /* BIPS39_INPUT_H */
