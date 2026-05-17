/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* sbi.h — SBI (Supervisor Binary Interface) call wrappers for S-mode operation */

#ifndef SBI_H
#define SBI_H

#include "genesis.h"

typedef struct {
    long error;
    long value;
} sbi_ret_t;

#define SBI_EXT_BASE        0x10
#define SBI_EXT_TIMER       0x54494D45  /* "TIME" */
#define SBI_EXT_IPI         0x735049    /* "sPI" */
#define SBI_EXT_RFENCE      0x52464E43  /* "RFNC" */
#define SBI_EXT_HSM         0x48534D    /* "HSM" */
#define SBI_EXT_DBCN        0x4442434E  /* "DBCN" — debug console */

#define SBI_FN_GET_SPEC_VERSION  0
#define SBI_FN_GET_IMPL_ID       1
#define SBI_FN_PROBE_EXTENSION   3

#define SBI_FN_SET_TIMER  0

#define SBI_DBCN_WRITE        0
#define SBI_DBCN_WRITE_BYTE   2

#define SBI_LEGACY_PUTCHAR  0x01
#define SBI_LEGACY_GETCHAR  0x02

sbi_ret_t sbi_ecall(long ext, long fid, long a0, long a1, long a2, long a3, long a4, long a5);

void sbi_putchar(char c);
long sbi_getchar(void);
sbi_ret_t sbi_set_timer(u64 stime_value);
sbi_ret_t sbi_probe_extension(long ext_id);

#endif /* SBI_H */
