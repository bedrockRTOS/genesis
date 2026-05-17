/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* uart.c — HAL UART dispatcher; thin layer over the platform-specific driver */

#include "uart.h"

/* The platform header is injected via -I at build time based on PLATFORM= variable.
   This file never imports a concrete platform header directly — that would break
   the abstraction and make adding new platforms require touching HAL code. */
#include "platform.h"

void hal_uart_init(void) {
    platform_uart_init();
}

void hal_uart_putc(char c) {
    /* Normalize newlines: bare LF breaks most serial terminals, which expect CRLF */
    if (c == '\n')
        platform_uart_putc('\r');
    platform_uart_putc(c);
}

void hal_uart_puts(const char *s) {
    while (*s)
        hal_uart_putc(*s++);
}

void hal_uart_write(const u8 *buf, size_t len) {
    for (size_t i = 0; i < len; i++)
        platform_uart_putc((char)buf[i]);
}

bool hal_uart_rx_ready(void) {
    return platform_uart_rx_ready();
}

char hal_uart_getc(void) {
    return platform_uart_getc();
}
