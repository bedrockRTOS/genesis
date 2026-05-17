/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* boot.S — RV32 reset vector, stack setup, BSS clear, and C entry point */

.section .text.boot, "ax"
.global _start
.extern _stack_top
.extern _bss_start
.extern _bss_end
.extern genesis_main

_start:
    csrw mie, zero
    csrw mip, zero

    /* Same single-hart boot policy as RV64: park all secondaries immediately */
    csrr t0, mhartid
    bnez t0, .hart_park

    la sp, _stack_top

    /* BSS clear uses 4-byte stores on RV32 the linker script aligns accordingly */
    la t0, _bss_start
    la t1, _bss_end
.bss_clear:
    bgeu t0, t1, .bss_done
    sw zero, 0(t0)
    addi t0, t0, 4
    j .bss_clear
.bss_done:

    call genesis_main

.hang:
    wfi
    j .hang

.hart_park:
    wfi
    j .hart_park
