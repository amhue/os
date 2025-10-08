/**
 * @author Aritra Mondal
 * @file interrupt.h
 * @copyright 2025
 */

#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__
#include <stdint.h>

void idt_init(void);
struct interrupt_frame {
    uint32_t ip;
    uint32_t cs;
    uint32_t flags;
    uint32_t sp;
    uint32_t ss;
};
#endif
