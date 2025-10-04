#ifndef __IO_H__
#define __IO_H__

#include <stdint.h>

void putc(unsigned char c, unsigned char forecolor, unsigned char backcolor,
    int x, int y);
void puts(const char* str, char buf[80][25], uint16_t* cursor_pos);
void putbuf(char buf[80][25]);
void clr(char buf[80][25]);
void enable_cursor(uint8_t cursor_start, uint8_t cursor_end);
void disable_cursor(void);
void update_cursor(uint8_t x, uint8_t y);

static inline void memset(void* buf, uint32_t n, char c)
{
    char* _buf = (char*)(buf);
    for (uint64_t i = 0; i < n; ++i) {
        _buf[i] = c;
    }
}

static inline void buf_scroll(char buf[80][25], uint32_t n)
{
    if (n >= 80) {
        memset(buf, 80 * 25, 0);
        return;
    }

    for (uint32_t i = 0; i < 80 - n; ++i) {
        for (int j = 0; j < 25; ++j) {
            buf[i][j] = buf[i + n][j];
        }
    }

    for (uint32_t i = 80 - 25; i < 25; ++i)
        memset(buf[i], 25, 0);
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

#endif
