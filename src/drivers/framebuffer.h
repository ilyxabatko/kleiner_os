#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define BYTES_PER_PIXEL 4 // assume we have 32 bits per pixel

#include <stdint.h>

// Gets a framebuffer address and stores it locally
int fb_init(void);

// Draw a pixel
void fb_put_pixel(uint32_t x, uint32_t y, uint32_t colour);

// Draw and fill a rectangle
void fb_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t colour);

// Check if a pixel fits
int fb_pixel_fits(uint32_t x, uint32_t y);

// Draw a character
void fb_draw_char(char c, uint32_t x, uint32_t y, uint32_t colour);

// "Scroll" the framebuffer up
void fb_scroll_up(uint32_t pixel_rows, uint32_t bg_colour);

// Get framebuffer dimensions
uint32_t fb_get_width(void);
uint32_t fb_get_height(void);

#endif
