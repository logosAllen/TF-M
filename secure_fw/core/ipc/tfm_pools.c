/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include "tfm_thread.h"
#include "tfm_wait.h"
#include "psa_client.h"
#include "psa_service.h"
#include "tfm_internal_defines.h"
#include "cmsis_compiler.h"
#include "tfm_utils.h"
#include "tfm_list.h"
#include "tfm_pools.h"
#include "secure_utilities.h"

static struct tfm_list_node_t p_pool_head = {NULL, NULL};

int32_t tfm_pool_register(void *buffer, size_t bufsz,
                          size_t chunksz, size_t num)
{
    struct tfm_pool_instance_t *pool;
    struct tfm_pool_chunk_t *pchunk;
    size_t i;

    if (!p_pool_head.next) {
        tfm_list_init(&p_pool_head);
    }

    /* Ensure buffer is large enough */
    if (!buffer || bufsz < POOL_HEAD_SIZE || num == 0) {
        return IPC_ERROR_BAD_PARAMETERS;
    }

    if (bufsz != ((chunksz + sizeof(struct tfm_pool_chunk_t)) * num +
        sizeof(struct tfm_pool_instance_t))) {
        return IPC_ERROR_BAD_PARAMETERS;
    }

    /* Buffer should be BSS cleared but clear it again */
    tfm_memset(buffer, 0, bufsz);

    /* Chain pool chunks */
    pool = (struct tfm_pool_instance_t *)buffer;
    tfm_list_init(&pool->chunks_list);

    pchunk = (struct tfm_pool_chunk_t *)pool->chunks;
    for (i = 0; i < num; i++) {
        pchunk->pool = pool;
        tfm_list_add_tail(&pool->chunks_list, &pchunk->list);
        pchunk = (struct tfm_pool_chunk_t *)&pchunk->data[chunksz];
    }

    /* Prepare instance and insert to pool list */
    pool->chunksz = chunksz;

    tfm_list_add_tail(&p_pool_head, &pool->list);

    return IPC_SUCCESS;
}

void *tfm_pool_alloc(size_t size)
{
    struct tfm_list_node_t *node;
    struct tfm_pool_instance_t *pool;
    struct tfm_pool_chunk_t *pchunk;

    if (tfm_list_is_empty(&p_pool_head)) {
        return NULL;
    }

    TFM_LIST_FOR_EACH(node, &p_pool_head) {
        pool = TFM_TO_CONTAINER(node, struct tfm_pool_instance_t, list);
        if (pool->chunksz == size) {
            break;
        }
    }

    if (pool->chunksz != size) {
        return NULL;
    }

    if (tfm_list_is_empty(&pool->chunks_list)) {
        return NULL;
    }

    node = tfm_list_first_node(&pool->chunks_list);
    pchunk = TFM_TO_CONTAINER(node, struct tfm_pool_chunk_t, list);

    /* Remove node from list node, it will be added when pool free */
    tfm_list_del_node(node);

    /* FIXME: Move current pool to head for LRU */
    tfm_list_del_node(&pool->list);
    tfm_list_insert_first(&p_pool_head, &pool->list);

    return &pchunk->data;
}

void tfm_pool_free(void *ptr)
{
    struct tfm_pool_chunk_t *pchunk;
    struct tfm_pool_instance_t *pool;

    pchunk = TFM_TO_CONTAINER(ptr, struct tfm_pool_chunk_t, data);
    pool = (struct tfm_pool_instance_t *)pchunk->pool;
    tfm_list_add_tail(&pool->chunks_list, &pchunk->list);
}
