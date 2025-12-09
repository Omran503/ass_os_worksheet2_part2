#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "frame_buffer.h"
#include "keyboard.h"

/* -------------------------------
   Global Circular Input Buffer
   ------------------------------- */
u8int  input_buffer[INPUT_BUFFER_SIZE];
u32int buffer_read  = 0;
u32int buffer_write = 0;

#define INTERRUPTS_DESCRIPTOR_COUNT 256
#define INTERRUPTS_KEYBOARD         33

struct IDTDescriptor idt_descriptors[INTERRUPTS_DESCRIPTOR_COUNT];
struct IDT idt;

/* -------------------------------
   IDT Setup
   ------------------------------- */
void interrupts_init_descriptor(s32int index, u32int address)
{
    idt_descriptors[index].offset_low  = (address & 0xFFFF);
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0x00;

    idt_descriptors[index].type_and_attr =
        (1 << 7) |   // Present
        (0 << 6) |   // DPL
        (0 << 5) |   // Storage Segment
        0xE;         // 32-bit interrupt gate
}

void interrupts_install_idt()
{
    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int) interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size    = sizeof(struct IDTDescriptor) * INTERRUPTS_DESCRIPTOR_COUNT;

    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Unmask IRQ1 for keyboard */
    outb(0x21, inb(0x21) & ~(1 << 1));
}


/* -------------------------------
   INTERRUPT HANDLER
   ------------------------------- */
void interrupt_handler(__attribute__((unused)) struct cpu_state cpu,
                       u32int interrupt,
                       __attribute__((unused)) struct stack_state stack)
{
    u8int input;
    u8int ascii;

    switch (interrupt)
    {
        case INTERRUPTS_KEYBOARD:

            while (inb(0x64) & 1)
            {
                input = keyboard_read_scan_code();

                if (input & 0x80)
                    continue;

                ascii = keyboard_scan_code_to_ascii(input);
                if (ascii == 0)
                    continue;

                /* Push into circular buffer */
                u32int next = (buffer_write + 1) % INPUT_BUFFER_SIZE;
                if (next != buffer_read) {
                    input_buffer[buffer_write] = ascii;
                    buffer_write = next;
                }

                /* Display on screen */
                fb_write_char(ascii, 0xF, 0x1);
            }

            pic_acknowledge(interrupt);
            break;

        default:
            break;
    }
}
