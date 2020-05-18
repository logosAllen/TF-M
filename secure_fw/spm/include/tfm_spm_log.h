/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SPM_LOG_H__
#define __TFM_SPM_LOG_H__

#include "tfm_hal_spm_logdev.h"

/* The SPM log levels */
#define TFM_SPM_LOG_LEVEL_DEBUG    2  /* All log APIs output */
#define TFM_SPM_LOG_LEVEL_RELEASE  1  /* All APIs output except SPMLOG_DBG */
#define TFM_SPM_LOG_LEVEL_SILENCE  0  /* All log APIs are suppressed */

#if (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_DEBUG)
/* Debug level, all log APIs output */

#define SPMLOG_DBGDATA(data, size) tfm_hal_output_spm_log(data, size, \
                                                       TFM_SPM_LOG_HAL_HINT_HEX
#define SPMLOG_INFDATA(data, size) tfm_hal_output_spm_log(data, size, \
                                                       TFM_SPM_LOG_HAL_HINT_HEX)
#define SPMLOG_ERRDATA(data, size) tfm_hal_output_spm_log(data, size, \
                                                       TFM_SPM_LOG_HAL_HINT_HEX)
#define SPMLOG_DBGMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg), \
                                                       TFM_SPM_LOG_HAL_HINT_MSG)
#define SPMLOG_INFMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg), \
                                                       TFM_SPM_LOG_HAL_HINT_MSG)
#define SPMLOG_ERRMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg), \
                                                       TFM_SPM_LOG_HAL_HINT_MSG)

#elif (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_RELEASE)
/* Release level, all log APIs output except SPMLOG_DBG */

#define SPMLOG_DBGDATA(data, size)
#define SPMLOG_INFDATA(data, size) tfm_hal_output_spm_log(data, size, \
                                                       TFM_SPM_LOG_HAL_HINT_HEX)
#define SPMLOG_ERRDATA(data, size) tfm_hal_output_spm_log(data, size, \
                                                       TFM_SPM_LOG_HAL_HINT_HEX)
#define SPMLOG_DBGMSG(msg)
#define SPMLOG_INFMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg), \
                                                       TFM_SPM_LOG_HAL_HINT_MSG)
#define SPMLOG_ERRMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg), \
                                                       TFM_SPM_LOG_HAL_HINT_MSG)

#elif (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_SILENCE)
/* Silence level, all log APIs are suppressed */

#define SPMLOG_DBGDATA(data, size)
#define SPMLOG_INFDATA(data, size)
#define SPMLOG_ERRDATA(data, size)
#define SPMLOG_DBGMSG(msg)
#define SPMLOG_INFMSG(msg)
#define SPMLOG_ERRMSG(msg)

#else
#error "Incorrect TFM_SPM_LOG_LEVEL value!"
#endif

#endif /* __TFM_SPM_LOG_H__ */
