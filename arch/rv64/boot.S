/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* boot.S — RV64 reset vector, stack setup, BSS clear, and C entry point */

.section .text.boot, "ax"
.global _start
.extern _stack_top
.extern _bss_start
.extern _bss_end
.extern genesis_main  /* void genesis_main(uptr hartid, uptr dtb_addr) */

_start:
    /* Disable all interrupts immediately we are not ready to handle them yet.
       mstatus.MIE is cleared by hardware on reset, but being explicit is safer
       when running under a debugger that may inject a restart without full reset. */
    csrw mie, zero
    csrw mip, zero

    /* Only hart 0 proceeds to boot. All other harts park in wfi until we
       explicitly wake them prevents undefined behavior from concurrent init. */
    csrr t0, mhartid
    bnez t0, .hart_park

    /* Set up the stack pointer. _stack_top is defined in the linker script
       as the top of a dedicated stack section (grows downward on RISC-V). */
    la sp, _stack_top

    /* Zero out BSS before any C code runs. The linker script guarantees
       _bss_start and _bss_end are 8-byte aligned for RV64 efficiency. */
    la t0, _bss_start
    la t1, _bss_end
.bss_clear:
    bgeu t0, t1, .bss_done
    sd zero, 0(t0)
    addi t0, t0, 8
    j .bss_clear
.bss_done:

    /* Jump to C. a0 and a1 hold mhartid and device-tree pointer passed by
       the firmware (OpenSBI or QEMU directly in M-mode). We preserve them. */
    call genesis_main

    /* genesis_main should never return. If it does, spin here rather than
       executing whatever garbage lies beyond — cleaner failure mode. */
.hang:
    wfi
    j .hang

.hart_park:
    wfi
    j .hart_park
