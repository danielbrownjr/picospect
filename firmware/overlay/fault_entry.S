#include "pico/asm_helper.S"
#include "hardware/regs/addressmap.h"
#include "hardware/regs/sio.h"

.syntax unified
.thumb

.equ fault_stack_shift, 8
.equ fault_stack_size, 1 << fault_stack_shift

.section .bss.picospectre_fault_stacks, "aw", %nobits
.balign 8
.type fault_stacks, %object
fault_stacks:
    .space 2 * fault_stack_size
.size fault_stacks, . - fault_stacks

.section .text.picospectre_fault_entry, "ax", %progbits
.global isr_hardfault, picospectre_panic
.thumb_func
isr_hardfault:
.thumb_func
picospectre_panic:
    /* No access to the interrupted stack. Use a separate stack on each
     * core. HardFault runs on MSP and SDK panic can enter with PSP active.
     * Neither entry returns, and panic's format arguments are discarded. */
    cpsid i
    ldr r0, =(SIO_BASE + SIO_CPUID_OFFSET)
    ldr r0, [r0]
    lsls r0, r0, #fault_stack_shift
    ldr r1, =fault_stacks + fault_stack_size
    adds r0, r0, r1
    msr msp, r0
    msr psp, r0
    ldr r0, =fatal_reset
    bx r0
.size isr_hardfault, . - isr_hardfault
.size picospectre_panic, . - picospectre_panic
.ltorg
