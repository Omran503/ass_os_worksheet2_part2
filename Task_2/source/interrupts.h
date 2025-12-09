#ifndef INCLUDE_INTERRUPTS_H
#define INCLUDE_INTERRUPTS_H

#include "type.h"

/* =
   IDT Structures
   = */
struct IDT 
{
    u16int size;
    u32int address;
} __attribute__((packed));

struct IDTDescriptor {
    u16int offset_low;
    u16int segment_selector;
    u8int  reserved;
    u8int  type_and_attr;
    u16int offset_high;
} __attribute__((packed));


/* =
   Interrupt API
   = */
void interrupts_install_idt();
void load_idt(u32int idt_address);

void interrupt_handler_33();
void interrupt_handler_14();

struct cpu_state {
    u32int eax, ebx, ecx, edx;
    u32int ebp, esi, edi;
} __attribute__((packed));

struct stack_state {
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack);


/* =
   TASK 2: Input Buffer API
   = */
#define INPUT_BUFFER_SIZE 256

extern u8int  input_buffer[INPUT_BUFFER_SIZE];
extern u32int buffer_read;
extern u32int buffer_write;


#endif /* INCLUDE_INTERRUPTS_H */
