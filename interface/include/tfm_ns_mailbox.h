/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* API definitions in NSPE mailbox library */

#ifndef TFM_NS_MAILBOX_H
#define TFM_NS_MAILBOX_H

#include <stdbool.h>
#include "tfm_mailbox.h"

/**
 * \brief Prepare and send PSA client call request to SPE via mailbox.
 *
 * \param[in] call_type         PSA client call type
 * \param[in] params            Parmaters used for PSA client call
 * \param[in] client_id         Optional client ID of non-secure caller.
 *                              It is required to identify the non-secure caller
 *                              when NSPE OS enforce non-secure task isolation.
 *
 * \retval >= 0                 The handle to the mailbox message assigned.
 * \retval < 0                  Operation failed with an error code.
 */
mailbox_msg_handle_t mailbox_tx_client_call_req(uint32_t call_type,
                                    const struct psa_client_params_t *params,
                                    int32_t client_id);

/**
 * \brief Fetch PSA client call return result.
 *
 * \param[in] handle            The handle to the mailbox message
 * \param[out] reply            The address to be written with return result.
 *
 * \retval MAILBOX_SUCCESS      Successfully get PSA client call return result.
 * \retval Other return code    Operation failed with an error code.
 */
int32_t mailbox_rx_client_call_reply(mailbox_msg_handle_t handle,
                                     int32_t *reply);

/**
 * \brief Check whether a specific mailbox message has been replied.
 *
 * \param[in] handle            The handle to the mailbox message
 *
 * \retval true                 The PSA client call return value is replied.
 * \retval false	            The PSA client call return value is not
 *                              replied yet.
 */
bool mailbox_is_msg_replied(mailbox_msg_handle_t handle);

/**
 * \brief Notify SPE to deal with the PSA client call sent via mailbox
 *
 * \retval MAILBOX_SUCCESS      Operation succeeded.
 * \retval Other return code    Operation failed with an error code.
 */
int32_t mailbox_notify_peer(void);

/**
 * \brief NSPE mailbox initialization
 *
 * \param[in] queue             The base address of NSPE mailbox queue to be
 *                              initialized.
 *
 * \retval MAILBOX_SUCCESS      Operation succeeded.
 * \retval Other return code    Operation failed with an error code.
 */
int32_t mailbox_init(struct ns_mailbox_queue_t *queue);

/**
 * \brief Platform specific NSPE mailbox initialization.
 *        Invoked by \ref mailbox_init().
 *
 * \param[in] queue             The base address of NSPE mailbox queue to be
 *                              initialized.
 *
 * \retval MAILBOX_SUCCESS      Operation succeeded.
 * \retval Other return code    Operation failed with an error code.
 */
int32_t mailbox_hal_init(struct ns_mailbox_queue_t *queue);

/**
 * \brief Enter critical section of NSPE mailbox
 *
 * \note Do not call this function in IRQ handler.
 */
void mailbox_enter_critical(void);

/**
 * \brief Exit critical section of NSPE mailbox
 *
 * \note Do not call this function in IRQ handler.
 */
void mailbox_exit_critical(void);

/**
 * \brief Enter critical section of NSPE mailbox in IRQ handler
 */
void mailbox_enter_critical_isr(void);

/**
 * \brief Enter critical section of NSPE mailbox in IRQ handler
 */
void mailbox_exit_critical_isr(void);

/**
 * \brief Get the handle of the current Non-secure task executing mailbox
 *        functionalities
 *
 * \note To support multiple outstanding PSA client call from Non-secure, this
 *       function should be implemented according to platform, Non-secure OS
 *       and actual use scenario.
 *       This function can be ignored if multiple outstanding PSA client call
 *       feature is not required.
 *
 * \return Return the handle of task.
 */
void *mailbox_get_task_handle(void);

/**
 * \brief Return the owner information of a mailbox message according to the
 *        \ref mailbox_msg_handle_t
 *
 * \param[in] handle            The handle of mailbox message.
 *
 * \return Return the owner value.
 */
void *mailbox_get_msg_owner(mailbox_msg_handle_t handle);

/**
 * \brief Fetch the first replied mailbox message in the NSPE mailbox queue
 *        during processing in IRQ handler
 *
 * \note The notified flag of that fetched mailbox message is cleared.
 *
 * \return Return the \ref mailbox_msg_handle_t of the first notified mailbox
 *         message in the queue.
 *         Otherwise, return \ref MAILBOX_MSG_NULL_HANDLE
 */
mailbox_msg_handle_t mailbox_fetch_notified_msg_handle_isr(void);

/**
 * \brief Wait for the notification of reply returned from SPE to the mailbox
 *        message specified by \ref mailbox_msg_handle_t
 *
 * \param[in] handle            The handle of mailbox message.
 *
 * \retval MAILBOX_SUCCESS      Return from waiting successfully.
 * \retval Other return code    Failed to wait with an error code.
 */
int32_t mailbox_wait_spe_reply_event(mailbox_msg_handle_t handle);

/**
 * \brief Wait for the event/flag of reply arrival. The underlying waiting
 *        mechcanism is implemented by platform support and NS OS.
 *
 * \note The wait mechanism implementation depends on the actual use scenario
 *       and NS OS implementation.
 *
 * \param[in] handle            The handle of mailbox message.
 */
void mailbox_wait_reply_event(mailbox_msg_handle_t handle);

#endif
