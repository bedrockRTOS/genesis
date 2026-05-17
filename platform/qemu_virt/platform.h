/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* platform.h — QEMU virt machine memory map and peripheral constants */

#ifndef PLATFORM_QEMU_VIRT_H
#define PLATFORM_QEMU_VIRT_H

#include "genesis.h"

/* UART base address on QEMU virt is fixed at 0x10000000 (NS16550A-compatible).
   This address is hardcoded in QEMU's virt machine definition and will not change
   without also changing the device tree, so it is safe to use as a compile-time constant. */
#define UART0_BASE   0x10000000UL
#define UART0_IRQ    10

/* NS16550A register offsets from base address (each register is 1 byte wide) */
#define UART_RBR     0x00  /* receive buffer (read) / transmit holding (write) */
#define UART_IER     0x01  /* interrupt enable */
#define UART_IIR     0x02  /* interrupt identification (read) / FIFO control (write) */
#define UART_FCR     0x02  /* FIFO control (write) */
#define UART_LCR     0x03  /* line control */
#define UART_MCR     0x04  /* modem control */
#define UART_LSR     0x05  /* line status */
#define UART_MSR     0x06  /* modem status */
#define UART_SCR     0x07  /* scratch */
#define UART_DLL     0x00  /* divisor latch low (when DLAB=1) */
#define UART_DLM     0x01  /* divisor latch high (when DLAB=1) */

#define UART_LSR_DR   (1 << 0)  /* data ready (byte available to read) */
#define UART_LSR_THRE (1 << 5)  /* transmit holding register empty */

#define UART_LCR_WLS_8  0x03   /* 8-bit word length */
#define UART_LCR_DLAB   (1 << 7)

#define CLINT_BASE   0x02000000UL
#define CLINT_MTIME  (CLINT_BASE + 0xBFF8)
#define CLINT_MTIMECMP(hart) (CLINT_BASE + 0x4000 + (hart) * 8)

#define PLIC_BASE    0x0C000000UL

#define DRAM_BASE    0x80000000UL

void platform_uart_init(void);
void platform_uart_putc(char c);
char platform_uart_getc(void);
bool platform_uart_rx_ready(void);
void platform_init(void);

#endif /* PLATFORM_QEMU_VIRT_H */
