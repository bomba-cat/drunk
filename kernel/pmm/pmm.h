#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include "../common/limine.h"

#define PMM_PAGE_SIZE 4092

void pmm_init(struct limine_memmap_request *memmap_request);
void pmm_alloc();
void pmm_free();

#endif