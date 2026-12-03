#include "pmm.h"

__attribute__((used, section(".limine_requests")))
static volatile struct limine_memmap_request memmap_request = {
    .id = LIMINE_MEMMAP_REQUEST_ID,
    .revision = 0
};

static volatile struct pmm_frame_area area[256];
static volatile unsigned long long area_count = 0;
static volatile unsigned long long bitmap_area = 0;
static volatile struct pmm_frame bitmap[PMM_PAGE_SIZE];

bool pmm_set_bitmap_page() {
    if(area_count == -1) return false;

    for(uint64_t frame = 0; frame <= area_count; frame++) {
        if(area[bitmap_area].count < area[frame].count) {
            bitmap_area = frame;
        }
    }
    
    return true;
}

bool pmm_init() {
    struct limine_memmap_response *resp = memmap_request.response;
    if(!resp) {
        return false;
    }

    for(uint64_t i = 0; i < resp->entry_count; i++) {
        struct limine_memmap_entry *entry = resp->entries[i];

        if(entry->type != LIMINE_MEMMAP_USABLE) continue;

        if (area_count == sizeof area / sizeof area[0]) return false;

        area[area_count++] = (struct pmm_frame_area) {
            entry->base / PMM_PAGE_SIZE,
            entry->length / PMM_PAGE_SIZE,
        };
    }

    if(!pmm_set_bitmap_page()) return false;

    return true;
}

bool pmm_alloc(uint64_t *phys) {
    if(area_count == -1) return false;

    for(uint64_t frame = 0; frame <= area_count; frame++) {
        
    }

    return true;
}