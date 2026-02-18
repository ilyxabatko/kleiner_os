# Using a specific, GNU makefile to build our kernel

# Executable name
override OUTPUT := kleiner_os
override IMAGE := $(OUTPUT).iso

# User controllable toolchain and toolchain prefix (I set my built cross-compiler prefix)
TOOLCHAIN :=
TOOLCHAIN_PREFIX := x86_64-elf-
ifneq ($(TOOLCHAIN),)
	ifeq ($(TOOLCHAIN_PREFIX),)
	    TOOLCHAIN_PREFIX := $(TOOLCHAIN) -
	endif
endif

# User controllable C compiler command
ifneq ($(TOOLCHAIN_PREFIX),)
	CC := $(TOOLCHAIN_PREFIX)gcc
else
	CC := cc
endif

# User controllable linker command
LD := $(TOOLCHAIN_PREFIX)ld

# Defaults overrides for variables if using "llvm" as toolchain
ifeq ($(TOOLCHAIN),llvm)
	CC := clang
	LD := ld.lld
endif

# C flags
CFLAGS := -g -O2 -pipe

# C preprocessor flags (using default here)
CPPFLAGS :=

# nasm flags
NASMFLAGS := -g

# linker flags
LDFLAGS :=

# check if CC is clang
override CC_IS_CLANG := $(shell ! $(CC) --version 2>/dev/null | grep -q '^Target: '; echo $$?)

# if the C compiler is Clang, set the target as needed
ifeq ($(CC_IS_CLANG),1)
	override CC += \
	    -target x86_64-unknown-none-elf
endif

# Internal C flags that should not be changed by the user
override CFLAGS += \
	-Wall \
	-Wextra \
	-std=gnu11 \
	-ffreestanding \
	-fno-stack-protector \
	-fno-stack-check \
	-fno-lto \
	-fno-PIC \
	-ffunction-sections \
	-fdata-sections \
	-m64 \
	-march=x86-64 \
	-mabi=sysv \
	-mno-80387 \
	-mno-mmx \
	-mno-sse \
	-mno-sse2 \
	-mno-red-zone \
	-mcmodel=kernel

# Internal C preprocessor flags that should not be changed by the user
override CPPFLAGS := \
    -I src \
	$(CPPFLAGS) \
	-MMD \
	-MP

# Internal nasm flags that should not be changed by the user
override NASMFLAGS := \
	-f elf64 \
	$(patsubst -g,-g -F dwarf,$(NASMFLAGS)) \
	-Wall

# Internal linker flags that should not be changed by the user (no std, 4KB memory page)
override LDFLAGS += \
	-m elf_x86_64 \
	-nostdlib \
	-static \
	-z max-page-size=0x1000 \
	--gc-sections \
	-T linker.lds

# Using "find" to glob all *.c, *.S, and *.asm files in the tree
# to obtain the object and header dependency file names
override SRCFILES := $(shell find -L src -type f 2>/dev/null | LC_ALL=C sort)
override CFILES := $(filter %.c,$(SRCFILES))
override ASFILES := $(filter %.S,$(SRCFILES))
override NASMFILES := $(filter %.asm,$(SRCFILES))
override OBJ := $(addprefix obj/,$(CFILES:.c=.c.o) $(ASFILES:.S=.S.o) $(NASMFILES:.asm=.asm.o))
override HEADER_DEPS := $(addprefix obj/,$(CFILES:.c=.c.d) $(ASFILES:.S=.S.d))

# Default target - build the ISO
.PHONY: all
all: $(IMAGE)

# Build the kernel only
.PHONY: kernel
kernel: bin/$(OUTPUT)

# Include header deps, "-" means "don't error if they don't exist yet (first build)"
-include $(HEADER_DEPS)

# --- KERNEL BUILD ---

# Link rules for the final executable
bin/$(OUTPUT): GNUmakefile linker.lds $(OBJ)
	mkdir -p "$(dir $@)"
	$(LD) $(LDFLAGS) $(OBJ) -o $@

# Compilation rules for *.c files
obj/%.c.o: %.c GNUmakefile
	mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Compilation rules for *.S files
obj/%.S.o: %.S GNUmakefile
	mkdir -p "$(dir $@)"
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Compilation rules for *.asm (nasm) files
obj/%.asm.o: %.asm GNUmakefile
	mkdir -p "$(dir $@)"
	nasm $(NASMFLAGS) $< -o $@

# --- INSTALL LIMINE ---

limine/limine:
	git clone https://codeberg.org/limine/limine.git --branch=v10.x-binary --depth=1
	$(MAKE) -C limine

# --- ISO BUILD ---

$(IMAGE): bin/$(OUTPUT) limine/limine limine.conf
	rm -rf iso_root
	mkdir -p iso_root/boot/limine
	mkdir -p iso_root/EFI/BOOT
	cp -v bin/$(OUTPUT) iso_root/boot/
	cp -v limine.conf iso_root/boot/limine/
	cp -v limine/limine-bios.sys limine/limine-bios-cd.bin limine/limine-uefi-cd.bin iso_root/boot/limine/
	cp -v limine/BOOTX64.EFI iso_root/EFI/BOOT/
	cp -v limine/BOOTIA32.EFI iso_root/EFI/BOOT/
	xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table -hfsplus \
		-apm-block-size 2048 --efi-boot boot/limine/limine-uefi-cd.bin \
		-efi-boot-part --efi-boot-image --protective-msdos-label \
		iso_root -o $(IMAGE)
	./limine/limine bios-install $(IMAGE)

# --- RUN IN QEMU ---

.PHONY: run
run: $(IMAGE)
	qemu-system-x86_64 -cdrom $(IMAGE) -m 256M -serial stdio

# --- CLEAN ---

# Remove object files and the final executable
.PHONY: clean
clean:
	rm -rf bin obj iso_root $(IMAGE)

# Remove the installed Limine
.PHONY: distclean
distclean: clean
	rm -rf limine
