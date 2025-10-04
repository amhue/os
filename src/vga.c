#include "vga.h"

void putc(unsigned char c, unsigned char forecolor, unsigned char backcolor,
    int x, int y)
{
    uint16_t attrib = (backcolor << 4) | (forecolor & 0x0F);
    volatile uint16_t* where;
    where = (volatile uint16_t*)0xB8000 + (y * 80 + x);
    *where = c | (attrib << 8);
}

void clr(char buf[80][25])
{
    memset(buf, 80 * 25, 0);
    putbuf(buf);
    update_cursor(0, 0);
}

void puts(const char* str, char buf[80][25], uint16_t* cursor_pos)
{

    int n = 0;
    for (n = 0; str[n]; ++n)
        ;

    int left = 80 * 25 - (*cursor_pos);
    int extra = n - left;

    *cursor_pos %= 80 * 25;

    int x = (*cursor_pos) % 80;
    int y = (*cursor_pos) / 80;
    if (extra < 0) {
    } else {
        buf_scroll(buf, extra / 80 + 1);
        y -= extra / 80 + 1;
    }

    for (int i = 0; i < n; ++i) {
        if (x >= 80) {
            x = -1;
            y++;
        }
        if (y >= 25)
            y = 24;
        if (str[i] == '\n') {
            ++y;
            x = 0;
            ++i;
        }
        buf[x++][y] = str[i];
    }

    putbuf(buf);

    for (int i = x; i < 80; ++i)
        putc(0, 0xf, 0x0, i, y);

    *cursor_pos = (y * 80 + (x));
    *cursor_pos = str[n - 1] == '\n' ? *cursor_pos - 1 : *cursor_pos;
    x = str[n - 1] == '\n' ? x - 1 : x;
    update_cursor(x, y);
}

void putbuf(char buf[80][25])
{
    for (int i = 0; i < 80; ++i)
        for (int j = 0; j < 25; ++j)
            putc(buf[i][j], 0xf, 0x0, i, j);
}

void enable_cursor(uint8_t cursor_start, uint8_t cursor_end)
{
    outb(0xa, 0x3d4);
    outb((inb(0x3d5) & 0xc0) | cursor_start, 0x3d5);

    outb(0xb, 0x3d4);
    outb((inb(0x3d5) & 0xe0) | cursor_start, 0x3d5);
}

void disable_cursor(void)
{
    outb(0xa, 0x3d4);
    outb(0x20, 0x3d5);
}

void update_cursor(uint8_t x, uint8_t y)
{
    uint16_t pos = y * 80 + x;
    outb(0xf, 0x3d4);
    outb((uint8_t)(pos & 0xff), 0x3d5);
    outb(0xe, 0x3d4);
    outb((uint8_t)((pos >> 8) & 0xff), 0x3d5);
}
