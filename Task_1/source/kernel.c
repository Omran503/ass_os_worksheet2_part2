 #include <stdint.h>

/* Driver headers (located in drivers/) */
#include "interrupts.h"
#include "keyboard.h"
#include "pic.h"
#include "io.h"
#include "type.h"
#include "hardware_interrupt_enabler.h"

/* Framebuffer API (from Part 1) */
extern void fb_write_string(const char *str, uint8_t fg, uint8_t bg);
extern void fb_clear(uint8_t bg);
extern void fb_move_cursor(uint16_t x, uint16_t y);
extern void fb_write_number(int number, uint8_t fg, uint8_t bg);

void main() {
    fb_clear(0x1);  // Blue background

    fb_write_string("TinyOS - Worksheet 2 Task 1 (Interrupts & Keyboard Input)\n",
                    0xF, 0x1);

    fb_write_string("Installing IDT and PIC...\n", 0xA, 0x1);

    interrupts_install_idt();
    fb_write_string("IDT installed!\n", 0xA, 0x1);

    enable_hardware_interrupts();
    fb_write_string("Hardware interrupts enabled.\n", 0xA, 0x1);

    fb_write_string("-----------------------------------------------\n", 0xF, 0x1);
    fb_write_string("Keyboard Test: Start typing below.\n", 0xF, 0x1);
    fb_write_string("-----------------------------------------------\n", 0xF, 0x1);

    while (1) {
        __asm__ __volatile__("hlt");
    }
}
