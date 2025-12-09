#include "interrupts.h"   // for input_buffer, buffer_read, buffer_write
#include "type.h"         // for u32int if needed

/* Remove and return one char from the circular buffer.
 * Returns 0 if the buffer is empty. */
char getc(void)
{
    if (buffer_read == buffer_write) {
        return 0;  // empty
    }

    char c = input_buffer[buffer_read];
    buffer_read = (buffer_read + 1) % INPUT_BUFFER_SIZE;
    return c;
}

/* Read a line (up to max-1 chars) into buffer, terminated with '\0'.
 * Uses getc() and stops when newline is seen. */
void readline(char *buffer, int max)
{
    int count = 0;

    while (1) {
        char c = getc();

        if (c == 0) {
            continue;   // no new input yet
        }

        if (c == '\n') {
            buffer[count] = '\0';
            return;
        }

        if (c == '\b') {
            if (count > 0) {
                count--;
            }
            continue;
        }

        if (count < max - 1) {
            buffer[count++] = c;
        }
        /* else: character is dropped when buffer is full */
    }
}
