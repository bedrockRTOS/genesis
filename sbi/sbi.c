/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* sbi.c — SBI ecall implementation and convenience wrappers */

#include "sbi.h"

/* The ecall instruction transfers control from S-mode to M-mode firmware.
   Arguments go in a0-a5, extension ID in a7, function ID in a6.
   Return values come back in a0 (error) and a1 (value). */
sbi_ret_t sbi_ecall(long ext, long fid, long a0, long a1, long a2,
                    long a3, long a4, long a5) {
    sbi_ret_t ret;
    register long r0 asm("a0") = a0;
    register long r1 asm("a1") = a1;
    register long r2 asm("a2") = a2;
    register long r3 asm("a3") = a3;
    register long r4 asm("a4") = a4;
    register long r5 asm("a5") = a5;
    register long r6 asm("a6") = fid;
    register long r7 asm("a7") = ext;

    asm volatile("ecall"
        : "+r"(r0), "+r"(r1)
        : "r"(r2), "r"(r3), "r"(r4), "r"(r5), "r"(r6), "r"(r7)
        : "memory");

    ret.error = r0;
    ret.value = r1;
    return ret;
}

/* Legacy putchar — SBI v0.1 style, single argument in a0, no fid.
   OpenSBI still supports this and it's the simplest way to get output
   working before we know which extensions the firmware supports. */
void sbi_putchar(char c) {
    sbi_ecall(SBI_LEGACY_PUTCHAR, 0, (long)c, 0, 0, 0, 0, 0);
}

long sbi_getchar(void) {
    sbi_ret_t ret = sbi_ecall(SBI_LEGACY_GETCHAR, 0, 0, 0, 0, 0, 0, 0);
    return ret.error;
}

sbi_ret_t sbi_set_timer(u64 stime_value) {
#if defined(__riscv_xlen) && __riscv_xlen == 64
    return sbi_ecall(SBI_EXT_TIMER, SBI_FN_SET_TIMER,
                     (long)stime_value, 0, 0, 0, 0, 0);
#else
    /* On RV32, the 64-bit timer value is split across a0 and a1 */
    return sbi_ecall(SBI_EXT_TIMER, SBI_FN_SET_TIMER,
                     (long)(stime_value & 0xFFFFFFFF),
                     (long)(stime_value >> 32), 0, 0, 0, 0);
#endif
}

sbi_ret_t sbi_probe_extension(long ext_id) {
    return sbi_ecall(SBI_EXT_BASE, SBI_FN_PROBE_EXTENSION, ext_id, 0, 0, 0, 0, 0);
}
