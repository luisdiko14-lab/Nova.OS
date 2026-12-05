CC := gcc
LD := ld
BUILD := build
ISO_ROOT := $(BUILD)/iso
CFLAGS := -m32 -std=gnu11 -O2 -Wall -Wextra -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -fno-asynchronous-unwind-tables -fno-unwind-tables
LDFLAGS := -m elf_i386 -T linker.ld -nostdlib

.PHONY: all iso clean check
all: $(BUILD)/nova-lite.elf

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/boot.o: boot.S | $(BUILD)
	$(CC) -m32 -ffreestanding -fno-pie -c $< -o $@

$(BUILD)/kernel.o: kernel.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/nova-lite.elf: $(BUILD)/boot.o $(BUILD)/kernel.o linker.ld
	$(LD) $(LDFLAGS) -o $@ $(BUILD)/boot.o $(BUILD)/kernel.o
	grub-file --is-x86-multiboot2 $@

iso: $(BUILD)/nova-lite.elf
	command -v grub-mkrescue >/dev/null
	command -v xorriso >/dev/null
	mkdir -p $(ISO_ROOT)/boot/grub
	cp $(BUILD)/nova-lite.elf $(ISO_ROOT)/boot/nova-lite.elf
	cp grub/grub.cfg $(ISO_ROOT)/boot/grub/grub.cfg
	grub-mkrescue -o $(BUILD)/NOVA-Lite.iso $(ISO_ROOT)
	cp $(BUILD)/NOVA-Lite.iso $(BUILD)/nova-lite.iso

check: $(BUILD)/nova-lite.elf
	grub-file --is-x86-multiboot2 $<

clean:
	rm -rf $(BUILD)
