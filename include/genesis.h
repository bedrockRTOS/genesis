/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* genesis.h — project-wide types, macros, and version constants */

#ifndef GENESIS_H
#define GENESIS_H

#define GENESIS_VERSION_MAJOR 0
#define GENESIS_VERSION_MINOR 1
#define GENESIS_VERSION_PATCH 0
#define GENESIS_VERSION_STRING "v0.1.0"

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* Primitive type aliases used throughout the codebase */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t   s8;
typedef int16_t  s16;
typedef int32_t  s32;
typedef int64_t  s64;

#if defined(__riscv_xlen) && __riscv_xlen == 64
typedef uint64_t uptr;
typedef int64_t  sptr;
#else
typedef uint32_t uptr;
typedef int32_t  sptr;
#endif

static inline void mmio_write32(uptr addr, u32 val) {
    *(volatile u32 *)addr = val;
}

static inline u32 mmio_read32(uptr addr) {
    return *(volatile u32 *)addr;
}

static inline void mmio_write8(uptr addr, u8 val) {
    *(volatile u8 *)addr = val;
}

static inline u8 mmio_read8(uptr addr) {
    return *(volatile u8 *)addr;
}

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

#define GENESIS_UNUSED(x) ((void)(x))

#endif /* GENESIS_H */
