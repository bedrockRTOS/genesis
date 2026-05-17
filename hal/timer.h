/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* timer.h — platform-independent timer HAL interface */

#ifndef HAL_TIMER_H
#define HAL_TIMER_H

#include "genesis.h"

/* Read the current value of the machine timer (mtime on RISC-V).
   The counter frequency is platform-dependent; use hal_timer_freq_hz() to convert. */
u64 hal_timer_read(void);

/* Returns the timer frequency in Hz. On QEMU virt this is 10 MHz. */
u64 hal_timer_freq_hz(void);

/* Busy-wait for approximately `us` microseconds.
   Accuracy depends on timer frequency resolution. */
void hal_timer_delay_us(u64 us);

#endif /* HAL_TIMER_H */
