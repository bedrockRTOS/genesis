/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* platform.c — generic platform stubs; replace with real implementations when porting */

#include "platform.h"
#include "genesis.h"

/* All functions below are intentional no-ops. They exist so the generic platform
   compiles cleanly, making it easy to identify what needs to be implemented
   when targeting new hardware: just fill in these functions. */

void platform_uart_init(void) {
    /* TODO: configure the target UART peripheral */
}

void platform_uart_putc(char c) {
    GENESIS_UNUSED(c);
    /* TODO: write c to the target UART TX register */
}

char platform_uart_getc(void) {
    /* TODO: block until RX data available, return byte */
    return 0;
}

bool platform_uart_rx_ready(void) {
    return false;
}

void platform_init(void) {
    platform_uart_init();
}
