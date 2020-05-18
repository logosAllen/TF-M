/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SPM_LOG_H__
#define __TFM_SPM_LOG_H__

#include <stdlib.h>
#include "tfm_hal_spm_logdev.h"

/* The SPM log levels */
#define TFM_SPM_LOG_LEVEL_DEBUG    2  /* All log APIs output */
#define TFM_SPM_LOG_LEVEL_RELEASE  1  /* \
                                       * All log APIs output except SPMLOG_DBG \
                                       * and SPMLOG_DBGMSGVAL \
                                       */
#define TFM_SPM_LOG_LEVEL_SILENCE  0  /* All log APIs are suppressed */

#if (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_DEBUG)
/* Debug level, all log APIs output */

#define SPMLOG_DBGMSGVAL(msg, val) spm_log_msgval(msg, sizeof(msg), val)

#define SPMLOG_INFMSGVAL(msg, val) spm_log_msgval(msg, sizeof(msg), val)

#define SPMLOG_ERRMSGVAL(msg, val) spm_log_msgval(msg, sizeof(msg), val)

#define SPMLOG_DBGMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg))

#define SPMLOG_INFMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg))

#define SPMLOG_ERRMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg))

#elif (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_RELEASE)
/* Release level, all log APIs output except SPMLOG_DBG and SPMLOG_DBGMSGVAL */

#define SPMLOG_DBGMSGVAL(msg, val)

#define SPMLOG_INFMSGVAL(msg, val) spm_log_msgval(msg, sizeof(msg), val)

#define SPMLOG_ERRMSGVAL(msg, val) spm_log_msgval(msg, sizeof(msg), val)

#define SPMLOG_DBGMSG(msg)

#define SPMLOG_INFMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg))

#define SPMLOG_ERRMSG(msg) tfm_hal_output_spm_log(msg, sizeof(msg))

#elif (TFM_SPM_LOG_LEVEL == TFM_SPM_LOG_LEVEL_SILENCE)
/* Silence level, all log APIs are suppressed */

#define SPMLOG_DBGMSGVAL(msg, val)

#define SPMLOG_INFMSGVAL(msg, val)

#define SPMLOG_ERRMSGVAL(msg, val)

#define SPMLOG_DBGMSG(msg)

#define SPMLOG_INFMSG(msg)

#define SPMLOG_ERRMSG(msg)

#else
#error "Incorrect TFM_SPM_LOG_LEVEL value!"
#endif

/**
 * \brief SPM output API to combine message and value together as a joint
 *        message, and call the HAL API tfm_hal_output_spm_log.
 *
 * \param[in]  msg    a message in HEX string
 * \param[in]  len    the length of the message
 * \param[in]  value  a value need to be output
 */
void spm_log_msgval(const char *msg, size_t len, uint32_t value);

#endif /* __TFM_SPM_LOG_H__ */
