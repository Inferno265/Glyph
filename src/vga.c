#include "vga.h"
#include <stdarg.h>
#include <stddef.h>

#define WIDTH 80
#define HEIGHT 25

uint8_t foregroundg = 15;
uint8_t backgroundg = 0;
uint16_t* buffer = (uint16_t*)0xB8000;

size_t row = 0;
size_t column = 0;

// ===========================================================
// Low-level helpers
// ===========================================================

static inline uint16_t make_vga_entry(char c, uint8_t fg, uint8_t bg) {
    uint8_t attr = (bg << 4) | (fg & 0x0F);
    return (uint16_t)c | ((uint16_t)attr << 8);
}

// Small internal memmove — because no string.h
static void memmove16(uint16_t* dst, const uint16_t* src, size_t count) {
    if (dst < src) {
        for (size_t i = 0; i < count; i++)
            dst[i] = src[i];
    } else if (dst > src) {
        for (size_t i = count; i-- > 0;)
            dst[i] = src[i];
    }
}

// ===========================================================
// Core VGA routines
// ===========================================================

void set_color(uint8_t fg, uint8_t bg) {
    foregroundg = fg;
    backgroundg = bg;
}

void cls() {
    uint16_t blank = make_vga_entry(' ', foregroundg, backgroundg);
    for (size_t i = 0; i < WIDTH * HEIGHT; i++)
        buffer[i] = blank;

    row = 0;
    column = 0;
}

static void scroll_if_needed(void) {
    if (row < HEIGHT)
        return;

    // Move all lines up
    memmove16(buffer, buffer + WIDTH, (HEIGHT - 1) * WIDTH);
    // Clear last line
    uint16_t blank = make_vga_entry(' ', foregroundg, backgroundg);
    for (size_t c = 0; c < WIDTH; c++)
        buffer[(HEIGHT - 1) * WIDTH + c] = blank;

    row = HEIGHT - 1;
}

void putchar(char c) {
    if (c == '\n') {
        row++;
        column = 0;
        scroll_if_needed();
        return;
    }

    buffer[row * WIDTH + column] = make_vga_entry(c, foregroundg, backgroundg);
    column++;

    if (column >= WIDTH) {
        column = 0;
        row++;
        scroll_if_needed();
    }
}

// ===========================================================
// Higher-level text output
// ===========================================================

void print_string(const char* str) {
    while (*str)
        putchar(*str++);
}

void print_int(int value, int base) {
    char buf[32];
    char* ptr = &buf[31];
    *ptr = '\0';

    int neg = 0;
    if (value < 0 && base == 10) {
        neg = 1;
        value = -value;
    }

    do {
        int digit = value % base;
        *(--ptr) = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
        value /= base;
    } while (value);

    if (neg)
        *(--ptr) = '-';

    print_string(ptr);
}

// ===========================================================
// printf-like interface (basic)
// ===========================================================

void printf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'c': {
                    char c = (char)va_arg(args, int);
                    putchar(c);
                    break;
                }
                case 's': {
                    const char* s = va_arg(args, const char*);
                    print_string(s);
                    break;
                }
                case 'd': {
                    int v = va_arg(args, int);
                    print_int(v, 10);
                    break;
                }
                case 'x': {
                    int v = va_arg(args, int);
                    print_int(v, 16);
                    break;
                }
                case '%': {
                    putchar('%');
                    break;
                }
                default: {
                    putchar('%');
                    putchar(*fmt);
                    break;
                }
            }
        } else {
            putchar(*fmt);
        }
        fmt++;
    }

    va_end(args);
}
