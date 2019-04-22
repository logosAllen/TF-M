/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*
 * This is header file of common mailbox objects shared by NSPE and SPE.
 * Please refer to tfm_ns_mailbox.h for the definitions only used in NSPE
 * mailbox library.
 * Please refer to tfm_spe_mailbox.h for the SPE specific defintions and APIs.
 */

#ifndef TFM_MAILBOX_H
#define TFM_MAILBOX_H

#include <stdint.h>
#include <stddef.h>
#include "psa_client.h"
#include "tfm_rpc.h"

/*
 * The number of slots in NSPE mailbox queue and SPE mailbox queue.
 * So far only one slot is supported in either NSPE mailbox queue or
 * SPE mailbox queue.
 */
#define NUM_MAILBOX_QUEUE_SLOT              (1)

/* PSA client call type value */
#define MAILBOX_PSA_FRAMEWORK_VERSION       (0x1)
#define MAILBOX_PSA_VERSION                 (0x2)
#define MAILBOX_PSA_CONNECT                 (0x3)
#define MAILBOX_PSA_CALL                    (0x4)
#define MAILBOX_PSA_CLOSE                   (0x5)

/* Return code of mailbox APIs */
#define MAILBOX_SUCCESS                     (0)
#define MAILBOX_QUEUE_FULL                  (INT32_MIN + 1)
#define MAILBOX_INVAL_PARAMS                (INT32_MIN + 2)
#define MAILBOX_NO_PERMS                    (INT32_MIN + 3)
#define MAILBOX_NO_PEND_EVENT               (INT32_MIN + 4)
#define MAILBOX_CHAN_BUSY                   (INT32_MIN + 5)

/* Mailbox message passed from NSPE to SPE to deliver a PSA client call */
typedef struct mailbox_msg_t {
    uint32_t             call_type;     /* PSA client call type */
    client_call_params_t params;        /* Parameters used in PSA client call */

    int32_t              client_id;     /* Optional client ID of
                                         * the non-secure caller
                                         */
} mailbox_msg_t;

/* A handle to a mailbox message in use */
typedef int32_t    mailbox_msg_handle_t;

#define MAILBOX_MSG_NULL_HANDLE          ((mailbox_msg_handle_t)0)

/*
 * Mailbox reply structure in non-secure memory
 * to hold the PSA client call return result from SPE
 */
typedef struct mailbox_reply_t {
    int32_t return_val;
} mailbox_reply_t;

/* A single slot structure in NSPE mailbox queue */
typedef struct ns_mailbox_slot_t {
    mailbox_msg_t   msg;
    mailbox_reply_t reply;

    void            *owner;     /* Identification of the owner of this slot */
} ns_mailbox_slot_t;

typedef uint32_t   mailbox_queue_status_t;

/* NSPE mailbox queue */
typedef struct ns_mailbox_queue_t {
    mailbox_queue_status_t empty_slots;     /* bitmask of empty slots */
    mailbox_queue_status_t pend_slots;      /* bitmask of slots pending
                                             * for SPE handling
                                             */
    mailbox_queue_status_t replied_slots;   /* bitmask of active slots
                                             * containing PSA client call
                                             * return result
                                             */

    ns_mailbox_slot_t      queue[NUM_MAILBOX_QUEUE_SLOT];
} ns_mailbox_queue_t;

#endif
