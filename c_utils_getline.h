/*
 * Copyright (C) 2026  gosti37
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef C_UTILS_GETLINE_H
#define C_UTILS_GETLINE_H

#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <sys/types.h>

/*A struct type that holds the properties of a getline_t that is used to get
 *input. The input can be directly reached as the example below:

 * getline_t *g = getline_new();
 * printf("%s\n", g->data);
*/

typedef struct {
    char *data;
    size_t len;
    size_t cap;
    size_t cursor;
    bool echo;
} getline_t;

int getline_init(void);
void getline_make_visible(getline_t *g);
void getline_make_invisible(getline_t *g);
getline_t *getline_new(void);
ssize_t getline_prompt(getline_t *g, const char *prompt);
void getline_delete(getline_t *g);
void getline_close(void);

#endif // C_UTILS_GETLINE_H

#ifdef C_UTILS_GETLINE_IMPLEMENTATION

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

static struct termios getline_term, getline_orig;
static struct winsize ws;

static int getline_utf8_decode(const unsigned char *s, size_t len,
                               uint32_t *cp) {
    if (!len)
        return 0;

    unsigned char b0 = s[0];
    int n;
    uint32_t c, min;

    if (b0 < 0x80) {
        *cp = b0;
        return 1;
    } else if ((b0 & 0xE0) == 0xC0) {
        n = 2;
        c = b0 & 0x1F;
        min = 0x80;
    } else if ((b0 & 0xF0) == 0xE0) {
        n = 3;
        c = b0 & 0x0F;
        min = 0x800;
    } else if ((b0 & 0xF8) == 0XF0) {
        n = 4;
        c = b0 & 0x07;
        min = 0x10000;
    } else
        return 0;

    if (len < (size_t)n)
        return 0;

    for (int i = 1; i < n; i++) {
        if ((s[i] & 0xC0) != 0x80)
            return 0;
        c = (c << 6) | (s[i] & 0x3F);
    }

    if (c < min)
        return 0;
    if (c > 0x10FFFF || (c >= 0xD800 && c <= 0xDFFF))
        return 0;

    *cp = c;
    return n;
}

static size_t last_row = 0;

static void getline_redraw(const getline_t *g, size_t prompt_len) {
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    if (last_row)
        fprintf(stdout, "\x1b[%zuA", last_row);

    fprintf(stdout, "\x1b[%zuG\x1b[J", prompt_len + 1);

    last_row = 0;

    if (g->echo) {
        fwrite(g->data, 1, g->len, stdout);

        size_t pos = prompt_len;
        size_t end = prompt_len;

        for (size_t i = 0; i < g->len; i++)
            if ((g->data[i] & 0xC0) != 0x80) {
                end++;
                if (i < g->cursor)
                    pos++;
            }

        if (end % ws.ws_col == 0)
            fputs("\r\n", stdout);

        last_row = pos / ws.ws_col;

        if (end / ws.ws_col > last_row)
            fprintf(stdout, "\x1b[%zuA", end / ws.ws_col - last_row);
        fprintf(stdout, "\x1b[%zuG", pos % ws.ws_col + 1);
    }
    fflush(stdout);
}

/*Prepares the terminal to get raw bytes, echoes by default.*/

int getline_init(void) {
    if (!isatty(STDIN_FILENO)) {
        fprintf(stderr, "stdin is not a terminal\n");
        return -1;
    }
    if (tcgetattr(STDIN_FILENO, &getline_orig) == -1) {
        fprintf(stderr, "couldn't get attributes for getline_terminal\n");
        return -1;
    }

    getline_term = getline_orig;

    getline_term.c_lflag &= ~(ICANON | ECHO);
    getline_term.c_cc[VMIN] = 0;
    getline_term.c_cc[VTIME] = 1;

    tcsetattr(STDIN_FILENO, TCSAFLUSH, &getline_term);

    return 0;
}

/*Makes the input echoing.*/

void getline_make_visible(getline_t *g) { g->echo = true; }

/*Makes the input non-echoing.*/

void getline_make_invisible(getline_t *g) { g->echo = false; }

/*Allocates a new getline_t object will hold information like current data,
 * cursor position, length etc.*/

getline_t *getline_new(void) {
    getline_t *g = (getline_t *)malloc(sizeof *g);
    if (!g)
        return NULL;
    g->cap = 128;
    g->cursor = 0;
    g->len = 0;
    g->data = (char *)malloc(g->cap * sizeof(char));
    if (!g->data) {
        free(g);
        return NULL;
    }
    g->data[0] = '\0';
    g->echo = true;
    return g;
}

/*Prompts the user for input. Returns the length of the input.*/

ssize_t getline_prompt(getline_t *g, const char *prompt) {
    size_t prompt_len = 0;
    if (prompt) {
        for (const char *p = prompt; *p; p++)
            if (((unsigned char)*p & 0xC0) != 0x80)
                prompt_len++;
        fputs(prompt, stdout);
        fflush(stdout);
    }

    g->len = 0;
    g->cursor = 0;
    g->data[0] = '\0';

    for (;;) {
        unsigned char c;
        ssize_t n = read(STDIN_FILENO, &c, 1);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (n == 0)
            continue;

        if (c == '\n' || c == '\r') {
            putchar('\n');
            fflush(stdout);
            break;
        }
        if (c == 4) {
            if (g->len == 0)
                return -1;
            continue;
        }
        if (c == 127 || c == 8) {
            if (g->cursor > 0) {
                size_t start = g->cursor;
                do {
                    start--;
                } while (start > 0 && (g->data[start] & 0xC0) == 0x80);

                memmove(g->data + start, g->data + g->cursor,
                        g->len - g->cursor);
                g->len -= g->cursor - start;
                g->cursor = start;
                getline_redraw(g, prompt_len);
            }
            continue;
        }
        if (c == 21) { // ctrl-u
            memmove(g->data, g->data + g->cursor, g->len - g->cursor);
            g->len -= g->cursor;
            g->cursor = 0;
            getline_redraw(g, prompt_len);
            continue;
        }
        if (c == 27) {
            unsigned char seq;
            unsigned char key;

            if (read(STDIN_FILENO, &seq, 1) == 1 &&
                (seq == '[' || seq == 'O')) {
                if (read(STDIN_FILENO, &key, 1)) {
                    switch (key) {
                    case 'A': // up
                        break;
                    case 'B': // down
                        break;
                    case 'C': // right
                        if (g->cursor < g->len)
                            do {
                                g->cursor++;
                            } while (g->cursor < g->len &&
                                     (g->data[g->cursor] & 0xC0) == 0x80);
                        break;
                    case 'D': // left
                        if (g->cursor > 0)
                            do {
                                g->cursor--;
                            } while (g->cursor > 0 &&
                                     (g->data[g->cursor] & 0xC0) == 0x80);
                        break;
                    case 'H':
                        g->cursor = 0;
                        break;
                    case 'F':
                        g->cursor = g->len;
                        break;
                    case '3': {
                        unsigned char tilde;
                        if (read(STDIN_FILENO, &tilde, 1) == 1 &&
                            tilde == '~' && g->cursor < g->len) {
                            size_t end = g->cursor;
                            do {
                                end++;
                            } while (end < g->len &&
                                     (g->data[end] & 0xC0) == 0x80);

                            memmove(g->data + g->cursor, g->data + end,
                                    g->len - end);
                            g->len -= end - g->cursor;
                        }
                        break;
                    }
                    default:
                        break;
                    }
                    getline_redraw(g, prompt_len);
                }
                continue;
            }
        }

        if (c < 32)
            continue;

        unsigned char seq[4];
        int it = 1;
        seq[0] = c;

        if (c >= 0x80) {
            // the lead byte tells us how many bytes this character has
            it = ((c & 0xE0) == 0xC0)   ? 2
                 : ((c & 0xF0) == 0xE0) ? 3
                 : ((c & 0xF8) == 0xF0) ? 4
                                        : 0;
            if (it == 0)
                continue;

            for (int i = 1; i < it; i++)
                if (read(STDIN_FILENO, &seq[i], 1) != 1) {
                    it = 0;
                    break;
                }

            uint32_t cp;
            if (it == 0 || getline_utf8_decode(seq, it, &cp) == 0)
                continue; // malformed input: drop it
        }

        while (g->len + it + 1 > g->cap) {
            char *tmp = (char *)realloc(g->data, g->cap * 2);
            if (!tmp)
                return -1;
            g->data = tmp;
            g->cap *= 2;
        }

        memmove(g->data + g->cursor + it, g->data + g->cursor,
                g->len - g->cursor);
        memcpy(g->data + g->cursor, seq, it);
        g->cursor += it;
        g->len += it;
        getline_redraw(g, prompt_len);
    }

    g->data[g->len] = '\0';
    return (ssize_t)g->len;
}

/*Frees the allocated getline_t object.*/

void getline_delete(getline_t *g) {
    if (!g)
        return;

    free(g->data);
    free(g);
}

/*Returns the terminal to the state before.*/

void getline_close(void) { tcsetattr(STDIN_FILENO, TCSAFLUSH, &getline_orig); }

#endif // C_UTILS_GETLINE_IMPLEMENTATION
