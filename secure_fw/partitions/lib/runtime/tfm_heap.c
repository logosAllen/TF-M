/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_heap.h"
#include "tfm_sp_log.h"

#define CHUNK_FLAG_FREE      0
#define CHUNK_FLAG_USED      1

#ifdef GUARD_CHUNKS
#define GUARD_MAGIC          0xA151
#endif

struct chunk_t {
    struct chunk_t *prev;  /* Previous chunk in current list.            */
    struct chunk_t *next;  /* Next chunk in current list.                */
    struct chunk_t *left;  /* Left neighbour in physical.                */
    uint16_t        guard; /* Integrity guard / alignment padding.       */
    uint16_t        flag;  /* Used or free.                              */
    size_t          size;  /* The chunk size excluding the chunk struct. */
    unsigned char   ptr[]; /* Data pointer of allocated chunk.           */
};

struct heap_info_t {
    struct chunk_t *used_chunk_list;
    struct chunk_t *free_chunk_list;
    size_t          used_size;
    size_t          free_size;
};

/*
 * Manage memory in given range, allocate required size of memory chunks and
 * return address. Fragment management while freeing chunks.
 *
 * Chunk is organized in ring.
 * Chunk info:
 *             +---------------------------------+
 *             v                                 v
 * +-----------+----------------+----------------+----------------+----------------+
 * | heap info | chunk A (free) | chunk B (used) | chunk C (free) | chunk D (used) |
 * +-----------+----------------+----------------+----------------+----------------+
 *                              ^                                 ^
 *                              +---------------------------------+
 * Free chunks and used chunks are chained respectively.
 * Neighbors are known by each chunk for merging free chunks.
 */

/* Free list and used list */
#define CHUNK_LIST_NUM        2

/* Four bytes alignment */
#define CHUNK_BODY_SIZE_MIN   4
#define CHUNK_BODY_SIZE_ALIGN(size) (((size) + CHUNK_BODY_SIZE_MIN - 1) &   \
                                    ~(CHUNK_BODY_SIZE_MIN - 1))

#define PTR_TO_CHUNK(ptr)                                                   \
    (struct chunk_t *)((unsigned char *)ptr - sizeof(struct chunk_t))

#define RIGHT_CHUNK(p_chunk) (struct chunk_t *)&p_chunk->ptr[p_chunk->size]

/*
 * Find the chunk with smallest size that meets the required size.
 * If all the chunks are smaller than the provided size, then return the
 * smallest chunk.
 */
static struct chunk_t *find_chunk_by_size(struct chunk_t *head, size_t size)
{
    struct chunk_t *p_chunk = head;

    if (p_chunk == NULL) {
        return NULL;
    }

    /* Search reverse clockwise if size is smaller than head */
    if (head->size > size) {
        while (p_chunk->prev != head &&
               p_chunk->size > size &&
               p_chunk->prev->size <= p_chunk->size) {
            p_chunk = p_chunk->prev;
        }
    } else {
        /* Search clockwise if size is larger than head */
        while (p_chunk->next != head &&
               p_chunk->size < size &&
               p_chunk->size <= p_chunk->next->size) {
            p_chunk = p_chunk->next;
        }
    }

    if (p_chunk->size < size) {
        p_chunk = p_chunk->next;
    }

#ifdef GUARD_CHUNKS
    if (p_chunk->guard != GUARD_MAGIC) {
        LOG_ERRFMT("Warning: GUARD destroyed!\n");
    }
#endif

    return p_chunk;
}

static void insert_chunk(struct chunk_t **head, struct chunk_t *node)
{
    struct chunk_t *p_chunk;

    if (node == NULL) {
        return;
    }

    p_chunk = find_chunk_by_size(*head, node->size);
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

static struct chunk_t *remove_chunk(struct chunk_t **head, struct chunk_t *node)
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

void *tfm_heap_init(void *buffer, size_t size)
{
    struct chunk_t *p_chunk;
    struct heap_info_t *heap;

    size &= ~(CHUNK_BODY_SIZE_MIN - 1);

    if (buffer == NULL ||
        size < CHUNK_LIST_NUM * sizeof(struct chunk_t) +
               CHUNK_BODY_SIZE_MIN        +
               sizeof(struct heap_info_t)) {
        return NULL;
    }

    heap = (struct heap_info_t *)buffer;
    heap->free_chunk_list = NULL;
    heap->used_chunk_list = NULL;

    /* First the biggest free chunk */
    p_chunk = (struct chunk_t *)(buffer + sizeof(struct heap_info_t));
    p_chunk->next = p_chunk;
    p_chunk->prev = p_chunk;
    p_chunk->left = NULL;
    p_chunk->flag = CHUNK_FLAG_FREE;
#ifdef GUARD_CHUNKS
    p_chunk->guard = GUARD_MAGIC;
#endif
    p_chunk->size = size - (CHUNK_LIST_NUM * sizeof(struct chunk_t) + sizeof(struct heap_info_t));
    heap->free_chunk_list = p_chunk;
    heap->free_size = p_chunk->size;

    /* Then the used chunk (End chunk) */
    p_chunk = RIGHT_CHUNK(p_chunk);
    p_chunk->next = p_chunk;
    p_chunk->prev = p_chunk;
    p_chunk->left = heap->free_chunk_list;
    p_chunk->flag = CHUNK_FLAG_USED;
#ifdef GUARD_CHUNKS
    p_chunk->guard = GUARD_MAGIC;
#endif
    p_chunk->size = 0;
    heap->used_chunk_list = p_chunk;
    heap->used_size = 0;

    return (void *)heap;
}

void *tfm_heap_alloc(void *heap, size_t size)
{
    struct heap_info_t *heap_info = heap;
    struct chunk_t *p_chunk, *right_chunk, *new_chunk;

    if (heap == NULL || size == 0) {
        return NULL;
    }

    size = CHUNK_BODY_SIZE_ALIGN(size);

    p_chunk = find_chunk_by_size(heap_info->free_chunk_list, size);
    if (p_chunk == NULL || p_chunk->size < size) {
        return NULL;
    }

    /* Found a candidate, check if it can be split */
    if (p_chunk->size >= size + sizeof(struct chunk_t) + CHUNK_BODY_SIZE_MIN) {
        new_chunk = (struct chunk_t *)&p_chunk->ptr[size];
        new_chunk->size = p_chunk->size - (size + sizeof(struct chunk_t));
        new_chunk->left = p_chunk;
        new_chunk->flag = CHUNK_FLAG_FREE;
#ifdef GUARD_CHUNKS
        new_chunk->guard = GUARD_MAGIC;
#endif

        /* Update p_chunk size since it has been split */
        p_chunk->size = size;

        /* Update RIGHT chunk left neighbour */
        right_chunk = RIGHT_CHUNK(new_chunk);
        right_chunk->left = new_chunk;

        heap_info->free_size -= sizeof(struct chunk_t);
        insert_chunk(&heap_info->free_chunk_list, new_chunk);
    }

    /* LRU mechanism - update free-chunk header before p_chunk is picked */
    heap_info->free_chunk_list = p_chunk->next;

    p_chunk->flag = CHUNK_FLAG_USED;
    remove_chunk(&heap_info->free_chunk_list, p_chunk);
    insert_chunk(&heap_info->used_chunk_list, p_chunk);

    heap_info->used_size += p_chunk->size;
    heap_info->free_size -= p_chunk->size;

    return p_chunk->ptr;
}

void tfm_heap_free(void *heap, void *ptr)
{
    struct heap_info_t *heap_info = heap;
    struct chunk_t *p_chunk = PTR_TO_CHUNK(ptr);
    struct chunk_t *p_right = RIGHT_CHUNK(p_chunk);

    if (remove_chunk(&heap_info->used_chunk_list, p_chunk) == NULL) {
        return;
    }

    p_chunk->flag = CHUNK_FLAG_FREE;
    heap_info->used_size -= p_chunk->size;
    heap_info->free_size += p_chunk->size;

    /* Merge with left chunk if possible */
    if (p_chunk->left && p_chunk->left->flag == CHUNK_FLAG_FREE) {
        /* Size changed, remove from free chunk list and re-insert later */
        remove_chunk(&heap_info->free_chunk_list, p_chunk->left);
        p_chunk->left->size += p_chunk->size + sizeof(struct chunk_t);
        p_chunk = p_chunk->left;
        heap_info->free_size += sizeof(struct chunk_t);
    }

    /* Then merge right block if possible */
    if (p_right->flag == CHUNK_FLAG_FREE) {
        p_chunk->size += p_right->size + sizeof(struct chunk_t);
        heap_info->free_size += sizeof(struct chunk_t);
        remove_chunk(&heap_info->free_chunk_list, p_right);
        /* Update neighbour's info */
        p_right = RIGHT_CHUNK(p_right);
    }
    p_right->left = p_chunk;
    insert_chunk(&heap_info->free_chunk_list, p_chunk);
}
