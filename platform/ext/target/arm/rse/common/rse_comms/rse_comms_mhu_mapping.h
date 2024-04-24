/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_COMMS_MHU_MAPPING_H__
#define __RSE_COMMS_MHU_MAPPING_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "device_definition.h"

#ifdef __cplusplus
extern "C" {
#endif

void *mhu_id_to_mhu_sender_dev(uint32_t mhu_idx);
void *mhu_id_to_mhu_receiver_dev(uint32_t mhu_idx);

static inline bool rse_comms_mhu_is_enabled(uint32_t mhu_idx) {
    return (mhu_idx < RSE_MHU_AMOUNT
         && mhu_id_to_mhu_sender_dev(mhu_idx) != NULL
         && mhu_id_to_mhu_receiver_dev(mhu_idx) != NULL);
}

#ifdef __cplusplus
}
#endif

#endif /* __RSE_COMMS_MHU_MAPPING_H__ */
