/*
 * Copyright (c) 2013-2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
/*
 * Based on TF-A include/common/debug.h
 */

#ifndef __TF_M_LOG_H__
#define __TF_M_LOG_H__

#include <stdbool.h>
#include <stdint.h>

/*
 * The log output macros print output to the console. These macros produce
 * compiled log output only if the LOG_LEVEL defined in the CMake (or the
 * make command line) is greater or equal than the level required for that
 * type of log output.
 *
 * The format expected is the same as for printf(). For example:
 * INFO("Info %s.\n", "message")    -> '[INF]: Info message.'
 * WARN("Warning %s.\n", "message") ->'[WAR]: Warning message.'
 */
#define LOG_LEVEL_NONE      UINT8_C(0)
#define LOG_LEVEL_ERROR     UINT8_C(10)
#define LOG_LEVEL_NOTICE    UINT8_C(20)
#define LOG_LEVEL_WARNING   UINT8_C(30)
#define LOG_LEVEL_INFO      UINT8_C(40)
#define LOG_LEVEL_VERBOSE   UINT8_C(50)

/*
 * Define Log Markers corresponding to each log level which will
 * be embedded in the format string and is expected by tfm_log() to determine
 * the log level.
 */
#define LOG_MARKER_ERROR    "\xa"   /* 10 */
#define LOG_MARKER_NOTICE   "\x14"  /* 20 */
#define LOG_MARKER_WARNING  "\x1e"  /* 30 */
#define LOG_MARKER_INFO     "\x28"  /* 40 */
#define LOG_MARKER_VERBOSE  "\x32"  /* 50 */

/*
 * If the log output is too low then this macro is used in place of tf_log()
 * below. The intent is to get the compiler to evaluate the function call for
 * type checking and format specifier correctness but let it optimize it out.
 */
#define no_tfm_log(fmt, ...)                \
    do {                                    \
        if (false) {                        \
            tfm_log(fmt, ##__VA_ARGS__);    \
        }                                   \
    } while (false)

#ifndef LOG_LEVEL
#error "LOG_LEVEL not defined!"
#endif

#if LOG_LEVEL >= LOG_LEVEL_ERROR
# define ERROR(...)    tfm_log(LOG_MARKER_ERROR __VA_ARGS__)
#else
# define ERROR(...)    no_tfm_log(LOG_MARKER_ERROR __VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_NOTICE
# define NOTICE(...)    tfm_log(LOG_MARKER_NOTICE __VA_ARGS__)
#else
# define NOTICE(...)    no_tfm_log(LOG_MARKER_NOTICE __VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_WARNING
# define WARN(...)    tfm_log(LOG_MARKER_WARNING __VA_ARGS__)
#else
# define WARN(...)    no_tfm_log(LOG_MARKER_WARNING __VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_INFO
# define INFO(...)    tfm_log(LOG_MARKER_INFO __VA_ARGS__)
#else
# define INFO(...)    no_tfm_log(LOG_MARKER_INFO __VA_ARGS__)
#endif

#if LOG_LEVEL >= LOG_LEVEL_VERBOSE
# define VERBOSE(...)    tfm_log(LOG_MARKER_VERBOSE __VA_ARGS__)
#else
# define VERBOSE(...)    no_tfm_log(LOG_MARKER_VERBOSE __VA_ARGS__)
#endif


#if defined(__ICCARM__)
#pragma __printf_args
void tfm_log(const char *fmt, ...);
#else
__attribute__((format(printf, 1, 2)))
void tfm_log(const char *fmt, ...);
#endif

/* Function called to output a string to the terminal */
typedef void (*tfm_log_output_str)(const unsigned char *str, uint32_t len);

/* Function to register callback with the logging library */
void tfm_log_init(tfm_log_output_str output_func);

#endif /* __TF_M_LOG_H__ */
