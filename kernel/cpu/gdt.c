#include "gdt.h"

__attribute__((aligned(16))) struct gdt_entry gdt[3];
static struct gdt_ptr gdtp;
extern void gdt_reload(void);

void gdt_set_entry(uint8_t vector, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags) {
  struct gdt_entry *entry = &gdt[vector];

  entry->limit_low = limit & 0xFFFF;
  entry->base_low = base & 0xFFFF;
  entry->base_middle = (base >> 16) & 0xFF;
  entry->access = access;
  entry->granularity = ((limit >> 16) & 0x0F) | (flags & 0xF0);
  entry->base_high = (base >> 24) & 0xFF;
}

void gdt_init() {
  __asm__ volatile("cli");

  gdt_set_entry(0, 0, 0, 0, 0);       // Null
  gdt_set_entry(1, 0, 0, 0x9A, 0x20); // Code
  gdt_set_entry(2, 0, 0, 0x92, 0x00); // Data

  gdtp.limit = (sizeof(struct gdt_entry) * 3) - 1;
  gdtp.base = (uintptr_t)gdt;

  __asm__ volatile("lgdt %0" : : "m"(gdtp));
  gdt_reload();
}