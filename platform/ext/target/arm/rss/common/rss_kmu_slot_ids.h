/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSS_KMU_SLOT_IDS_H__
#define __RSS_KMU_SLOT_IDS_H__

#include "kmu_drv.h"

#ifdef __cplusplus
extern "C" {
#endif

enum rss_kmu_slot_id_t {
    RSS_KMU_SLOT_VHUK = KMU_USER_SLOT_MIN,
    RSS_KMU_SLOT_CPAK_SEED,
    RSS_KMU_SLOT_DAK_SEED,
    RSS_KMU_SLOT_SESSION_KEY_0,
    RSS_KMU_SLOT_SESSION_KEY_1,
};

#ifdef __cplusplus
}
#endif

#endif /* __RSS_KMU_SLOT_IDS_H__ */
