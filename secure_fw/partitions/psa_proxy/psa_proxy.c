/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "psa/service.h"
#include "spm_ipc.h"
#include "psa_manifest/tfm_psa_proxy.h"
#include "tfm_pools.h"
#include "tfm_multi_core_api.h"
#include "tfm_ns_mailbox.h"
#include "platform_multicore.h"
#include "psa_proxy_shared_mem_mngr.h"

#define NON_SECURE_CLIENT_ID            (1)

TFM_POOL_DECLARE(forward_handle_pool, sizeof(psa_handle_t),
                 TFM_CONN_HANDLE_MAX_NUM);

static inline void init_forward_handle_pool(void)
{
    tfm_pool_init(forward_handle_pool,
                  POOL_BUFFER_SIZE(forward_handle_pool),
                  sizeof(psa_handle_t),
                  TFM_CONN_HANDLE_MAX_NUM);
}

static inline psa_handle_t* allocate_forward_handle(void)
{
    return (psa_handle_t*) tfm_pool_alloc(forward_handle_pool);
}

static inline void deallocate_forward_handle(psa_handle_t* h)
{
    tfm_pool_free(h);
}

static psa_status_t forward_psa_call_to_secure_enclave(const psa_msg_t *msg)
{
    psa_status_t status;
    psa_handle_t* forward_handle_ptr = (psa_handle_t *)msg->rhandle;
    struct psa_client_params_t params;
    mailbox_msg_handle_t mailbox_handle;
    int32_t ret;

    params.psa_call_params.handle = *forward_handle_ptr;
    params.psa_call_params.type = PSA_IPC_CALL;

    status = psa_proxy_put_msg_into_shared_mem(msg, &params);

    if (status != PSA_SUCCESS) {
        return status;
    }

    mailbox_handle = tfm_ns_mailbox_tx_client_req(MAILBOX_PSA_CALL, &params,
                                                  NON_SECURE_CLIENT_ID);

    /* Waiting for mailbox answer */
    while(!tfm_ns_mailbox_is_msg_replied(mailbox_handle))
        ;

    ret = tfm_ns_mailbox_rx_client_reply(mailbox_handle, (int32_t *)&status);

    if (ret != MAILBOX_SUCCESS) {
        status = PSA_ERROR_COMMUNICATION_FAILURE;
    }

    if (status == PSA_SUCCESS) {
        psa_proxy_write_back_results_from_shared_mem(msg);
    }

    return status;
}

static void psa_disconnect_from_secure_enclave(psa_msg_t *msg)
{
    psa_handle_t* forward_handle_ptr = (psa_handle_t *)msg->rhandle;
    struct psa_client_params_t params;
    mailbox_msg_handle_t mailbox_handle;
    int32_t reply;

    params.psa_close_params.handle = *forward_handle_ptr;

    mailbox_handle = tfm_ns_mailbox_tx_client_req(MAILBOX_PSA_CLOSE, &params,
                                                  NON_SECURE_CLIENT_ID);

    /* Waiting for mailbox answer */
    while(!tfm_ns_mailbox_is_msg_replied(mailbox_handle))
        ;

    tfm_ns_mailbox_rx_client_reply(mailbox_handle, (int32_t *)&reply);

    deallocate_forward_handle(forward_handle_ptr);
}

static psa_status_t psa_connect_to_secure_enclave(uint32_t sid, psa_msg_t *msg)
{
    psa_handle_t* forward_handle_ptr;
    struct psa_client_params_t params;
    mailbox_msg_handle_t mailbox_handle;
    int32_t ret;

    forward_handle_ptr = allocate_forward_handle();

    if (forward_handle_ptr != NULL) {
        params.psa_connect_params.sid = sid;
        params.psa_connect_params.version = 1; /* Fixme: hardcoded PSA version */

        /* Fixme: All messages sent with the same client id */
        mailbox_handle = tfm_ns_mailbox_tx_client_req(MAILBOX_PSA_CONNECT, &params,
                                                      NON_SECURE_CLIENT_ID);

        /* Waiting for mailbox answer */
        while(!tfm_ns_mailbox_is_msg_replied(mailbox_handle))
            ;

        ret = tfm_ns_mailbox_rx_client_reply(mailbox_handle, (int32_t *)forward_handle_ptr);

        if (ret != MAILBOX_SUCCESS) {
            (*forward_handle_ptr) = PSA_NULL_HANDLE;
        }

        if ( (*forward_handle_ptr) > 0) {
            psa_set_rhandle(msg->handle, (void *)forward_handle_ptr);
            return PSA_SUCCESS;
        }
        else {
            deallocate_forward_handle(forward_handle_ptr);
            return (*forward_handle_ptr);
        }
    }
    else {
        return PSA_ERROR_INSUFFICIENT_MEMORY;
    }
}

static uint32_t signal_to_sid(psa_signal_t signal)
{
    switch (signal)
    {
    case TFM_CRYPTO_SIGNAL:
        return 0x00000080;
    case TFM_ATTEST_GET_TOKEN_SIGNAL:
        return 0x00000020;
    case TFM_ATTEST_GET_TOKEN_SIZE_SIGNAL:
        return 0x00000021;
    case TFM_ATTEST_GET_PUBLIC_KEY_SIGNAL:
        return 0x00000022;
    case TFM_ITS_SET_SIGNAL:
        return 0x00000070;
    case TFM_ITS_GET_SIGNAL:
        return 0x00000071;
    case TFM_ITS_GET_INFO_SIGNAL:
        return 0x00000072;
    case TFM_ITS_REMOVE_SIGNAL:
        return 0x00000073;
    case TFM_SP_PLATFORM_SYSTEM_RESET_SIGNAL:
        return 0x00000040;
    case TFM_SP_PLATFORM_IOCTL_SIGNAL:
        return 0x00000041;
    case TFM_SP_PLATFORM_NV_COUNTER_SIGNAL:
        return 0x00000042;
    case TFM_PS_SET_SIGNAL:
        return 0x00000060;
    case TFM_PS_GET_SIGNAL:
        return 0x00000061;
    case TFM_PS_GET_INFO_SIGNAL:
        return 0x00000062;
    case TFM_PS_REMOVE_SIGNAL:
        return 0x00000063;
    case TFM_PS_GET_SUPPORT_SIGNAL:
        return 0x00000064;
    default:
        psa_panic();
        break;
    }

    return 0;
}

static void handle_signal(psa_signal_t signal)
{
    psa_msg_t msg;
    psa_status_t status;

    status = psa_get(signal, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        status = psa_connect_to_secure_enclave(signal_to_sid(signal), &msg);
        psa_reply(msg.handle, status);
        break;
    case PSA_IPC_CALL:
        status = forward_psa_call_to_secure_enclave(&msg);
        psa_reply(msg.handle, status);
        break;
    case PSA_IPC_DISCONNECT:
        psa_disconnect_from_secure_enclave(&msg);
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        psa_panic();
    }
}

static psa_status_t psa_proxy_init(void)
{
    int32_t ret;

    if (tfm_platform_ns_wait_for_s_cpu_ready()) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    ret = tfm_ns_mailbox_init(psa_proxy_get_ns_mailbox_queue());
    if (ret != MAILBOX_SUCCESS) {
        return PSA_ERROR_GENERIC_ERROR;
    }

    init_forward_handle_pool();

    return 0;
}

psa_status_t psa_proxy_sp_init(void)
{
    psa_signal_t signal;
    psa_status_t err;

    err = psa_proxy_init();
    if ( err != PSA_SUCCESS ) {
        psa_panic();
    }

    while (1) {
        signal = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        handle_signal(signal);
    }

    return PSA_SUCCESS;
}
