/*
 *  interrupts.h
 *
 *  Assembly interrupt handler prototypes
 *  PIC (Programmable Interrupt Controller) functions
 */

#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

// Assembly interrupt handler entry points (defined in interrupts.asm)
extern void (*_irq00Handler) (void);  // Timer (IRQ0)
extern void (*_irq01Handler) (void);  // Keyboard (IRQ1)
extern void (*_irq80Handler) (void);  // Syscall (int 0x80)

extern void (*_exceptionHandler00) (void);  // Division by zero
extern void (*_exceptionHandler06) (void);  // Invalid opcode

// Interrupt control functions (disable/enable interrupts)
void _cli(void);  // Clear Interrupt Flag - disable interrupts
void _sti(void);  // Set Interrupt Flag - enable interrupts
void _hlt(void);  // Halt CPU until next interrupt

// PIC (Programmable Interrupt Controller) masking functions
void picMasterMask(uint8_t mask);  // Set IRQ mask for master PIC (IRQ 0-7)
void picSlaveMask(uint8_t mask);   // Set IRQ mask for slave PIC (IRQ 8-15)

// PIC Mask constants (bitwise AND to enable, OR to disable)
#define TIMER_PIC_MASTER    0xFE  // Enable IRQ0 (bit 0 clear)
#define KEYBOARD_PIC_MASTER 0xFD  // Enable IRQ1 (bit 1 clear)
#define NO_INTERRUPTS       0xFF  // Disable all IRQs (all bits set)

// Exception snapshot functions
int get_exception_snapshot(uint64_t * dest);

#endif
