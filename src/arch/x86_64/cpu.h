static inline void cli(void) { asm volatile("cli"); } // disable interrupts
static inline void sti(void) { asm volatile("sti"); } // enable interrupts
static inline void hlt(void) { asm volatile("hlt"); } // halt

// Halt and catch fire function
static inline void hcf(void) {
    cli();
    for (;;)
        hlt();
}
