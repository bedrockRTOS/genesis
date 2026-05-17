/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* csr.h — RV64 CSR access macros and field definitions */

#ifndef ARCH_RV64_CSR_H
#define ARCH_RV64_CSR_H

#include "genesis.h"

#define csr_read(reg) \
    ({ u64 _val; asm volatile("csrr %0, " #reg : "=r"(_val)); _val; })

#define csr_write(reg, val) \
    asm volatile("csrw " #reg ", %0" :: "rK"(val))

#define csr_set(reg, bits) \
    asm volatile("csrs " #reg ", %0" :: "rK"(bits))

#define csr_clear(reg, bits) \
    asm volatile("csrc " #reg ", %0" :: "rK"(bits))

/* mstatus field masks */
#define MSTATUS_MIE   (1UL << 3)
#define MSTATUS_MPIE  (1UL << 7)
#define MSTATUS_MPP_M (3UL << 11)
#define MSTATUS_MPP_S (1UL << 11)
#define MSTATUS_MPP_U (0UL << 11)

/* mie / mip field masks */
#define MIE_MSIE (1UL << 3)
#define MIE_MTIE (1UL << 7)
#define MIE_MEIE (1UL << 11)

/* mcause exception codes (interrupt bit cleared) */
#define MCAUSE_ILLEGAL_INST  2UL
#define MCAUSE_LOAD_FAULT    5UL
#define MCAUSE_STORE_FAULT   7UL
#define MCAUSE_ECALL_U       8UL
#define MCAUSE_ECALL_S       9UL
#define MCAUSE_ECALL_M       11UL
#define MCAUSE_INST_PF       12UL
#define MCAUSE_LOAD_PF       13UL
#define MCAUSE_STORE_PF      15UL

#define MCAUSE_INTERRUPT_BIT (1UL << 63)

static inline u64 mhartid_read(void) {
    return csr_read(mhartid);
}

static inline u64 mcycle_read(void) {
    return csr_read(mcycle);
}

#endif /* ARCH_RV64_CSR_H */
