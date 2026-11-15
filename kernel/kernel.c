#include "kernel.h"

__attribute__((used, section(".limine_requests_start")))
static volatile uint64_t requests_start[] = LIMINE_REQUESTS_START_MARKER;

__attribute__((used, section(".limine_requests")))
static volatile uint64_t base_revision[] = LIMINE_BASE_REVISION(3);

__attribute__((used, section(".limine_requests")))
static volatile struct limine_framebuffer_request framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST_ID,
    .revision = 0,
};

__attribute__((used, section(".limine_requests_end")))
static volatile uint64_t requests_end[] = LIMINE_REQUESTS_END_MARKER;

// it's blue, wow
static void fill_framebuffer(const struct limine_framebuffer *framebuffer) {
    if (framebuffer->bpp != 32 || framebuffer->memory_model != LIMINE_FRAMEBUFFER_RGB) {
        return;
    }

    uint32_t blue = ((1u << framebuffer->blue_mask_size) - 1u) << framebuffer->blue_mask_shift;
    volatile uint8_t *pixels = framebuffer->address;

    for (uint64_t y = 0; y < framebuffer->height; ++y) {
        volatile uint32_t *row = (volatile uint32_t *)(pixels + y * framebuffer->pitch);
        for (uint64_t x = 0; x < framebuffer->width; ++x) {
            row[x] = blue;
        }
    }
}

void kmain(void) {
    if (LIMINE_BASE_REVISION_SUPPORTED(base_revision)) {
        const struct limine_framebuffer_response *response = framebuffer_request.response;
        if (response && response->framebuffer_count > 0) {
            fill_framebuffer(response->framebuffers[0]);
        }
    }

    gdt_init();
    idt_init();

    volatile int x = 0 / 0; // please don't crash

    for (;;) {
        __asm__ volatile ("cli; hlt");
    }
}
