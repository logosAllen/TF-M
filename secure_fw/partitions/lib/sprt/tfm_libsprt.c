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
#include "tfm_libsprt_c_heap.h"

void sprt_main(void)
{
    struct sprt_runtime_t *meta = PARTITION_METADATA_INDICATOR;

    sprt_heap_init(&(meta->heap_instance), (void *)(meta->heap_sa),
                   meta->heap_sz);
    meta->thread_entry();

    /* Should not go here */
    psa_panic();
}
