/**
 * @author Aritra Mondal
 * @file time.c
 * @copyright 2025
 */

#include "time.h"
#include "vga.h"
#include <stdint.h>

/* Format rtc time and print it */
void print_time(struct rtc_time_t time, char buf[80][25], uint16_t* cursor_pos)
{
    char str[20] = { 0 };
    str[0] = (time.yr / 10) + '0';
    str[1] = (time.yr % 10) + '0';
    str[2] = '-';
    str[3] = (time.month / 10) + '0';
    str[4] = (time.month % 10) + '0';
    str[5] = '-';
    str[6] = (time.date / 10) + '0';
    str[7] = (time.date % 10) + '0';
    str[8] = ' ';
    str[9] = (time.hr / 10) + '0';
    str[10] = (time.hr % 10) + '0';
    str[11] = ':';
    str[12] = (time.min / 10) + '0';
    str[13] = (time.min % 10) + '0';
    str[14] = ':';
    str[15] = (time.sec / 10) + '0';
    str[16] = (time.sec % 10) + '0';
    puts(str, buf, cursor_pos);
}

void sleep(uint32_t sec) { }

/*  0x00      Seconds             0–59 */
/*  0x02      Minutes             0–59 */
/*  0x04      Hours               0–23 in 24-hour mode,  */
/*                                1–12 in 12-hour mode, highest bit set if pm */
/*  0x06      Weekday             1–7, Sunday = 1 */
/*  0x07      Day of Month        1–31 */
/*  0x08      Month               1–12 */
/*  0x09      Year                0–99 */

struct rtc_time_t get_rtc_time(void)
{
    struct rtc_time_t time = { 0 };

    outb((1 << 7) | 0x00, 0x70);
    time.sec = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x02, 0x70);
    time.min = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x04, 0x70);
    time.hr = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x06, 0x70);
    time.weekday = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x07, 0x70);
    time.date = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x08, 0x70);
    time.month = bcdtodec(inb(0x71));

    outb((1 << 7) | 0x09, 0x70);
    time.yr = bcdtodec(inb(0x71));

    return time;
}
