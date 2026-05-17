/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* panic.h — unrecoverable error handling */

#ifndef CORE_PANIC_H
#define CORE_PANIC_H

#include "genesis.h"

/* Emit an error message and halt the system. Never returns.
   Using a macro so __FILE__ and __LINE__ are captured at the call site. */
#define panic(fmt, ...) \
    panic_halt(__FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__)

__attribute__((noreturn))
void panic_halt(const char *file, int line, const char *func,
                const char *fmt, ...);

/* Assertion — panics with a descriptive message if condition is false.
   Only active when GENESIS_ASSERTIONS is defined (set in debug builds). */
#ifdef GENESIS_ASSERTIONS
#define ASSERT(cond) \
    do { if (!(cond)) panic("assertion failed: " #cond); } while (0)
#else
#define ASSERT(cond) ((void)0)
#endif

#endif /* CORE_PANIC_H */
