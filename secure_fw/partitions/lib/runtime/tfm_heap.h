/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HEAP_H__
#define __TFM_HEAP_H__

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CHUNK_FLAG_FREE      0
#define CHUNK_FLAG_USED      1

#ifdef GUARD_CHUNKS
#define GUARD_MAGIC          0xA151
#endif

struct chunk_t {
    struct chunk_t *prev;  /* Previous chunk in current list.      */
    struct chunk_t *next;  /* Next chunk in current list.          */
    struct chunk_t *left;  /* Left nighbour in physical.           */
    uint16_t        guard; /* Integrity guard / alignment padding. */
    uint16_t        flag;  /* Used or free.                        */
    size_t          size;  /* The chunk size                       */
    unsigned char   ptr[]; /* Data pointer of allocated chunk.     */
};

struct heap_info_t {
    struct chunk_t *used_chunk_list;
    struct chunk_t *free_chunk_list;
    size_t          used_size;
    size_t          free_size;
};

/**
 * \brief   Initialize heap block.
 *
 * \param[in]  base       The pointer to the start of heap block
 * \param[in]  size       The size of the heap block
 *
 * \retval  Pointer to an initialized heap instance  Initialization succeed
 * \retval  NULL          Invalid inputs caused initialziation fail
 */
void *tfm_heap_init(void *buffer, size_t size);

/**
 * \brief   Heap allocation operation.
 *
 * \param[in] heap        Heap structure storing heap information
 * \param[in] size        The size in bytes to be allocated
 *
 * \return  The start address of the block allocated, and return NULL if failed.
 */
void *tfm_heap_alloc(struct heap_info_t *heap, size_t size);

/**
 * \brief   Heap free operation.
 *
 * \param[in] heap        Heap structure storing heap information
 * \param[in] ptr         The pointer to the block to free
 */
void tfm_heap_free(struct heap_info_t *heap, void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HEAP_H__ */
