/**
 * @author Aritra Mondal
 * @file time.h
 * @copyright 2025
 */

#ifndef __TIME_H__
#define __TIME_H__

#include <stdint.h>

/* BCD to Decimal convertion */
static __inline uint32_t bcdtodec(uint32_t n)
{
    return (n / 16 * 10) + (n % 16);
}

/* #include <sys/io.h> */

struct rtc_time_t {
    uint8_t sec;
    uint8_t min;
    uint8_t hr;

    uint8_t weekday;
    uint8_t date;
    uint8_t month;
    uint8_t yr;
};

struct rtc_time_t get_rtc_time(void);
void print_time(struct rtc_time_t time, char buf[80][25], uint16_t* cursor_pos);

#endif
