/**
 * @author Aritra Mondal
 * @file pic.h
 * @copyright 2025
 */

/* IO Ports for PIC command and data ports */

#include "vga.h"
#include <stdint.h>
#define MASTER_PIC 0x20
#define SLAVE_PIC 0xa0
#define PIC1_CMD MASTER_PIC
#define PIC2_CMD SLAVE_PIC
#define PIC1_DATA (MASTER_PIC + 0x01)
#define PIC2_DATA (SLAVE_PIC + 0x01)

#define PIC_EOI 0x20 /* End of interrupt */

void pic_send_eoi(uint8_t irq);
void pic_disable(void);

/* Initialization Command Words */

#define ICW1_ICW4 0x01 /* Indicates that ICW4 will be present */
#define ICW1_SINGLE 0x02 /* Single (cascade) mode */
#define ICW1_INTERVAL4 0x04 /* Call address interval 4 (8) */
#define ICW1_LEVEL 0x08 /* Level triggered (edge) mode */
#define ICW1_INIT 0x10 /* Initialization - required! */

#define ICW4_8086 0x01 /* 8086/88 (MCS-80/85) mode */
#define ICW4_AUTO 0x02 /* Auto (normal) EOI */
#define ICW4_BUF_SLAVE 0x08 /* Buffered mode/slave */
#define ICW4_BUF_MASTER 0x0C /* Buffered mode/master */
#define ICW4_SFNM 0x10 /* Special fully nested (not) */

#define CASCADE_IRQ 2

/* Vector offset 1 for master PIC & vector offset 2 for Slave PIC */

void pic_remap(uint32_t offset1, uint32_t offset2);
void irq_set_mask(uint8_t irq_line);
void irq_clear_mask(uint8_t irq_line);

/* Operational Command Words */

#define PIC_READ_IRR 0x0a /* OCW3 irq ready next CMD read */
#define PIC_READ_ISR 0x0b /* OCW3 irq service next CMD read */

/* Helper func */
static __inline uint16_t __pic_get_irq_reg(int ocw3)
{
    /* OCW3 to PIC CMD to get the register values.  PIC2 is chained, and
     * represents IRQs 8-15.  PIC1 is IRQs 0-7, with 2 being the chain */
    outb(ocw3, PIC1_CMD);
    outb(ocw3, PIC2_CMD);
    return (inb(PIC2_CMD) << 8) | inb(PIC1_CMD);
}

/* Returns the combined value of the cascaded PICs irq request register */
uint16_t pic_get_irr(void);

/* Returns the combined value of the cascaded PICs in-service register */
uint16_t pic_get_isr(void);

/* Spurious irq handling */
/* mov al,0x0B */
/* out PIC{1,2}_CMD, al */
/* in al,0x20           ;al = master PIC's "In Service Register" */
/* If bit 7 set irq 7 is in service */
