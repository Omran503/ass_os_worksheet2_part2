#ifndef INCLUDE_FRAME_BUFFER_H
#define INCLUDE_FRAME_BUFFER_H

#include <stdint.h>

/* Framebuffer constants */
#define FB_ADDRESS 0x000B8000
#define FB_ROWS    25
#define FB_COLS    80

/* Public API (exported to the kernel and other drivers) */
void fb_write_char(char c, uint8_t fg, uint8_t bg);
void fb_write_string(const char *str, uint8_t fg, uint8_t bg);
void fb_move_cursor(uint16_t x, uint16_t y);
void fb_clear(uint8_t bg);
void fb_scroll();
void fb_write_number(int number, uint8_t fg, uint8_t bg);

#endif /* INCLUDE_FRAME_BUFFER_H */
