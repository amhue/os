/**
 * @author Aritra Mondal
 * @file main.c
 * @copyright 2025
 */

#include "interrupt.h"
#include "pic.h"
#include "time.h"
#include "vga.h"
#include <stdint.h>

char buf[80][25] = { 0 };
uint16_t cursor_pos = 0;

int main(void)
{
    idt_init();
    pic_remap(0x20, 0x28); /* Master PIC offset=0x20, Slave PIC offset=0x28 */

    clr(buf);
    enable_cursor(15, 15);
    update_cursor(0, 0);
    print_time(get_rtc_time(), buf, &cursor_pos);
    puts(" UTC\n", buf, &cursor_pos);
    puts("\n> ", buf, &cursor_pos);
    return 0;
}
