/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include "sprt_partition_metadata_indicator.h"
#include "tfm_libsprt.h"
#include "psa/service.h"

void sprt_main(void)
{
    struct sprt_runtime_t *meta =
                     (struct sprt_runtime_t *)PARTITION_METADATA_INDICATOR();

    meta->thread_entry();

    /* Should not go here */
    psa_panic();
}
