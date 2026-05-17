/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* main.c — Genesis bootloader entry point */

#include "genesis.h"
#include "log.h"
#include "panic.h"
#include "uart.h"
#include "timer.h"
#include "platform.h"

/* a0 = mhartid, a1 = device tree pointer (passed by firmware / QEMU directly).
   uptr is 32-bit on RV32 and 64-bit on RV64, matching the register width exactly. */
void genesis_main(uptr hartid, uptr dtb_addr) {
    /* Platform init first — brings up UART so everything after can log */
    platform_init();
    hal_uart_init();
    log_init();

    /* First visible output. Keeping this simple and direct — no log macros yet
       because log_init has just run and we want to confirm UART works. */
    hal_uart_puts("\nGenesis " GENESIS_VERSION_STRING "\n");
    hal_uart_puts("RISC-V bootloader — part of bedrock[RTOS]\n\n");

    log_info("hart %lu started", (unsigned long)(u32)hartid);

    if (dtb_addr != 0) {
        log_info("device tree blob at %p", (void *)dtb_addr);
    } else {
        log_warn("no device tree pointer received from firmware");
    }

    log_info("timer frequency: %lu Hz", (unsigned long)hal_timer_freq_hz());

    u64 t0 = hal_timer_read();
    log_debug("mtime at boot: %lx", (unsigned long)t0);

    /* v0.1.0 goal: reach this point with UART and logging working.
       Subsequent versions will load and jump to a kernel image from here. */
    log_info("Genesis initialized successfully");
    log_info("no kernel image to load in v0.1.0 — halting");

    hal_uart_puts("\nGenesis halted. Attach GDB or reset the machine.\n");

    for (;;)
        asm volatile("wfi");
}
