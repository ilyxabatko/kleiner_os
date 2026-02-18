/* Tell the linker we want an x86_64 EFL64 output file */
OUTPUT_FORMAT(elf64-x86-64)

/* Set the "kmain" func as the entrypoint */
ENTRY(kmain)

/* Define program headers so the bootloader gives the right MMU permissions */
/* This also allows to exert more control over the linking */
/* Basically, we load these sections into RAM */
PHDRS {
    limine_requests PT_LOAD;
    text PT_LOAD; /* executable, read-only (kernel code) */
    rodata PT_LOAD; /* read-only (constants, strings) */
    data PT_LOAD; /* read-write (variables) */
}

SECTIONS {

    /* We want to be placed in the topmost 2GB of the address space for optimisations, */
    /* and because that is what the Limine spec mandates. */
    /* Any address in this region will do, but often 0xffffffff80000000 is chosen */
    /* as that is the beginning of the region. */
    . = 0xffffffff80000000;

    /* Define a section to constrain the Limine requests and assign it to its own PHDR */
    .limine_requests : {
        KEEP(*(.limine_requests_start))
        KEEP(*(.limine_requests))
        KEEP(*(.limine_requests_end))
    } :limine_requests

    /* Move to the next memory page for ".text" */
    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .text : {
        *(.text .text.*)
    } :text

    /* Move to the next memory page for ".rodata" */
    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .rodata : {
        *(.rodata .rodata.*)
    } :rodata

    /* Add a ".note.gnu.build-id output section in case a build ID flag is */
    /* added to the linker command */
    .note.gnu.build-id : {
        *(.note.gnu.build-id)
    } :rodata

    /* Move to the next memory page for ".data" */
    . = ALIGN(CONSTANT(MAXPAGESIZE));

    .data : {
        *(.data .data.*)
    } :data

    /* BSS - "block started by symbol", these are zero-initialized, but don't take space in binary */
    /* ".bss" has to be the last thing mapped to ".data" to avoid unnecessary zeros in binary */
    .bss : {
        *(.bss .bss.*)
        *(COMMON)
    } :data

    /* Discard (don't include in the final binary) ".note.*" and ".eh_frame*" */
    /* since they may cause issues on some hosts */
    /DISCARD/ : {
        *(.eh_frame*)
        *(.note .note.*)
    }
}
