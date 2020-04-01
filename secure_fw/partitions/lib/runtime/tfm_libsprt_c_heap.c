/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_libsprt_c_heap.h"

/*
 * Manage memory in given range, allocate required size of memory chunks and
 * return address. Fragment management while freeing chunks.
 *
 * Chunk is organized in ring.
 * Chunk info:
 *         +---------------------------------+
 *         v                                 v
 * +----------------+----------------+----------------+----------------+
 * | chunk A (free) | chunk B (used) | chunk C (free) | chunk D (used) |
 * +----------------+----------------+----------------+----------------+
 *                          ^                                 ^
 *                          +---------------------------------+
 * Free chunks and used chunks are chained respectively.
 * Neighbours are known by each chunk for merging free chunks.
 */

#define CHUNK_FLAG_FREE      0
#define CHUNK_FLAG_USED      1

#ifdef GUARD_CHECKING
#define GUARD_MAGIC          0x5151a151
#endif

/* Four bytes alignment */
#define CHUNK_BODY_SIZE_MIN   4
#define CHUNK_BODY_SIZE_ALIGN(size) ((size + CHUNK_BODY_SIZE_MIN - 1) &   \
                                    ~(CHUNK_BODY_SIZE_MIN - 1))

#define PTR_TO_CHUNK(ptr)                                                 \
    (struct chunk_head_t *)((unsigned char *)ptr - sizeof(struct chunk_head_t))

#define RIGHT_CHUNK(p_chunk) (struct chunk_head_t *)&p_chunk->ptr[p_chunk->size]

/*
 * Find the chunk that the size just larger than the provided size.
 * If all the chunks are smaller than the provided size, then return the
 * smallest chunk.
 */
static struct chunk_head_t *find_chunk_by_size(struct chunk_head_t **head,
                                               size_t size)
{
    struct chunk_head_t *p_chunk = *head;

    if (p_chunk == NULL) {
        return NULL;
    }

    /* Search reverse clockwise if size is smaller than head */
    if ((*head)->size > (unsigned short)size) {
        while (p_chunk->prev != (*head) &&
               p_chunk->size > (unsigned short)size &&
               p_chunk->prev->size <= p_chunk->size) {
            p_chunk = p_chunk->prev;
        }
    } else {
        /* Search clockwise if size is larger than head */
        while (p_chunk->next != (*head) &&
               p_chunk->size < (unsigned short)size &&
               p_chunk->size <= p_chunk->next->size) {
            p_chunk = p_chunk->next;
        }
    }

    if (p_chunk->size < (unsigned short)size) {
        p_chunk = p_chunk->next;
    }

#ifdef GUARD_CHECKING
    if (p_chunk->guard != GUARD_MAGIC) {
        LOG_MSG("Warning: GUARD destroyed!\n");
    }
#endif

    return p_chunk;
}

static void insert_chunk(struct chunk_head_t **head, struct chunk_head_t *node)
{
    struct chunk_head_t *p_chunk;

    if (node == NULL) {
        return;
    }

    p_chunk = find_chunk_by_size(head, node->size);
    if (p_chunk == NULL) {
        *head = node;
        node->prev = node;
        node->next = node;
    } else {
        node->next = p_chunk;
        node->prev = p_chunk->prev;
        p_chunk->prev->next = node;
        p_chunk->prev = node;
    }
}

static struct chunk_head_t *remove_chunk(struct chunk_head_t **head,
                                         struct chunk_head_t *node)
{
    /* Freeing tail node is not permitted */
    if (node == NULL || node->size == 0) {
        return NULL;
    }

    /* Found it, remove, do not set next/prev to NULL */
    node->prev->next = node->next;
    node->next->prev = node->prev;

    if (*head == node) {
        if (node->next != node) {
            *head = node->next;
        } else {
            *head = NULL;
        }
    }

    return node;
}

int sprt_heap_init(struct heap_info_t *heap, void *base, size_t size)
{
    struct chunk_head_t *p_chunk;

    size &= ~(CHUNK_BODY_SIZE_MIN - 1);

    if (base == NULL ||
        size < 2 * sizeof(struct chunk_head_t) + CHUNK_BODY_SIZE_MIN) {
        return HEAP_ERROR_INVALID_INPUT;
    }

    heap->free_chunk_list = NULL;
    heap->used_chunk_list = NULL;

    /* First the biggest free chunk */
    p_chunk = (struct chunk_head_t *)base;
    p_chunk->next = p_chunk;
    p_chunk->prev = p_chunk;
    p_chunk->left = NULL;
    p_chunk->flag = CHUNK_FLAG_FREE;
#ifdef GUARD_CHECKING
    p_chunk->guard = GUARD_MAGIC;
#endif
    p_chunk->size = (unsigned short)(size - 2 * sizeof(struct chunk_head_t));
    heap->free_chunk_list = p_chunk;
    heap->free_size = p_chunk->size;

    /* Then the used chunk (End chunk) */
    p_chunk = RIGHT_CHUNK(p_chunk);
    p_chunk->next = p_chunk;
    p_chunk->prev = p_chunk;
    p_chunk->left = heap->free_chunk_list;
    p_chunk->flag = CHUNK_FLAG_USED;
#ifdef GUARD_CHECKING
    p_chunk->guard = GUARD_MAGIC;
#endif
    p_chunk->size = 0;
    heap->used_chunk_list = p_chunk;
    heap->used_size = 0;

    return HEAP_SUCCESS;
}

void *sprt_heap_alloc(struct heap_info_t *heap, size_t size)
{
    struct chunk_head_t *p_chunk, *right_chunk, *new_chunk;

    if (size == 0) {
        return NULL;
    }

    size = CHUNK_BODY_SIZE_ALIGN(size);

    p_chunk = find_chunk_by_size(&heap->free_chunk_list, size);
    if (p_chunk == NULL || p_chunk->size < (unsigned short)size) {
        return NULL;
    }

    p_chunk->flag = CHUNK_FLAG_USED;

    /* Found a candidate, check if it can be split */
    if (p_chunk->size >= (unsigned short)(size + sizeof(struct chunk_head_t) +
        CHUNK_BODY_SIZE_MIN)) {
        new_chunk = (struct chunk_head_t *)&p_chunk->ptr[size];
        new_chunk->size = p_chunk->size -
                          (unsigned short)(size + sizeof(struct chunk_head_t));
        new_chunk->left = p_chunk;
        new_chunk->flag = CHUNK_FLAG_FREE;
#ifdef GUARD_CHECKING
        new_chunk->guard = GUARD_MAGIC;
#endif

        /* Update p_chunk size since it has been split */
        p_chunk->size = (unsigned short)size;

        /* Update RIGHT chunk left neighbour */
        right_chunk = RIGHT_CHUNK(new_chunk);
        right_chunk->left = new_chunk;

        heap->free_size -= sizeof(struct chunk_head_t);
        insert_chunk(&heap->free_chunk_list, new_chunk);
    }

    /* LRU mechianism - update free-chunk header before p_chunk is picked */
    heap->free_chunk_list = p_chunk->next;

    remove_chunk(&heap->free_chunk_list, p_chunk);
    insert_chunk(&heap->used_chunk_list, p_chunk);

    heap->used_size += p_chunk->size;
    heap->free_size -= p_chunk->size;

    return p_chunk->ptr;
}

void sprt_heap_free(struct heap_info_t *heap, void *ptr)
{
    struct chunk_head_t *p_chunk = PTR_TO_CHUNK(ptr);
    struct chunk_head_t *p_right = RIGHT_CHUNK(p_chunk);

    if (remove_chunk(&heap->used_chunk_list, p_chunk) == NULL) {
        return;
    }

    p_chunk->flag = CHUNK_FLAG_FREE;
    heap->used_size -= p_chunk->size;
    heap->free_size += p_chunk->size;

    /* Merge with left chunk if possible */
    if (p_chunk->left && p_chunk->left->flag == CHUNK_FLAG_FREE) {
        /* Size changed, remove from free chunk list and re-insert later */
        remove_chunk(&heap->free_chunk_list, p_chunk->left);
        p_chunk->left->size += p_chunk->size + sizeof(struct chunk_head_t);
        p_chunk = p_chunk->left;
        heap->free_size += sizeof(struct chunk_head_t);
    }

    /* Then merge right block if possible */
    if (p_right->flag == CHUNK_FLAG_FREE) {
        p_chunk->size += p_right->size + sizeof(struct chunk_head_t);
        heap->free_size += sizeof(struct chunk_head_t);
        remove_chunk(&heap->free_chunk_list, p_right);
        /* Update neighbour's info */
        p_right = RIGHT_CHUNK(p_right);
    }
    p_right->left = p_chunk;
    insert_chunk(&heap->free_chunk_list, p_chunk);
}
