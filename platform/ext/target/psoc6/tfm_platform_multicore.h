/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef _TFM_PLATFORM_MULTICORE_
#define _TFM_PLATFORM_MULTICORE_

/**
 * \brief IPC initialization
 *
 * \retval TFM_PLAT_ERR_SUCCESS The operation succeeds.
 * \retval else                 The operation fails.
 */
enum tfm_platform_err_t tfm_platform_ns_ipc_init(void);

/**
 * \brief Wait for a message from SPE
 *
 * \param[in] message     The message to wait for.
 *
 * \retval TFM_PLAT_ERR_SUCCESS The operation succeeds.
 * \retval else                 The operation fails.
 */
enum tfm_platform_err_t tfm_platform_ns_ipc_wait_for_message(uint32_t message);

/**
 * \brief Send a message to SPE
 *
 * \param[in] message     The message to wait for.
 *
 * \retval TFM_PLAT_ERR_SUCCESS The operation succeeds.
 * \retval else                 The operation fails.
 */
enum tfm_platform_err_t tfm_platform_ns_ipc_send_message(uint32_t message);

/**
 * \brief Synchronisation with secure CPU, platform-specific implementation.
 *        Flags that the non-secure side has completed its initialization.
 *        Waits, if necessary, for the secure CPU to flag that it has completed
 *        its initialization.
 *
 *
 * \retval TFM_PLAT_ERR_SUCCESS The operation succeeds.
 * \retval else                 The operation fails.
 */
enum tfm_platform_err_t tfm_platform_ns_wait_for_s_cpu_ready(void);

#endif
