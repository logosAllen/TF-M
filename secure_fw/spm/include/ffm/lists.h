/*
 * Copyright (c) 2018-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __LISTS_H__
#define __LISTS_H__

/* Bi-directional list structure */
struct bi_list_node_t {
    struct bi_list_node_t *prev;
    struct bi_list_node_t *next;
};

/* Init an empty ring node */
#define BI_LIST_INIT_RING(node) do {              \
    (node)->next = node;                          \
    (node)->prev = node;                          \
} while(0)

/* Add one node into list as the head. */
#define BI_LIST_ADD_RING_HEAD(head, node) do {    \
    (node)->next = (head)->next;                  \
    (node)->prev = head;                          \
    (head)->next->prev = node;                    \
    (head)->next = node;                          \
} while(0)

/* Add one node into list as the tail (prev) of head. */
#define BI_LIST_ADD_RING_TAIL(head, node) do {    \
    (head)->prev->next = node;                    \
    (node)->prev = (head)->prev;                  \
    (head)->prev = node;                          \
    (node)->next = head;                          \
} while(0)

/* Remove one node from the list. */
#define BI_LIST_REMOVE_RING_NODE(node) do       { \
    (node)->prev->next = (node)->next;            \
    (node)->next->prev = (node)->prev;            \
} while(0)

/* Is the head empty? */
#define BI_LIST_IS_EMPTY_RING(head)      (head)->next == (head)

/* The node's next node */
#define BI_LIST_NEXT_NODE(node)          (node)->next

/* Go through each node of a list */
#define BI_LIST_RING_FOR_EACH(node, head)         \
    for (node = (head)->next; node != head; node = (node)->next)

#endif /* __LISTS_H__ */
