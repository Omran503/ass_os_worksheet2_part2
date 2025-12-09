#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "frame_buffer.h"
#include "keyboard.h"

#define INTERRUPTS_DESCRIPTOR_COUNT 256 
#define INTERRUPTS_KEYBOARD 33 
#define INPUT_BUFFER_SIZE 256

u8int input_buffer[INPUT_BUFFER_SIZE];
u8int buffer_index = 0;
 
struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

/* Optional: if we want to track display position manually */
u32int BUFFER_COUNT = 0;

void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF; // offset bits 16..31
    idt_descriptors[index].offset_low  = (address & 0xFFFF);       // offset bits 0..15

    idt_descriptors[index].segment_selector = 0x08; // Code segment selector in GDT.
    idt_descriptors[index].reserved         = 0x00; // Reserved.

    /*
       Bit:     | 31              16 | 15 | 14 13 | 12 | 11     10 9 8   | 7 6 5 | 4 3 2 1 0 |
       Content: | offset high        | P  | DPL   | S  | D and  GateType | 0 0 0 | reserved

       P   If the handler is present in memory (1 = present, 0 = not present).
       DPL Descriptor privilege level (0–3).
       S   Storage segment. Set to 0 for interrupt gates.
       D   Size of gate (1 = 32 bits, 0 = 16 bits).
    */
    idt_descriptors[index].type_and_attr =
        (0x01 << 7) |        // P = 1 (present)
        (0x00 << 6) |        // DPL = 0
        (0x00 << 5) |        // S = 0 (interrupt gate)
        0xE;                 // 0b1110 = 32-bit interrupt gate
}

void interrupts_install_idt()
{
    /* Install keyboard interrupt descriptor (33) */
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int) interrupt_handler_33);

    idt.address = (s32int) &idt_descriptors;
    idt.size    = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT;

    load_idt((s32int) &idt);

    /* Remap PIC so hardware IRQs don't overlap CPU exceptions */
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Unmask keyboard interrupt (IRQ1 on the master PIC) */
    outb(0x21, inb(0x21) & ~(1 << 1));
}


/* Interrupt handlers ********************************************************/

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack)
{
    u8int input;
    u8int ascii;

    switch (interrupt) {

        case INTERRUPTS_KEYBOARD:

            /* While keyboard controller has data available */
            while (inb(0x64) & 1) {

                input = keyboard_read_scan_code();

                /* Ignore break codes (key releases) */
                if (input & 0x80)
                    continue;

                /* Convert to ASCII */
                ascii = keyboard_scan_code_to_ascii(input);
                if (ascii == 0)
                    continue;

                /* BACKSPACE */
                if (ascii == '\b') {
                    fb_write_char('\b', 0xF, 0x1);
                }
                /* ENTER */
                else if (ascii == '\n') {
                    fb_write_char('\n', 0xF, 0x1);
                }
                /* REGULAR CHARACTER */
                else {
                    fb_write_char(ascii, 0xF, 0x1);
                }
            }

            pic_acknowledge(interrupt);
            break;

        default:
            break;
    }
}
