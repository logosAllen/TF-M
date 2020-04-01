/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_LIBSPRT_C_HEAP_H__
#define __TFM_LIBSPRT_C_HEAP_H__

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define HEAP_SUCCESS                 0
#define HEAP_ERROR_INVALID_INPUT    -1

struct chunk_head_t {
    struct chunk_head_t *prev; /* Point to previous chunk                */
    struct chunk_head_t *next; /* Point to next chunk                    */
    struct chunk_head_t *left; /* Left neighbour of the chunk            */
#ifdef GUARD_CHECKING
    unsigned int guard;        /* Chunk integrity checking               */
#endif
    unsigned short flag;       /* Flag to show the chunk is free or used */
    unsigned short size;       /* The chunk size                         */
    unsigned char ptr[];       /* Array format of the chunk              */
};

struct heap_info_t {
    struct chunk_head_t *used_chunk_list;
    struct chunk_head_t *free_chunk_list;
    size_t used_size;
    size_t free_size;
};

/**
 * \brief   Initialize heap block.
 *
 * \param[out] heap       Heap structure storing heap information
 * \param[in]  base       The pointer to the start of heap block
 * \param[in]  size       The size of the heap block
 *
 * \retval  HEAP_SUCCESS              Initialization succeed
 * \retval  HEAP_ERROR_INVALID_INPUT  Inputs are invalid
 */
int sprt_heap_init(struct heap_info_t *heap, void *base, size_t size);

/**
 * \brief   Heap allocation operation.
 *
 * \param[in] heap        Heap structure storing heap information
 * \param[in] size        The size in bytes to be allocated
 *
 * \return  The start address of the block allocated, and return NULL if failed.
 */
void *sprt_heap_alloc(struct heap_info_t *heap, size_t size);

/**
 * \brief   Heap free operation.
 *
 * \param[in] heap        Heap structure storing heap information
 * \param[in] ptr         The pointer to the block to free
 */
void sprt_heap_free(struct heap_info_t *heap, void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_LIBSPRT_C_HEAP_H__ */
