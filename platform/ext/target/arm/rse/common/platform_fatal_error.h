/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PLATFORM_FATAL_ERROR_H__
#define __PLATFORM_FATAL_ERROR_H__

#include <stdint.h>
#include <stddef.h>

#include "rse_subplatform_fatal_error.h"

#include "device_definition.h"

#ifdef HALT_ON_FATAL_ERROR

#define ERROR_HALT() do { \
    while(1); \
} while(0);

#else

#define ERROR_HALT() do { \
} while(0);

#endif /* HALT_ON_FATAL_ERROR */

#ifdef LOG_ERRORS

#define FATAL_ERR(x) do { \
    do {\
        uint32_t foo; \
        char err_file[] = __FILE__; \
        uint32_t err_line = __LINE__; \
        extern uint32_t stdio_is_initialized; \
        enum lcm_tp_mode_t tp_mode = LCM_TP_MODE_PCI; \
        enum lcm_lcs_t lcs = LCM_LCS_SE; \
        enum lcm_bool_t sp_enabled = LCM_TRUE; \
        if (stdio_is_initialized) { \
            stdio_is_initialized = false; \
            if (lcm_get_tp_mode(&LCM_DEV_S, &tp_mode) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (lcm_get_lcs(&LCM_DEV_S, &lcs) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (lcm_get_sp_enabled(&LCM_DEV_S, &sp_enabled) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (tp_mode == LCM_TP_MODE_TCI || (lcs != LCM_LCS_SE && sp_enabled != LCM_TRUE)) { \
                rse_subplatform_fatal_err(err_file, sizeof(err_file), \
                                          err_line, &foo); \
            stdio_is_initialized = true; \
            } \
        } \
    } while(0); \
    ERROR_HALT(); \
} while(0); x;

#define NONFATAL_ERR(x) do { \
    do {\
        uint32_t foo; \
        char err_file[] = __FILE__; \
        uint32_t err_line = __LINE__; \
        extern uint32_t stdio_is_initialized; \
        enum lcm_tp_mode_t tp_mode = LCM_TP_MODE_PCI; \
        enum lcm_lcs_t lcs = LCM_LCS_SE; \
        enum lcm_bool_t sp_enabled = LCM_TRUE; \
        if (stdio_is_initialized) { \
            stdio_is_initialized = false; \
            if (lcm_get_tp_mode(&LCM_DEV_S, &tp_mode) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (lcm_get_lcs(&LCM_DEV_S, &lcs) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (lcm_get_sp_enabled(&LCM_DEV_S, &sp_enabled) != LCM_ERROR_NONE) { \
                stdio_is_initialized = true; \
                break; \
            } \
            if (tp_mode == LCM_TP_MODE_TCI || (lcs != LCM_LCS_SE && sp_enabled != LCM_TRUE)) { \
                rse_subplatform_nonfatal_err(err_file, sizeof(err_file), \
                                             err_line, &foo); \
            } \
        } \
    } while(0); \
} while(0); x;

#else

#define FATAL_ERR(x) ERROR_HALT();x
#define NONFATAL_ERR(x) x

#endif /* LOG_ERRORS */

#endif /* __PLATFORM_FATAL_ERROR_H__ */
