#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include <stdbool.h>
#include "../common/limine.h"

#define PMM_PAGE_SIZE 4096

struct pmm_frame_area {
    uint64_t base;
    uint64_t count;
};

struct pmm_frame {
    bool free;
    uint64_t base;
}

bool pmm_init();
bool pmm_alloc(uint64_t *phys);
bool pmm_free();

#endif