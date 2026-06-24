#include "framebuffer.h"
#include "boot/limine.h"
#include "drivers/serial.h"
#include "fonts/ascii_font.h"
#include "lib/mem.h"
#include <stddef.h>
#include <stdint.h>

typedef struct FramebufferState {
    uint32_t *address;
    uint32_t width;
    uint32_t height;
    uint32_t pitch; // bytes per row
    uint32_t bpp;   // bits per pixel
} framebuffer_state_t;

static framebuffer_state_t framebuffer_state;

int fb_init() {
    struct limine_framebuffer *framebuffer = limine_get_framebuffer();
    if (framebuffer == NULL)
        return 1;

    framebuffer_state.address = framebuffer->address;
    framebuffer_state.width = framebuffer->width;
    framebuffer_state.height = framebuffer->height;
    framebuffer_state.pitch = framebuffer->pitch;

    return 0;
}

uint32_t fb_get_width() { return framebuffer_state.width; }

uint32_t fb_get_height() { return framebuffer_state.height; }

int fb_pixel_fits(uint32_t x, uint32_t y) {
    if (x >= framebuffer_state.width || y >= framebuffer_state.height) {
        serial_print("Pixel to put is out of bounds!");
        return 1;
    }

    return 0;
}

void fb_put_pixel(uint32_t x, uint32_t y, uint32_t colour) {
    if (fb_pixel_fits(x, y) != 0) {
        return;
    }

    uint32_t *pixel = (uint32_t *)((uint8_t *)framebuffer_state.address +
                                   y * framebuffer_state.pitch + x * BYTES_PER_PIXEL);
    *pixel = colour;
}

void fb_fill_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t colour) {
    if (fb_pixel_fits(x, y) != 0) {
        return;
    }

    // clamp dimensions to screen edge
    if (x + width > framebuffer_state.width) {
        width = framebuffer_state.width - x;
    }

    if (y + height > framebuffer_state.height) {
        height = framebuffer_state.height - y;
    }

    // calcualte starting address only once
    uint8_t *row =
        (uint8_t *)framebuffer_state.address + y * framebuffer_state.pitch + x * BYTES_PER_PIXEL;

    for (uint32_t i = 0; i < height; i++) {
        uint32_t *pixel = (uint32_t *)row;

        for (uint32_t j = 0; j < width; j++) {
            *pixel++ = colour; // write and advance the pointer
        }

        row += framebuffer_state.pitch; // move to the next row
    }
}

void fb_draw_char(char c, uint32_t x, uint32_t y, uint32_t colour) {
    int char_index = (unsigned char)c * 64; // Starting index for this char in my ascii chars array

    for (int row = 0; row < FONT_WIDTH; row++) {
        for (int col = 0; col < FONT_HEIGHT; col++) {
            if (font[char_index + row * 8 + col] != 0) {
                fb_put_pixel(x + col, y + row, colour);
            }
        }
    }
}

void fb_scroll_up(uint32_t pixel_rows, uint32_t bg_colour) {
    uint32_t height = framebuffer_state.height;
    uint32_t pitch = framebuffer_state.pitch;

    if (pixel_rows >= height) {
        // scrolling past the screen, just clear
        fb_fill_rect(0, 0, framebuffer_state.width, height, bg_colour);
        return;
    }

    uint8_t *base = (uint8_t *)framebuffer_state.address;
    memmove(base, base + pixel_rows * pitch, (height - pixel_rows) * pitch);

    // clear the line at the bottom
    fb_fill_rect(0, height - pixel_rows, framebuffer_state.width, pixel_rows, bg_colour);
}
