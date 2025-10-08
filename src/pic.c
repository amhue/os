/**
 * @author Aritra Mondal
 * @file pic.c
 * @copyright 2025
 */

#include "pic.h"
#include "vga.h"
#include <stdint.h>

void pic_send_eoi(uint8_t irq)
{
    if (irq >= 8)
        outb(PIC_EOI, PIC2_CMD);

    outb(PIC_EOI, PIC1_CMD);
}

void pic_disable(void)
{
    outb(0xff, PIC1_DATA);
    outb(0xff, PIC2_DATA);
}

/* Initialization Command Words */

/* Vector offset 1 for master PIC & vector offset 2 for Slave PIC */

void pic_remap(uint32_t offset1, uint32_t offset2)
{
    /*Start initializing master and slave */
    outb(ICW1_INIT | ICW1_ICW4, PIC1_CMD);
    iowait();

    outb(ICW1_INIT | ICW1_ICW4, PIC2_CMD);
    iowait();

    /* ICW2 Vector offset for master and slave */
    outb(offset1, PIC1_DATA);
    iowait();

    outb(offset2, PIC2_DATA);
    iowait();

    /* ICW3 The slave PIC is at irq2*/
    outb(1 << CASCADE_IRQ, PIC1_DATA);
    iowait();

    outb(2, PIC2_DATA);
    iowait();

    /* ICW4 PIC use 8086 mode */
    outb(ICW4_8086, PIC1_DATA);
    iowait();

    outb(ICW4_8086, PIC2_DATA);
    iowait();

    /* Enable PIC */
    outb(0, PIC1_DATA);
    outb(0, PIC2_DATA);
}

/* Disable an IRQ by masking it */
void irq_set_mask(uint8_t irq_line)
{
    uint8_t value;
    uint16_t port;

    if (irq_line < 8)
        port = PIC1_DATA;
    else {
        port = PIC2_DATA;
        irq_line -= 8;
    }
    value = inb(port) | (1 << irq_line);
    outb(value, port);
}

/* Enable an IRQ by clearing mask */
void irq_clear_mask(uint8_t irq_line)
{
    uint8_t value;
    uint16_t port;

    if (irq_line < 8)
        port = PIC1_DATA;
    else {
        port = PIC2_DATA;
        irq_line -= 8;
    }

    value = inb(port) & ~(1 << irq_line);
    outb(value, port);
}

/* Operational Command Words */

/* Returns the combined value of the cascaded PICs irq request register */
uint16_t pic_get_irr(void) { return __pic_get_irq_reg(PIC_READ_IRR); }

/* Returns the combined value of the cascaded PICs in-service register */
uint16_t pic_get_isr(void) { return __pic_get_irq_reg(PIC_READ_ISR); }

/* Spurious irq handling */
/* mov al,0x0B */
/* out PIC{1,2}_CMD, al */
/* in al,0x20           ;al = master PIC's "In Service Register" */
/* If bit 7 set irq 7 is in service */
