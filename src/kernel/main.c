#include "arch/x86_64/cpu.h"
#include "boot/limine.h"
#include "drivers/console.h"
#include "drivers/framebuffer.h"
#include "drivers/kprintf.h"
#include "drivers/serial.h"
#include <include/limine.h>
#include <stdbool.h>
#include <stdint.h>

// Kernel's entrypoint
void kmain(void) {
    // Ensure the bootloader actually understands base revision
    if (limine_base_revision_supported() == false) {
        hcf();
    }

    // Initialize serial port "debugging"
    if (serial_init() != 0) {
        hcf();
    }
    serial_print("Hello from the Kleiner's Kernel!\n");

    // Initialize the framebuffer
    if (fb_init() != 0) {
        serial_print("Error initializing framebuffer!\n");
        hcf();
    }

    // Initialize console state
    console_init();
    kprintf("Hello, I'm Kleiner OS!\n\n");

    kprintf("Test string: %s\n", "some string");
    kprintf("Test char: %c\n", '*');
    kprintf("Test decimal: %d\n", 115);
    kprintf("Test integer: %i\n", -235);
    kprintf("Test hex: %x\n", 5223512);
    kprintf("Test upper hex: %X\n", 5223512);
    kprintf("Test default: %D\n", "default");

    int a = 10;
    kprintf("Test pointer: %p\n", &a);

    // Test rectangle drawing with framebuffer
    fb_fill_rect(150, 200, 100, 150, 0x00FF0000);

    hcf();
}
