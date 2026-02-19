#include "arch/x86_64/cpu.h"
#include "boot/limine.h"
#include "drivers/framebuffer.h"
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

    // Test rectangle drawing with framebuffer
    fb_fill_rect(50, 50, 100, 150, 0x00FF0000);

    hcf();
}
