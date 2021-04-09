/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __PSA_CTRL_PARAM_H__
#define __PSA_CTRL_PARAM_H__

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define MAX_TYPE_VALUE INT16_MAX

#define CTRL_PARAM(type, in_len, out_len) \
        ((((uint32_t)out_len)<<24) | (((uint32_t)in_len)<<16) | (uint32_t)(uint16_t)type)

#ifdef __cplusplus
}
#endif

#endif /* __PSA_CTRL_PARAM_H__ */
