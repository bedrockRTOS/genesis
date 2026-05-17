/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* uart.h — platform-independent UART HAL interface */

#ifndef HAL_UART_H
#define HAL_UART_H

#include "genesis.h"

/* Initialize the UART. Must be called before any other uart_* function.
   Internally dispatches to the platform implementation selected at build time. */
void hal_uart_init(void);

/* Write a single character. Blocks until the transmit buffer has room. */
void hal_uart_putc(char c);

/* Write a null-terminated string. Translates '\n' to '\r\n' for terminal compatibility. */
void hal_uart_puts(const char *s);

/* Write raw bytes without any translation */
void hal_uart_write(const u8 *buf, size_t len);

/* Non-blocking receive check */
bool hal_uart_rx_ready(void);

/* Blocking receive: waits until a byte arrives */
char hal_uart_getc(void);

#endif /* HAL_UART_H */
