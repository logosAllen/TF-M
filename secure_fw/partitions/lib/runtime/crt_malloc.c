/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "runtime_defs.h"
#include "sprt_partition_metadata_indicator.h"
#include "tfm_heap.h"

void *malloc(size_t size)
{
    struct runtime_metadata_t *p_rt_meta = PART_METADATA();
    void *addr = NULL;

    if (size == 0) {
        return NULL;
    }

    addr = tfm_heap_alloc(p_rt_meta->heap_instance, size);

    return addr;
}

void *calloc(size_t nitems, size_t size)
{
    struct runtime_metadata_t *p_rt_meta = PART_METADATA();
    void *addr = NULL;

    if (nitems == 0 || size == 0) {
        return NULL;
    }

    addr = tfm_heap_alloc(p_rt_meta->heap_instance, nitems * size);
    if (addr != NULL) {
        memset(addr, 0, nitems * size);
    }

    return addr;
}

void free(void *ptr)
{
    struct runtime_metadata_t *p_rt_meta = PART_METADATA();

    if (ptr == NULL) {
        return;
    }

    tfm_heap_free(p_rt_meta->heap_instance, ptr);
}
