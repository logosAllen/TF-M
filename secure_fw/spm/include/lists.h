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
    struct bi_list_node_t *bprev;
    struct bi_list_node_t *bnext;
};

/* Init an empty node. */
#define BI_LIST_INIT_NODE(node) do {              \
    (node)->bnext = node;                         \
    (node)->bprev = node;                         \
} while(0)

/* Insert a new node after (bnext) current. */
#define BI_LIST_INSERT_AFTER(curr, node) do {     \
    (node)->bnext = (curr)->bnext;                \
    (node)->bprev = curr;                         \
    (curr)->bnext->bprev = node;                  \
    (curr)->bnext = node;                         \
} while(0)

/* Add one node into list as the tail (bprev) of head. */
#define BI_LIST_INSERT_BEFORE(curr, node) do {    \
    (curr)->bprev->bnext = node;                  \
    (node)->bprev = (curr)->bprev;                \
    (curr)->bprev = node;                         \
    (node)->bnext = curr;                         \
} while(0)

/* Remove one node from the list. */
#define BI_LIST_REMOVE_NODE(node) do       {      \
    (node)->bprev->bnext = (node)->bnext;         \
    (node)->bnext->bprev = (node)->bprev;         \
} while(0)

/* Is the head empty? */
#define BI_LIST_IS_EMPTY(head)      ((head)->bnext == (head))

/* The node's bnext node */
#define BI_LIST_NEXT_NODE(node)     ((node)->bnext)

/* Go through each node of a list */
#define BI_LIST_FOR_EACH(node, head)              \
    for (node = (head)->bnext; node != head; node = (node)->bnext)

/*
 * A unidirectional list is generally linked by a pointer member 'next' in
 * the defined structure. Here no defining a specific type for a
 * unidirectional list. But define MACROs to operate on the member 'next'.
 */
#define UNI_LIST_INSERT_AFTER(curr, node) do {    \
    if (curr) {                                   \
        (node)->next = (curr)->next;              \
        (curr)->next = node;                      \
    } else {                                      \
        (curr) = node;                            \
    }                                             \
} while(0)

#define UNI_LIST_FOR_EACH(node, head)             \
    for (node = (head); node != NULL; node = (node)->next)

#endif /* __LISTS_H__ */
