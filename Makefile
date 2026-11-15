HOST_CC ?= clang
QEMU ?= qemu-system-x86_64
QEMUFLAGS ?=
LIMINE_VERSION := v12.9.6
LIMINE_URL := https://github.com/Limine-Bootloader/Limine/releases/download/$(LIMINE_VERSION)/limine-binary.tar.gz
LIMINE_INSTALL := build/limine-install$(if $(filter Windows_NT,$(OS)),.exe) #yes, I do use Windows sometimes

.PHONY: all iso run clean
.DELETE_ON_ERROR:

all: build/kernel.elf

include kernel/kernel.mk

build:
	mkdir build

iso: build/hi.iso

run: build/hi.iso
	$(QEMU) -M q35 -cdrom $< -boot d $(QEMUFLAGS)

build/limine-$(LIMINE_VERSION).tar.gz: | build
	curl -fsSL $(LIMINE_URL) -o $@

$(LIMINE_INSTALL): build/limine-$(LIMINE_VERSION).tar.gz Makefile
	tar -xf $< -C build
	$(HOST_CC) -O2 build/limine-binary/limine.c -o $@

build/hi.iso: build/kernel.elf limine.conf $(LIMINE_INSTALL)
	mkdir -p build/iso/boot/limine build/iso/EFI/BOOT
	cp build/kernel.elf build/iso/boot/
	cp limine.conf build/limine-binary/limine-bios.sys \
		build/limine-binary/limine-bios-cd.bin build/limine-binary/limine-uefi-cd.bin \
		build/iso/boot/limine/
	cp build/limine-binary/BOOTX64.EFI build/iso/EFI/BOOT/
	xorriso -as mkisofs -R -b boot/limine/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table -eltorito-alt-boot \
		-e boot/limine/limine-uefi-cd.bin -no-emul-boot \
		-efi-boot-part --efi-boot-image --protective-msdos-label -o $@ build/iso
	$(LIMINE_INSTALL) bios-install $@

clean:
	rm -rf build
