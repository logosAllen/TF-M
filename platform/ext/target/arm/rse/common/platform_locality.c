/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "platform_locality.h"
#include <stdint.h>
#include "array.h"

struct locality_attr_t {
    int32_t client_id_base;
    int32_t client_id_limit;
};

static struct locality_attr_t target_locality[LOCALITY_TOTAL_COUNT];

int32_t tfm_plat_map_locality(int32_t client_id_base,
                              int32_t client_id_limit,
                              enum platform_locality_t locality)
{
    if ((locality == LOCALITY_RSE_S) ||
        (locality > ARRAY_SIZE(target_locality))) {
        return -1;
    }

    target_locality[locality].client_id_base = client_id_base;
    target_locality[locality].client_id_limit = client_id_limit;

    return 0;
}

enum platform_locality_t tfm_plat_get_locality(int32_t client_id)
{
    int i;

    if (client_id >= 0) {
        /* Secure partitions on RSE have positive value of client_id */
        return LOCALITY_RSE_S;
    }

    for (i = 0; i < ARRAY_SIZE(target_locality); i++) {
        if (((uint32_t)client_id >= (uint32_t)target_locality[i].client_id_base) &&
            ((uint32_t)client_id <= (uint32_t)target_locality[i].client_id_limit)) {
            return i;
        }
    }

    /* If client id is not within registered range, return default locality */
    return LOCALITY_DEFAULT;
}
