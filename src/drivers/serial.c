#include "serial.h"
#include "arch/x86_64/io.h"

int serial_init() {
    outb(PORT + 1, 0x00); // Disable all interrupts
    outb(PORT + 3, 0x80); // Enable DLAB (set baud rate divisor)
    outb(PORT + 0, 0x03); // Set divisor to 3 (lo byte) 38400 baud
    outb(PORT + 1, 0x00); // (hi baud)
    outb(PORT + 3, 0x03); // 8 bits, no parity, one stop bit (8N1 line protocol)
    outb(PORT + 2, 0xC7); // Enable FIFO, clear them, with 14 byte threshold
    outb(PORT + 4, 0x0B); // IRQs enabled, RTS/DSR set
    outb(PORT + 4, 0x1E); // Set in loopback mode, test the serial chip
    outb(PORT + 0, 0xAE); // Test serial chip (send byte 0xAE and check if
                          // serial returns same byte)

    // Check if serial is faulty (not the same byte as we sent)
    if (inb(PORT + 0) != 0xAE) {
        return 1;
    }

    // If serail port is not faulty, set it in the normal operation mode
    // (not-loopback with IRQs enabled and OUT#1 and OUT#2 bits enabled)
    outb(PORT + 4, 0x0F);

    return 0;
}

// Isolate the first Line Status Register bit (data readiness bit) and see if
// the value is ready
int serial_received() { return inb(PORT + 5) & 1; }

char serial_read() {
    while (serial_received() == 0)
        ;

    return inb(PORT);
}

// Check if the holding register is empty (if the bit is set)
int is_transmit_empty() { return inb(PORT + 5) & 0x20; }

void serial_write(char c) {
    while (is_transmit_empty() == 0)
        ;

    outb(PORT, c);
}

void serial_print(const char *s) {
    // While it's not a null-terminator in the stirng ('\0')
    while (*s) {
        // deref a character, then increment the pointer
        serial_write(*s++);
    }
}
