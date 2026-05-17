/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* platform.c — QEMU virt machine platform initialization and UART driver */

#include "platform.h"
#include "genesis.h"

/* The NS16550A needs its baud rate configured before first use.
   QEMU virt feeds it a 1.8432 MHz clock, giving divisor 12 for 9600 baud,
   or divisor 1 for 1.8432 Mbaud (which QEMU ignores in practice — it passes
   all bytes through immediately, so any divisor works in emulation). */
#define UART_CLOCK_HZ     1843200
#define UART_BAUD         115200
#define UART_DIVISOR      (UART_CLOCK_HZ / (16 * UART_BAUD))

static void uart_set_register(u8 offset, u8 value) {
    mmio_write8(UART0_BASE + offset, value);
}

static u8 uart_get_register(u8 offset) {
    return mmio_read8(UART0_BASE + offset);
}

void platform_uart_init(void) {
    /* Disable all UART interrupts while we configure it.
       Writing to IER while the UART is active can cause spurious interrupts. */
    uart_set_register(UART_IER, 0x00);

    uart_set_register(UART_LCR, UART_LCR_DLAB);
    uart_set_register(UART_DLL, (u8)(UART_DIVISOR & 0xFF));
    uart_set_register(UART_DLM, (u8)((UART_DIVISOR >> 8) & 0xFF));
    uart_set_register(UART_LCR, UART_LCR_WLS_8);

    /* Enable and clear FIFOs with a 14-byte trigger threshold.
       Without FIFO reset the NS16550A may power up with stale RX data. */
    uart_set_register(UART_FCR, 0xC7);

    uart_set_register(UART_MCR, 0x03);
}

void platform_uart_putc(char c) {
    /* Spin until the transmit holding register is empty.
       On real hardware this matters; QEMU drains it instantly, but we keep
       the poll so the code is correct when run on actual silicon. */
    while (!(uart_get_register(UART_LSR) & UART_LSR_THRE))
        ;
    uart_set_register(UART_RBR, (u8)c);
}

char platform_uart_getc(void) {
    while (!(uart_get_register(UART_LSR) & UART_LSR_DR))
        ;
    return (char)uart_get_register(UART_RBR);
}

bool platform_uart_rx_ready(void) {
    return (uart_get_register(UART_LSR) & UART_LSR_DR) != 0;
}

void platform_init(void) {
    platform_uart_init();
}
