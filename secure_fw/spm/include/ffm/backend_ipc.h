/*
 * Copyright (c) 2022-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BACKEND_IPC_H__
#define __BACKEND_IPC_H__

/* Calculate the service setting. In IPC it is the signal set. */
#define BACKEND_SERVICE_SET(set, p_service) ((set) |= (p_service)->signal)

/**
 * \brief Set the asserted signal pattern in current partition.
 */
uint32_t assert_signal(struct partition_t *p_pt, psa_signal_t signal_mask);

/**
 * \brief Set the wait signal pattern in current partition.
 */
psa_signal_t wait_signal(struct partition_t *p_pt, psa_signal_t signal_mask);

/**
 * \brief Query the state of current thread.
 */
uint32_t query_state(struct thread_t *p_thrd, uint8_t *ret_state, uint32_t *p_retval);

#endif /* __BACKEND_IPC_H__ */
