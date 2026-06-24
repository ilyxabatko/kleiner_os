#include "console.h"
#include "fonts/ascii_font.h"
#include "framebuffer.h"
#include <stdint.h>

typedef struct ConsoleState {
    uint32_t cursor_row; // Current row (in chars, not pixels)
    uint32_t cursor_col; // Current column
    uint32_t rows;       // Totals rows on the screen
    uint32_t columns;    // Totals columns on the screen
    uint32_t fg_colour;  // Text colour
    uint32_t bg_colour;  // Background colour
} console_state_t;

static console_state_t console_state;

void console_init() {
    uint32_t rows = fb_get_height() / FONT_HEIGHT;
    uint32_t cols = fb_get_width() / FONT_WIDTH;

    console_state.cursor_row = 0;
    console_state.cursor_col = 0; // Starting at the bottom
    console_state.rows = rows;
    console_state.columns = cols;
    console_state.fg_colour = CONSOLE_FG;
    console_state.bg_colour = CONSOLE_BG;
}

void console_putc(char c) {
    if (c == '\n') {
        console_newline();
        return;
    }

    uint32_t pixel_x = console_state.cursor_col * FONT_WIDTH;
    uint32_t pixel_y = console_state.cursor_row * FONT_HEIGHT;

    fb_draw_char(c, pixel_x, pixel_y, console_state.fg_colour);
    console_state.cursor_col++;

    if (console_state.cursor_col >= console_state.columns) {
        // warp
        console_newline();
    }
}

void console_puts(const char *s) {
    while (*s) {
        console_putc(*s);
        s++;
    }
}

void console_newline() {
    console_state.cursor_col = 0;

    if (console_state.cursor_row + 1 >= console_state.rows) {
        // at the bottom, scroll up
        fb_scroll_up(FONT_HEIGHT, console_state.bg_colour);
    } else {
        console_state.cursor_row++;
    }
}

void console_clear() {
    uint32_t fb_height = fb_get_height();
    fb_fill_rect(0, 0, fb_get_width(), fb_height, console_state.bg_colour);
    console_state.cursor_row = fb_height / FONT_HEIGHT - 1;
    console_state.cursor_col = 0;
}
