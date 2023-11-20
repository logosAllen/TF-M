
/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "tfm_plat_defs.h"

#define MAX_MAILBOX_NUMBER  1

struct client_id_region_t {
    int32_t base;
    int32_t limit;
    void *owner;
};

static struct client_id_region_t client_id_regions[MAX_MAILBOX_NUMBER];

int32_t tfm_multi_core_hal_register_client_id_range(void *owner,
                                                    int32_t client_id_base,
                                                    int32_t client_id_limit)
{
    if (owner == NULL) {
        return -1;
    }
    for (uint8_t i = 0; i < MAX_MAILBOX_NUMBER; i++) {
        if (client_id_regions[i].owner == NULL) {
            client_id_regions[i].base = client_id_base;
            client_id_regions[i].limit = client_id_limit;
            client_id_regions[i].owner = owner;
            return 0;
        }
    }
    return -1;
}

int32_t tfm_multi_core_hal_client_id_translate(void *owner,
                                               int32_t client_id_in,
                                               int32_t *client_id_out)
{
    uint8_t i;
    int32_t base, limit;

    if (client_id_out == NULL) {
        return -1;
    }
    if (client_id_in >= 0) {
        return -1;
    }

    for (i = 0; i < MAX_MAILBOX_NUMBER; i++) {
        if (client_id_regions[i].owner == owner) {
            base = client_id_regions[i].base;
            limit = client_id_regions[i].limit;
            break;
        }
    }
    if (i == MAX_MAILBOX_NUMBER) {
        return -1;
    }

    if ((client_id_in + base < limit) ||
       (limit - base > client_id_in)){
        return -1;
    }
    *client_id_out = base + client_id_in;
    return 0;
}
