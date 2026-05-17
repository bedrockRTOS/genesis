/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* log.c — log formatter and UART output; no heap, no libc */

#include "log.h"
#include "uart.h"

/* We have no printf, so implement a minimal subset: %s %d %u %x %c %p.
   Enough to log addresses, register values, and status strings. */

static void put_str(const char *s) {
    hal_uart_puts(s);
}

static void put_char(char c) {
    hal_uart_putc(c);
}

/* Integer-to-string helpers write into a caller-provided buffer to avoid
   needing static state (which would be wrong if we ever had multiple harts logging). */
static void put_uint_dec(u64 val) {
    char buf[21];
    int i = 0;
    if (val == 0) { put_char('0'); return; }
    while (val > 0) {
        buf[i++] = '0' + (val % 10);
        val /= 10;
    }
    for (int j = i - 1; j >= 0; j--)
        put_char(buf[j]);
}

static void put_int_dec(s64 val) {
    if (val < 0) { put_char('-'); val = -val; }
    put_uint_dec((u64)val);
}

static void put_hex(u64 val, bool prefix) {
    static const char hex[] = "0123456789abcdef";
    if (prefix) put_str("0x");
    bool leading = true;
    for (int i = 60; i >= 0; i -= 4) {
        u8 nibble = (val >> i) & 0xF;
        if (nibble || !leading || i == 0) {
            put_char(hex[nibble]);
            leading = false;
        }
    }
}

/* Tiny vprintf-like formatter — handles the format specifiers we actually use */
static void log_vformat(const char *fmt, __builtin_va_list args) {
    for (const char *p = fmt; *p; p++) {
        if (*p != '%') { put_char(*p); continue; }
        p++;
        switch (*p) {
        case 's': put_str(__builtin_va_arg(args, const char *)); break;
        case 'c': put_char((char)__builtin_va_arg(args, int)); break;
        case 'd': put_int_dec((s64)__builtin_va_arg(args, int)); break;
        case 'u': put_uint_dec((u64)__builtin_va_arg(args, unsigned int)); break;
        case 'l':
            p++;
            if (*p == 'd') put_int_dec(__builtin_va_arg(args, long));
            else if (*p == 'u') put_uint_dec(__builtin_va_arg(args, unsigned long));
            else if (*p == 'x') put_hex(__builtin_va_arg(args, unsigned long), false);
            break;
        case 'x': put_hex((u64)__builtin_va_arg(args, unsigned int), false); break;
        case 'p': put_hex((u64)(uptr)__builtin_va_arg(args, void *), true); break;
        case '%': put_char('%'); break;
        default:  put_char('%'); put_char(*p); break;
        }
    }
}

static const char *level_prefix[] = {
    "[DBG] ",
    "[INF] ",
    "[WRN] ",
    "[ERR] ",
};

void log_init(void) {
    /* Nothing to initialize at this point — UART must be up before log_init is called */
}

void log_write(log_level_t level, const char *file, int line,
               const char *func, const char *fmt, ...) {
    if (level < LOG_LEVEL) return;

    put_str(level_prefix[level]);

    /* Print source location so errors are immediately traceable without GDB */
    put_str(file);
    put_char(':');
    put_uint_dec((u64)line);
    put_str(" (");
    put_str(func);
    put_str("): ");

    __builtin_va_list args;
    __builtin_va_start(args, fmt);
    log_vformat(fmt, args);
    __builtin_va_end(args);

    put_char('\n');
}
