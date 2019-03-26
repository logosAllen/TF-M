/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include "psa_client.h"
#include "psa_service.h"
#include "secure_fw/core/secure_utilities.h"
#include "secure_fw/core/tfm_secure_api.h"
#include "tfm_api.h"
#include "tfm_ipc_service_partition.h"

#define IPC_SERVICE_BUFFER_LEN 64
#define IPC_HANDLE_APP_SERVICE_REQ_SID                  (0x1100)
#define IPC_TEST_HANDLE_APP_SERVICE_REQ_MIN_VER         (0x0001)

static int inuse = 0;

static psa_status_t ipc_isolation_2_psa_access_app_memory(psa_msg_t *msg)
{
    int i;
    char rec_data;
    uint32_t rec_buf;

    /* rec_buf is a pointer pointed to a char type memory in client stack. */
    for (i = 0; i < PSA_MAX_IOVEC; i++) {
        if (msg->in_size[i] != 0) {
            psa_read(msg->handle, i, &rec_buf, 4);
            rec_data = *(char *)rec_buf;

            /* rec_data is assigned to 'A' by the client side. */
            if (rec_data != 'A')
            {
                LOG_MSG("Call failed!");
            }
        }
        if (msg->out_size[i] != 0) {

            /* Change the char type client stack memory to 'B'. */
            *((char *)rec_buf) = 'B';
        }
    }
    return PSA_SUCCESS;
}

static psa_status_t ipc_service_access_client_mem_read_only(psa_msg_t *msg)
{
    int i;
    char rec_data;
    uint32_t rec_buf;

    /*
     * rec_buf is a pointer pointed to a char type memory in client
     * code section. Write the memory will cause MemManage fault.
     */
    for (i = 0; i < PSA_MAX_IOVEC; i++) {
        if (msg->in_size[i] != 0) {
            psa_read(msg->handle, i, &rec_buf, 4);
            rec_data = *(char *)rec_buf;

            /* rec_data is assigned to 'A' by the client side. */
            if (rec_data != 'A') {
                LOG_MSG("Call failed!");
            }
        }
        if (msg->out_size[i] != 0) {
            /* Write the char type read only memory. */
            LOG_MSG("The system is going to panic");
            *((char *)rec_buf) = 'B';
        }
    }
    return PSA_SUCCESS;
}

static psa_status_t ipc_service_call(psa_msg_t *msg)
{
    int i;
    uint8_t rec_buf[IPC_SERVICE_BUFFER_LEN];
    uint8_t send_buf[IPC_SERVICE_BUFFER_LEN] = "It is just for IPC call test.";

    for (i = 0; i < PSA_MAX_IOVEC; i++) {
        if (msg->in_size[i] != 0) {
            psa_read(msg->handle, i, rec_buf, IPC_SERVICE_BUFFER_LEN);
        }
        if (msg->out_size[i] != 0) {
            psa_write(msg->handle, i, send_buf, IPC_SERVICE_BUFFER_LEN);
        }
    }
    return PSA_SUCCESS;
}

#ifdef TFM_IPC_ISOLATION_2_APP_ACCESS_PSA_MEMORY
static int ipc_isolation_2_app_access_psa_memory(void)
{
    psa_handle_t handle;
    char service_data = 'T';
    char *service_data_p = &service_data;
    struct psa_invec invecs[1] = {{&service_data_p, 4}};

    LOG_MSG("hello! this is ipc service test sp!");

    handle = psa_connect(IPC_HANDLE_APP_SERVICE_REQ_SID,
                         IPC_TEST_HANDLE_APP_SERVICE_REQ_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
    }

    (void)psa_call(handle, invecs, 1, NULL, 0);
    psa_close(handle);
    return 0;
}
#endif

static void ipc_service_handle_basic(void)
{
    psa_msg_t msg;
    psa_status_t r;

    psa_get(IPC_BASIC_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            inuse = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        psa_reply(msg.handle, ipc_service_call(&msg));
        break;
    case PSA_IPC_DISCONNECT:
        assert (inuse == 1);
        inuse = 0;
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

static void ipc_service_handle_access_client_mem(void)
{
    psa_msg_t msg;
    psa_status_t r;

    psa_get(IPC_ACCESS_CLIENT_MEM_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            inuse = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        psa_reply(msg.handle, ipc_isolation_2_psa_access_app_memory(&msg));
        break;
    case PSA_IPC_DISCONNECT:
        assert (inuse == 1);
        inuse = 0;
        psa_reply(msg.handle, PSA_SUCCESS);

        /* At the end of the test run the PSA_CLIENT_ACCESS_SERVICE_MEM test. */
#ifdef TFM_IPC_ISOLATION_2_APP_ACCESS_PSA_MEMORY
        ipc_isolation_2_app_access_psa_memory();
#endif

        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

static void ipc_service_handle_access_client_mem_read_only(void)
{
    psa_msg_t msg;
    psa_status_t r;

    psa_get(IPC_ACCESS_CLIENT_MEM_READ_ONLY_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            inuse = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        psa_reply(msg.handle, ipc_service_access_client_mem_read_only(&msg));
        break;
    case PSA_IPC_DISCONNECT:
        assert (inuse == 1);
        inuse = 0;
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

/* Test thread */
void ipc_service_test_main(void *param)
{
    uint32_t signals = 0;

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & IPC_BASIC_SIGNAL) {
            ipc_service_handle_basic();
        } else if (signals & IPC_ACCESS_CLIENT_MEM_SIGNAL) {
            ipc_service_handle_access_client_mem();
        } else if (signals & IPC_ACCESS_CLIENT_MEM_READ_ONLY_SIGNAL) {
            ipc_service_handle_access_client_mem_read_only();
        } else {
            LOG_MSG("Isolation 2 IPC service receives an invalid signal");
        }
    }
}