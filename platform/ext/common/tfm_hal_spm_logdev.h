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
 * SPM output API to combine message and value together as a joint message,
 * and call the HAL API tfm_hal_output_spm_log.
 * msg:   a message in HEX string
 * len:   the length of the message
 * value: a value need to be output
 */
spm_log_msgval(const char *msg, size_t len, uint32_t value)

/*
 * \brief HAL API for SPM log system
 *
 * \param[in]   str       Data of the message
 * \param[in]   len       Size of the message
 */
int32_t tfm_hal_output_spm_log(const unsigned char *str, uint32_t len);

#endif /* __TFM_HAL_SPM_LOGDEV_H__ */