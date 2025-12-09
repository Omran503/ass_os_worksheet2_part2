#include <stdint.h>

/* OS internal headers (all in source/) */
#include "interrupts.h"
#include "keyboard.h"
#include "pic.h"
#include "io.h"
#include "type.h"
#include "hardware_interrupt_enabler.h"
#include "frame_buffer.h"
#include "input.h"

void main() {
    /* Clear screen with blue background */
    fb_clear(0x1);

    fb_write_string("TinyOS - Worksheet 2 Task 2 (Interrupts & Keyboard Input)\n",
                    0xF, 0x1);

    fb_write_string("Installing IDT and PIC...\n", 0xA, 0x1);

    /* Install IDT + remap PIC + unmask IRQ1 */
    interrupts_install_idt();
    fb_write_string("IDT installed!\n", 0xA, 0x1);

    /* Enable CPU interrupts (sti) */
    enable_hardware_interrupts();
    fb_write_string("Hardware interrupts enabled.\n", 0xA, 0x1);

    fb_write_string("-----------------------------------------------\n", 0xF, 0x1);
    fb_write_string("Keyboard Test: Start typing below.\n", 0xF, 0x1);
    fb_write_string("-----------------------------------------------\n", 0xF, 0x1);

    // let us test readline)
    char buffer[128];
    fb_write_string("\nEnter a line: ", 0xF, 0x1);
    readline(buffer, sizeof(buffer));
    fb_write_string("\nYou entered: ", 0xF, 0x1);
    fb_write_string(buffer, 0xF, 0x1);

    /* Halt until next interrupt */
    while (1) {
        __asm__ __volatile__("hlt");
    }
}
