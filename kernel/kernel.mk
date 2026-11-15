CC := clang
LD := ld.lld
NASM ?= nasm

ifeq ($(OS),Windows_NT)
# msys2 mingw lld can crash intermittently when linking in parallel, yay
KERNEL_LDFLAGS := --threads=1
endif

KERNEL_CFLAGS := --target=x86_64-none-elf -std=c11 -O2 -Wall -Wextra \
	-ffreestanding -fno-stack-protector -fno-pic -mno-red-zone \
	-mcmodel=kernel -mgeneral-regs-only

kernel_subdirs = $(foreach dir,$(wildcard $(1)/*/),$(dir:%/=%) $(call kernel_subdirs,$(dir:%/=%)))
KERNEL_DIRS := kernel $(call kernel_subdirs,kernel)
KERNEL_C_SOURCES := $(sort $(foreach dir,$(KERNEL_DIRS),$(wildcard $(dir)/*.c)))
KERNEL_ASM_SOURCES := $(sort $(foreach dir,$(KERNEL_DIRS),$(wildcard $(dir)/*.asm)))
KERNEL_OBJECTS := $(patsubst kernel/%,build/kernel/%.o,$(KERNEL_C_SOURCES) $(KERNEL_ASM_SOURCES))

build/kernel/%.c.o: kernel/%.c kernel/kernel.mk
	mkdir -p $(@D)
	$(CC) $(KERNEL_CFLAGS) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build/kernel/%.asm.o: kernel/%.asm kernel/kernel.mk
	mkdir -p $(@D)
	$(NASM) -f elf64 $(NASMFLAGS) -MD $(@:.o=.d) -MP $< -o $@

build/kernel.elf: $(KERNEL_OBJECTS) $(KERNEL_DIRS) linker.ld kernel/kernel.mk
	$(LD) -m elf_x86_64 -T linker.ld $(KERNEL_LDFLAGS) $(LDFLAGS) $(KERNEL_OBJECTS) -o $@

-include $(KERNEL_OBJECTS:.o=.d)
