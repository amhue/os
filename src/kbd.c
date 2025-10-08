/**
 * @author Aritra Mondal
 * @file kbd.c
 * @copyright 2025
 */

#include "kbd.h"
#include "interrupt.h"
#include "pic.h"
#include "vga.h"
#include <stdbool.h>
#include <stdint.h>

extern char buf[80][25]; /* VGA text buffer */
extern uint16_t cursor_pos; /* Current cursor position */

struct scancode_t {
    bool is_printable;
    char c;
    char shift_c;
};

/* For if any modifier keys are down */
static bool shift_pressed = false;
static bool ctrl_pressed = false;
static bool alt_pressed = false;

/* Keyboard IRQ handler */
__attribute__((no_caller_saved_registers)) void kbd_irq_handler(void)
{
    struct scancode_t scancodes[128] = {
        [KEY_RESERVED] = { 0 },
        [KEY_ESC] = { 0 },
        [KEY_1] = { 1, '1', '!' },
        [KEY_2] = { 1, '2', '@' },
        [KEY_3] = { 1, '3', '#' },
        [KEY_4] = { 1, '4', '$' },
        [KEY_5] = { 1, '5', '%' },
        [KEY_6] = { 1, '6', '^' },
        [KEY_7] = { 1, '7', '&' },
        [KEY_8] = { 1, '8', '*' },
        [KEY_9] = { 1, '9', '(' },
        [KEY_0] = { 1, '0', ')' },
        [KEY_MINUS] = { 1, '-', '_' },
        [KEY_EQUAL] = { 1, '=', '+' },
        [KEY_BACKSPACE] = { 1, '\b', 0 },
        [KEY_TAB] = { 1, '\t', 0 },
        [KEY_Q] = { 1, 'q', 'Q' },
        [KEY_W] = { 1, 'w', 'W' },
        [KEY_E] = { 1, 'e', 'E' },
        [KEY_R] = { 1, 'r', 'R' },
        [KEY_T] = { 1, 't', 'T' },
        [KEY_Y] = { 1, 'y', 'Y' },
        [KEY_U] = { 1, 'u', 'U' },
        [KEY_I] = { 1, 'i', 'I' },
        [KEY_O] = { 1, 'o', 'O' },
        [KEY_P] = { 1, 'p', 'P' },
        [KEY_LEFTBRACE] = { 1, '[', '{' },
        [KEY_RIGHTBRACE] = { 1, ']', '}' },
        [KEY_BACKSLASH] = { 1, '\\', '|' },
        [KEY_CAPSLOCK] = { 0 },
        [KEY_A] = { 1, 'a', 'A' },
        [KEY_S] = { 1, 's', 'S' },
        [KEY_D] = { 1, 'd', 'D' },
        [KEY_F] = { 1, 'f', 'F' },
        [KEY_G] = { 1, 'g', 'G' },
        [KEY_H] = { 1, 'h', 'H' },
        [KEY_J] = { 1, 'j', 'J' },
        [KEY_K] = { 1, 'k', 'K' },
        [KEY_L] = { 1, 'l', 'L' },
        [KEY_SEMICOLON] = { 1, ';', ':' },
        [KEY_APOSTROPHE] = { 1, '\'', '"' },
        [KEY_ENTER] = { 1, '\n', 0 },
        [KEY_GRAVE] = { 1, '`', '~' },
        [KEY_LEFTSHIFT] = { 0 },
        [KEY_Z] = { 1, 'z', 'Z' },
        [KEY_X] = { 1, 'x', 'X' },
        [KEY_C] = { 1, 'c', 'C' },
        [KEY_V] = { 1, 'v', 'V' },
        [KEY_B] = { 1, 'b', 'B' },
        [KEY_N] = { 1, 'n', 'N' },
        [KEY_M] = { 1, 'm', 'M' },
        [KEY_COMMA] = { 1, ',', '<' },
        [KEY_DOT] = { 1, '.', '>' },
        [KEY_SLASH] = { 1, '/', '?' },
        [KEY_RIGHTSHIFT] = { 0 },
        [KEY_LEFTCTRL] = { 0 },
        [KEY_LEFTMETA] = { 0 },
        [KEY_LEFTALT] = { 0 },
        [KEY_SPACE] = { 1, ' ', 0 },
        [KEY_RIGHTMETA] = { 0 },
        [KEY_RIGHTALT] = { 0 },
        [KEY_RIGHTCTRL] = { 0 },
    };

    volatile uint8_t scancode = inb(0x60);

    /* Update shift key status */
    if (scancode == KEY_LEFTSHIFT || scancode == KEY_RIGHTSHIFT)
        shift_pressed = true;
    else if (scancode == KEY_LEFTSHIFT + 0x80
        || scancode == KEY_RIGHTSHIFT + 0x80)
        shift_pressed = false;

    if (scancode & 0x80)
        return;

    /* Set c to character */
    char c[] = {
        shift_pressed ? scancodes[scancode].shift_c : scancodes[scancode].c,
        0,
    };
    puts(c, buf, &cursor_pos); /* Put the character on VGA display */
}
