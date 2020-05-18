/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_SPM_LOGDEV_H__
#define __TFM_HAL_SPM_LOGDEV_H__

#include <stdint.h>
#include <stdlib.h>

/*
 * Two default hints for the outputting type. HAL implementation can choose if
 * they would care the hint, and the first two bytes must be 0xfc79.
 */

#define TFM_SPM_LOG_HI_PATTERN   0xfc79UL

/* Means the input is a binary */
#define TFM_SPM_LOG_HAL_HINT_HEX  ((TFM_SPM_LOG_HI_PATTERN << 16) | 1)
/* Means the input is a string */
#define TFM_SPM_LOG_HAL_HINT_MSG  ((TFM_SPM_LOG_HI_PATTERN << 16) | 2)

/**
 * \brief HAL API for SPM log system
 *
 * \param[in]   p        Pointer to data
 * \param[in]   sz       Size of data
 * \param[in]   hint     Hints for the log system input
 */
void tfm_hal_output_spm_log(void *p, size_t sz, uint32_t hint);

#endif /* __TFM_HAL_SPM_LOGDEV_H__ */