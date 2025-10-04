#include "interrupt.h"
#include "time.h"
#include "vga.h"
#include <stdint.h>

int main(void)
{
    idt_init();
    char buf[80][25] = { 0 };
    uint16_t cursor_pos = 0;
    clr(buf);
    enable_cursor(15, 15);
    update_cursor(0, 0);
    print_time(get_rtc_time(), buf, &cursor_pos);
    puts(" UTC\n", buf, &cursor_pos);
    puts("\n> ", buf, &cursor_pos);
    return 0;
}
