#include "idt.h"

__attribute__((aligned(0x10))) static struct idt_entry idt[256];
static struct idt_ptr idtp;
static bool vectors[256];
extern void *isr_stub_table[];

__attribute__((noreturn)) void exception_handler() {
  __asm__ volatile("hlt");
  __builtin_unreachable();
}

void idt_set_entry(uint8_t vector, void *isr, uint8_t flags) {
  struct idt_entry *entry = &idt[vector];

  entry->isr_low = (uint64_t)isr & 0xFFFF;
  entry->kernel_cs = 0x08;
  entry->ist = 0;
  entry->attributes = flags;
  entry->isr_mid = ((uint64_t)isr >> 16) & 0xFFFF;
  entry->isr_high = ((uint64_t)isr >> 32) & 0xFFFFFFFF;
  entry->reserved = 0;
}

void idt_init() {
  idtp.base = (uintptr_t)&idt[0];
  idtp.limit = (uint16_t)sizeof(struct idt_entry) * 256 - 1;

  for (uint8_t vector = 0; vector < 32; vector++)
  {
    idt_set_entry(vector, isr_stub_table[vector], 0x8E);
    vectors[vector] = true;
  }

  __asm__ volatile("lidt %0" : : "m"(idtp));
}