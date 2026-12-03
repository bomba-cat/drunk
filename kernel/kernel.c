#include "kernel.h"

__attribute__((used, section(".limine_requests")))
static volatile uint64_t limine_base_revision[] = LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t limine_requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t limine_requests_end[] = LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    gdt_init();
    idt_init();

    volatile int x = 0 / 0; // please don't crash

    pmm_init();

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
