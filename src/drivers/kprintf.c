#include "drivers/kprintf.h"
#include "drivers/console.h"
#include "drivers/serial.h"
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static void kputc(const char c) {
    console_putc(c);

    // keep for debugging outside of the framebuffer
    serial_write(c);
}

static void kputs(const char *s) {
    while (*s) {
        kputc(*s++);
    }
}

// print an unsigned in base "2..16" to enable formatting such as "%d, %u, %x, %p"
static void kput_uint(uint64_t value, unsigned base, bool upper) {
    const char *digits = upper ? "0123456789ABCDEF" : "0123456789abcdef";

    char buffer[64];
    int i = 0;

    if (value == 0) {
        kputc('0');
        return;
    }

    while (value > 0) {
        // least-signficant first
        buffer[i++] = digits[value % base];
        value /= base;
    }

    while (i > 0) {
        kputc(buffer[--i]);
    }
}

static void kput_int(int64_t value) {
    if (value < 0) {
        kputc('-');
        value = -value; // flip to a uint
    }

    kput_uint((uint64_t)value, 10, false);
}

void kprintf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            kputc(*p);
            continue;
        }

        p++;
        switch (*p) {
        case 'c':
            kputc((char)va_arg(args, int));
            break;
        case 's':
            kputs(va_arg(args, const char *));
            break;
        case 'd':
        case 'i':
            kput_int(va_arg(args, int));
            break;
        case 'u':
            kput_uint(va_arg(args, unsigned), 10, false);
            break;
        case 'x':
            kputs("0x");
            kput_uint(va_arg(args, unsigned), 16, false);
            break;
        case 'X':
            kputs("0x");
            kput_uint(va_arg(args, unsigned), 16, true);
            break;
        case 'p':
            kputs("0x");
            kput_uint((uint64_t)(uintptr_t)va_arg(args, void *), 16, false);
            break;
        case '%':
            kputc('%');
            break;
        case '\0':
            va_end(args);
            break;
        default:
            kputc('%');
            kputc(*p);
            break;
        }
    }
}
