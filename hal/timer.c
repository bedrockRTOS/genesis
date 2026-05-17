/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* timer.c — HAL timer implementation using CLINT mtime */

#include "timer.h"
#include "platform.h"

/* QEMU virt runs the CLINT timer at 10 MHz.
   Real SiFive boards use different frequencies (e.g. 32768 Hz on FE310).
   This constant should move to the platform header when porting. */
#define TIMER_FREQ_HZ 10000000ULL

u64 hal_timer_read(void) {
#if defined(__riscv_xlen) && __riscv_xlen == 64
    return *(volatile u64 *)CLINT_MTIME;
#else
    /* On RV32, mtime is a 64-bit memory-mapped register split into two 32-bit halves.
       Read hi, lo, hi again to handle a carry between the reads. */
    u32 lo, hi, hi2;
    do {
        hi  = *(volatile u32 *)(CLINT_MTIME + 4);
        lo  = *(volatile u32 *)(CLINT_MTIME);
        hi2 = *(volatile u32 *)(CLINT_MTIME + 4);
    } while (hi != hi2);
    return ((u64)hi << 32) | lo;
#endif
}

u64 hal_timer_freq_hz(void) {
    return TIMER_FREQ_HZ;
}

void hal_timer_delay_us(u64 us) {
    /* Multiply by (TIMER_FREQ_HZ / 1000000) computed at compile time to avoid
       a 64-bit software divide on RV32. With TIMER_FREQ_HZ = 10 MHz the
       constant folds to 10, so this is just a left shift at runtime. */
    u64 ticks = us * (TIMER_FREQ_HZ / 1000000ULL);
    u64 end = hal_timer_read() + ticks;
    while (hal_timer_read() < end)
        ;
}
