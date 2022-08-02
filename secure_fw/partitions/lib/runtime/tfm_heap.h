/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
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

/**
 * \brief   Initialize heap block.
 *
 * \param[in]  buffer     The pointer to the start of heap block
 * \param[in]  size       The size of the heap block
 *
 * \retval  Pointer to an initialized heap instance  Initialization succeed
 * \retval  NULL          Invalid inputs caused initialization fail
 */
void *tfm_heap_init(void *buffer, size_t size);

/**
 * \brief   Heap allocation operation.
 *
 * \param[in] heap        Heap structure containing heap information
 * \param[in] size        The size in bytes to be allocated
 *
 * \return  The start address of the block allocated, or return NULL if failed.
 */
void *tfm_heap_alloc(void *heap, size_t size);

/**
 * \brief   Heap free operation.
 *
 * \param[in] heap        Heap structure containing heap information
 * \param[in] ptr         The pointer to the block to free
 */
void tfm_heap_free(void *heap, void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HEAP_H__ */
