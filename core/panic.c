/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* panic.c — unrecoverable error handler */

#include "panic.h"
#include "uart.h"

/* We do not use log.c here intentionally. panic_halt must work even if the
   logging subsystem is broken — it only depends on the UART HAL being alive,
   which is initialized before anything else. */

static void panic_putstr(const char *s) {
    hal_uart_puts(s);
}

static void panic_putuint(u64 v) {
    char buf[21];
    int i = 0;
    if (v == 0) { hal_uart_putc('0'); return; }
    while (v > 0) { buf[i++] = '0' + (v % 10); v /= 10; }
    for (int j = i - 1; j >= 0; j--) hal_uart_putc(buf[j]);
}

__attribute__((noreturn))
void panic_halt(const char *file, int line, const char *func,
                const char *fmt, ...) {
    hal_uart_puts("\n[PANIC] ");
    panic_putstr(file);
    hal_uart_putc(':');
    panic_putuint((u64)line);
    hal_uart_puts(" (");
    panic_putstr(func);
    hal_uart_puts("): ");

    /* Print the format string literally — panic messages should be static strings,
       not dynamic format calls, so skipping varargs expansion is intentional here.
       If you need formatted panic messages, add a vformat call similar to log.c. */
    panic_putstr(fmt);
    hal_uart_puts("\n[PANIC] system halted\n");

    /* Disable interrupts and spin — do not wfi here because a debugger needs
       the PC to be visible at a known location rather than inside wfi. */
    asm volatile("csrw mie, zero");
    for (;;)
        asm volatile("nop");
}
