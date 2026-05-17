/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* platform.h — generic/stub platform constants for porting to new hardware */

#ifndef PLATFORM_GENERIC_H
#define PLATFORM_GENERIC_H

#include "genesis.h"

/* These values must be overridden for the target board.
   They are intentionally set to 0 to cause an obvious failure rather than
   silent corruption if someone forgets to configure a new platform. */
#define UART0_BASE   0x00000000UL
#define DRAM_BASE    0x80000000UL

void platform_uart_init(void);
void platform_uart_putc(char c);
char platform_uart_getc(void);
bool platform_uart_rx_ready(void);
void platform_init(void);

#endif /* PLATFORM_GENERIC_H */
