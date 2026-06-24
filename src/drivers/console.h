#ifndef CONSOLE_H
#define CONSOLE_H

#define CONSOLE_BG 0x001E1E1E
#define CONSOLE_FG 0x00D4D4D4

// Calculate dimensions, clear screen, reset cursor
void console_init(void);

// Draw one character, advance cursor
void console_putc(char c);

// Draw string (loop over putc)
void console_puts(const char *s);

// Move everything one line above, advance cursor to a new line
void console_newline(void);

// Fill screen with the background, reset cursor
void console_clear(void);

#endif
