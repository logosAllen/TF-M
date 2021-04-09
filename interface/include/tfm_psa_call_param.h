/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PSA_CALL_PARAM_H__
#define __TFM_PSA_CALL_PARAM_H__

#ifdef __cplusplus
extern "C" {
#endif

union control_param_t {
    struct composited_param_t {
        int16_t type;
        uint8_t in_len;
        uint8_t out_len;
    } param_composited;

    uint32_t param_u32;
};

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PSA_CALL_PARAM_H__ */
