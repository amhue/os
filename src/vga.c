/**
 * @author Aritra Mondal
 * @file vga.c
 * @copyright 2025
 */

#include "vga.h"

/* Put character on x, y coordinate (Does not update buffer)*/
void putc(unsigned char c, unsigned char forecolor, unsigned char backcolor,
    int x, int y)
{
    uint16_t attrib = (backcolor << 4) | (forecolor & 0x0F);
    volatile uint16_t* where;
    where = (volatile uint16_t*)0xB8000 + (y * VGA_WIDTH + x);
    *where = c | (attrib << 8);
}

/* Clear the buffer and print it */
void clr(char buf[VGA_WIDTH][VGA_HEIGHT])
{
    __memset(buf, VGA_WIDTH * VGA_HEIGHT, 0);
    putbuf(buf);
    update_cursor(0, 0);
}

/* Print a string and update the buffer */
void puts(
    const char* str, char buf[VGA_WIDTH][VGA_HEIGHT], uint16_t* cursor_pos)
{
    /* strlen */
    int n = 0;
    for (n = 0; str[n]; ++n)
        ;

    int left = VGA_WIDTH * VGA_HEIGHT
        - (*cursor_pos); /* The amount of characters that can be printed without
                            scrolling */
    int extra = n - left; /* the extra chracters that need to be scrolled for */

    *cursor_pos %= VGA_WIDTH * VGA_HEIGHT;

    /* get x, y from cursor position */
    int x = (*cursor_pos) % VGA_WIDTH;
    int y = (*cursor_pos) / VGA_WIDTH;

    if (extra > 0) {
        buf_scroll(buf, extra / VGA_WIDTH + 1);
        y -= extra / VGA_WIDTH + 1;
    }

    /* Put chracters on the buffer */
    for (int i = 0; i < n; ++i) {
        if (x >= VGA_WIDTH) {
            x = -1;
            y++;
        }

        if (y >= VGA_HEIGHT)
            y = 24;

        if (str[i] == '\n') { /* Newline character handling */
            if (y == VGA_HEIGHT - 1) { /* When on last line put cursor on last
                                          line and scroll */
                y--;
                buf_scroll(buf, 1);
            }

            ++y;
            x = 0;
            ++i;

        } else if (str[i] == '\t') { /* Tab chracter handling */
            int next_tab_stop = (x + 4) & ~3; /* Copied */

            if (next_tab_stop >= VGA_WIDTH) {
                next_tab_stop -= VGA_WIDTH;
                if (y == VGA_HEIGHT - 1)
                    buf_scroll(buf, 1);
                else
                    ++y;
            }

            x = next_tab_stop;
            ++i;
        }

        buf[x++][y] = str[i];
    }

    putbuf(buf); /* Print out the buffer */

    *cursor_pos = (y * VGA_WIDTH + (x));
    *cursor_pos = str[n - 1] == '\n' ? *cursor_pos - 1 : *cursor_pos;
    x = str[n - 1] == '\n'
        ? x - 1
        : x; /* for when the last character of the string was `\n' */
    update_cursor(x, y);
}

/* Prints the current buffer */
void putbuf(char buf[VGA_WIDTH][VGA_HEIGHT])
{
    for (int i = 0; i < VGA_WIDTH; ++i)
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

/* Moves cursor to (x, y) */
void update_cursor(uint8_t x, uint8_t y)
{
    uint16_t pos = y * VGA_WIDTH + x;
    outb(0xf, 0x3d4);
    outb((uint8_t)(pos & 0xff), 0x3d5);
    outb(0xe, 0x3d4);
    outb((uint8_t)((pos >> 8) & 0xff), 0x3d5);
}
