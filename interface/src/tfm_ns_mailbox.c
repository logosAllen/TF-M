/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "tfm_ns_mailbox.h"

/* The pointer to NSPE mailbox queue */
static struct ns_mailbox_queue_t *mailbox_queue_ptr = NULL;

static inline void clear_queue_slot_empty(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->empty_slots &= ~(1 << idx);
    }
}

static inline void set_queue_slot_empty(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->empty_slots |= (1 << idx);
    }
}

static inline void set_queue_slot_pend(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->pend_slots |= (1 << idx);
    }
}

static inline int32_t get_mailbox_msg_handle(uint8_t idx,
                                             mailbox_msg_handle_t *handle)
{
    if ((idx >= NUM_MAILBOX_QUEUE_SLOT) || !handle) {
        return MAILBOX_INVAL_PARAMS;
    }

    *handle = (mailbox_msg_handle_t)(idx + 1);

    return MAILBOX_SUCCESS;
}

static inline int32_t get_mailbox_msg_idx(mailbox_msg_handle_t handle,
                                          uint8_t *idx)
{
    if ((handle == MAILBOX_MSG_NULL_HANDLE) || !idx) {
        return MAILBOX_INVAL_PARAMS;
    }

    *idx = (uint8_t)(handle - 1);

    return MAILBOX_SUCCESS;
}

static inline void clear_queue_slot_replied(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->replied_slots &= ~(1 << idx);
    }
}

static inline void set_queue_slot_replied(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->replied_slots |= (1 << idx);
    }
}

static inline void clear_queue_slot_notified(uint8_t idx)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->notified_slots &= ~(1 << idx);
    }
}

static uint8_t acquire_empty_slot(const struct ns_mailbox_queue_t *queue)
{
    uint8_t idx;
    mailbox_queue_status_t status;

    mailbox_enter_critical();
    status = queue->empty_slots;

    if (!status) {
        /* No empty slot */
        mailbox_exit_critical();
        return NUM_MAILBOX_QUEUE_SLOT;
    }

    for (idx = 0; idx < NUM_MAILBOX_QUEUE_SLOT; idx++) {
        if (status & (1 << idx)) {
            break;
        }
    }

    clear_queue_slot_empty(idx);

    mailbox_exit_critical();

    return idx;
}

/* Set the owner field for multiple outstanding PSA client call feature */
static void mailbox_set_msg_owner(uint8_t idx, void *owner)
{
    if (idx < NUM_MAILBOX_QUEUE_SLOT) {
        mailbox_queue_ptr->queue[idx].owner = owner;
    }
}

mailbox_msg_handle_t mailbox_tx_client_call_req(uint32_t call_type,
                                    const struct psa_client_params_t *params,
                                    int32_t client_id)
{
    uint8_t idx;
    struct mailbox_msg_t *msg_ptr;
    mailbox_msg_handle_t handle;
    void *task_handle;

    if (!mailbox_queue_ptr) {
        return MAILBOX_MSG_NULL_HANDLE;
    }

    if (!params) {
        return MAILBOX_MSG_NULL_HANDLE;
    }

    idx = acquire_empty_slot(mailbox_queue_ptr);
    if (idx >= NUM_MAILBOX_QUEUE_SLOT) {
        return MAILBOX_QUEUE_FULL;
    }

    /* Fill the mailbox message */
    msg_ptr = &mailbox_queue_ptr->queue[idx].msg;

    msg_ptr->call_type = call_type;
    memcpy(&msg_ptr->params, params, sizeof(msg_ptr->params));
    msg_ptr->client_id = client_id;

    /*
     * Fetch the current task handle. The task will be woken up according the
     * handle value set in the owner field.
     */
    task_handle = mailbox_get_task_handle();
    mailbox_set_msg_owner(idx, task_handle);

    get_mailbox_msg_handle(idx, &handle);

    mailbox_enter_critical();
    set_queue_slot_pend(idx);
    mailbox_exit_critical();

    mailbox_notify_peer();

    return handle;
}

int32_t mailbox_rx_client_call_reply(mailbox_msg_handle_t handle,
                                     int32_t *reply)
{
    uint8_t idx;
    int32_t ret;

    if (!mailbox_queue_ptr) {
        return MAILBOX_INVAL_PARAMS;
    }

    if ((handle == MAILBOX_MSG_NULL_HANDLE) || (!reply)) {
        return MAILBOX_INVAL_PARAMS;
    }

    ret = get_mailbox_msg_idx(handle, &idx);
    if (ret != MAILBOX_SUCCESS) {
        return ret;
    }

    *reply = mailbox_queue_ptr->queue[idx].reply.return_val;

    /* Clear up the owner field */
    mailbox_queue_ptr->queue[idx].owner = NULL;

    mailbox_enter_critical();
    set_queue_slot_empty(idx);
    clear_queue_slot_replied(idx);
    mailbox_exit_critical();

    return MAILBOX_SUCCESS;
}

bool mailbox_is_msg_replied(mailbox_msg_handle_t handle)
{
    uint8_t idx;
    int32_t ret;
    bool is_replied = false;

    if (!mailbox_queue_ptr) {
        return false;
    }

    if (handle == MAILBOX_MSG_NULL_HANDLE) {
        return false;
    }

    ret = get_mailbox_msg_idx(handle, &idx);
    if (ret != MAILBOX_SUCCESS) {
        return false;
    }

    mailbox_enter_critical();
    if (mailbox_queue_ptr->notified_slots & (1 << idx)) {
        clear_queue_slot_notified(idx);
        set_queue_slot_replied(idx);

        is_replied = true;
    }
    mailbox_exit_critical();

    return is_replied;
}

mailbox_msg_handle_t mailbox_fetch_notified_msg_handle_isr(void)
{
    uint8_t idx;
    int32_t ret;
    mailbox_msg_handle_t handle;
    mailbox_queue_status_t status;

    if (!mailbox_queue_ptr) {
        return MAILBOX_INVAL_PARAMS;
    }

    mailbox_enter_critical_isr();
    status = mailbox_queue_ptr->notified_slots;
    mailbox_exit_critical_isr();

    if (!status) {
        return MAILBOX_MSG_NULL_HANDLE;
    }

    for (idx = 0; idx < NUM_MAILBOX_QUEUE_SLOT; idx++) {
        /* Find the first notified message in queue */
        if (status & (0x1 << idx)) {
            mailbox_enter_critical_isr();
            clear_queue_slot_notified(idx);
            set_queue_slot_replied(idx);
            mailbox_exit_critical_isr();

            break;
        }
    }

    ret = get_mailbox_msg_handle(idx, &handle);
    if (ret == MAILBOX_SUCCESS) {
        return handle;
    }

    return MAILBOX_MSG_NULL_HANDLE;
}

int32_t mailbox_init(struct ns_mailbox_queue_t *queue)
{
    int32_t ret;

    if (!queue) {
        return MAILBOX_INVAL_PARAMS;
    }

    /*
     * FIXME
     * Further verification of mailbox queue address may be required according
     * to non-secure memory assignment.
     */

    memset(queue, 0, sizeof(*queue));

    /* Initialize empty bitmask */
    queue->empty_slots = (mailbox_queue_status_t)((1 << NUM_MAILBOX_QUEUE_SLOT)
                                                  - 1);

    mailbox_queue_ptr = queue;

    /* Platform specific initialization. */
    ret = mailbox_hal_init(queue);

    return ret;
}

 __attribute__((weak))
void *mailbox_get_task_handle(void)
{
    return NULL;
}

void *mailbox_get_msg_owner(mailbox_msg_handle_t handle)
{
    uint8_t idx;
    int32_t ret;

    if (!mailbox_queue_ptr) {
        return NULL;
    }

    if (handle == MAILBOX_MSG_NULL_HANDLE) {
        return NULL;
    }

    ret = get_mailbox_msg_idx(handle, &idx);
    if (ret != MAILBOX_SUCCESS) {
        return NULL;
    }

    return mailbox_queue_ptr->queue[idx].owner;
}

int32_t mailbox_wait_spe_reply_event(mailbox_msg_handle_t handle)
{
    uint8_t idx;
    int32_t ret;
    uint32_t status;

    if (!mailbox_queue_ptr) {
        return MAILBOX_INVAL_PARAMS;
    }

    if (handle == MAILBOX_MSG_NULL_HANDLE) {
        return MAILBOX_INVAL_PARAMS;
    }

    while (1) {
        mailbox_wait_reply_event(handle);

        ret = get_mailbox_msg_idx(handle, &idx);
        if (ret != MAILBOX_SUCCESS) {
            continue;
        }

        mailbox_enter_critical();
        status = mailbox_queue_ptr->replied_slots;
        mailbox_exit_critical();

        if (status & (1 << idx))
            break;
    }

    return MAILBOX_SUCCESS;
}