#ifndef IDT_H
#define IDT_H

#include "../common/limine.h"
#include <stdbool.h>
#include <stdint.h>

struct idt_entry {
  uint16_t isr_low;
  uint16_t kernel_cs;
  uint8_t ist;
  uint8_t attributes;
  uint16_t isr_mid;
  uint32_t isr_high;
  uint32_t reserved;
} __attribute__((packed));

struct idt_ptr {
  uint16_t limit;
  uint64_t base;
} __attribute__((packed));

__attribute__((noreturn)) void exception_handler(void);
void idt_set_entry(uint8_t vector, void *isr, uint8_t flags);
void idt_init();

#endif