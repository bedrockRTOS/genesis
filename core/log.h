/* SPDX-FileCopyrightText: 2026 AnmiTaliDev <anmitalidev@nuros.org> */
/* SPDX-License-Identifier: GPL-3.0-only */

/* log.h — structured logging interface with source attribution */

#ifndef CORE_LOG_H
#define CORE_LOG_H

#include "genesis.h"

typedef enum {
    LOG_DEBUG = 0,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
} log_level_t;

/* Minimum level to emit — set at compile time via -DLOG_LEVEL=N.
   Default is INFO so debug noise stays quiet in normal builds. */
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_INFO
#endif

void log_init(void);

/* Internal: do not call directly — use the macros below */
void log_write(log_level_t level, const char *file, int line,
               const char *func, const char *fmt, ...);

/* Macros inject source location automatically.
   The compile-time level check avoids generating dead code for filtered levels. */
#define log_debug(fmt, ...) \
    do { if (LOG_LEVEL <= LOG_DEBUG) \
        log_write(LOG_DEBUG, __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__); } while (0)

#define log_info(fmt, ...) \
    do { if (LOG_LEVEL <= LOG_INFO) \
        log_write(LOG_INFO,  __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__); } while (0)

#define log_warn(fmt, ...) \
    do { if (LOG_LEVEL <= LOG_WARN) \
        log_write(LOG_WARN,  __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__); } while (0)

#define log_error(fmt, ...) \
    do { if (LOG_LEVEL <= LOG_ERROR) \
        log_write(LOG_ERROR, __FILE__, __LINE__, __func__, fmt, ##__VA_ARGS__); } while (0)

#endif /* CORE_LOG_H */
