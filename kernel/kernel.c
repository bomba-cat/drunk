#include "kernel.h"

__attribute__((used, section(".limine_requests"))) static volatile LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests_start"))) static volatile LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end"))) static volatile LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    gdt_init();
    idt_init();

    volatile int x = 0 / 0; // please don't crash

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
