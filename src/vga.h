#ifndef VGA_H
#define VGA_H
#include <stdint.h>
#include <stddef.h>
#include <stdarg.h>

void cls();

void set_color(uint8_t foreground, uint8_t background);

void printf(const char* format, ...);

void putchar(char c);


#endif // VGA_H
