/**
 * @author Aritra Mondal
 * @file vga.h
 * @copyright 2025
 */

#ifndef __IO_H__
#define __IO_H__

#include <stdint.h>

#define VGA_WIDTH 80
#define VGA_HEIGHT 25

void putc(unsigned char c, unsigned char forecolor, unsigned char backcolor,
    int x, int y);
void puts(
    const char* str, char buf[VGA_WIDTH][VGA_HEIGHT], uint16_t* cursor_pos);
void putbuf(char buf[VGA_WIDTH][VGA_HEIGHT]);
void clr(char buf[VGA_WIDTH][VGA_HEIGHT]);
void enable_cursor(uint8_t cursor_start, uint8_t cursor_end);
void disable_cursor(void);
void update_cursor(uint8_t x, uint8_t y);

static __inline void __memset(void* buf, uint32_t n, char c)
{
    char* _buf = (char*)(buf);
    for (uint64_t i = 0; i < n; ++i) {
        _buf[i] = c;
    }
}

static __inline void buf_scroll(char buf[VGA_WIDTH][VGA_HEIGHT], uint32_t n)
{
    if (n >= VGA_WIDTH) {
        __memset(buf, VGA_WIDTH * VGA_HEIGHT, 0);
        return;
    }

    for (int y = 0; y < VGA_HEIGHT - n; ++y)
        for (int x = 0; x < VGA_WIDTH; ++x)
            buf[x][y] = buf[x][y + n];

    for (uint32_t i = VGA_HEIGHT - n; i < VGA_HEIGHT; ++i)
        for (int j = 0; j < VGA_WIDTH; ++j)
            buf[j][i] = ' ';
}

static __inline unsigned char inb(unsigned short int __port)
{
    unsigned char _v;

    __asm__ __volatile__("inb %w1,%0" : "=a"(_v) : "Nd"(__port));
    return _v;
}

static __inline void outb(unsigned char __value, unsigned short int __port)
{
    __asm__ __volatile__("outb %b0,%w1" : : "a"(__value), "Nd"(__port));
}

static __inline void iowait(void) { outb(0x0, 0x80); }

#endif
