/*
 * Copyright (c) 2017-2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SECURE_API_EXTENED_H__
#define __TFM_SECURE_API_EXTENED_H__

#include "string.h"
#include <stdint.h>

enum tfm_buffer_share_region_e {
    TFM_BUFFER_SHARE_DISABLE,
    TFM_BUFFER_SHARE_NS_CODE,
    TFM_BUFFER_SHARE_SCRATCH,
    TFM_BUFFER_SHARE_PRIV, /* only for TCB in level 2, all in level 1 */
    TFM_BUFFER_SHARE_DEFAULT,
};

extern int32_t tfm_core_set_buffer_area(enum tfm_buffer_share_region_e share);

#endif /* __TFM_SECURE_API_EXTENED_H__ */
