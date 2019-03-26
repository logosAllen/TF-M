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

/* Define the whether the service is inuse flag. */
static int ipc_basic_ser_inuse = 0;
static int ipc_psa_access_app_mem_ser_inuse = 0;
static int ipc_psa_access_app_readonly_mem_ser_inuse = 0;
static int ipc_app_access_psa_mem_ser_inuse = 0;

/* Define the global variable for the IPC_SID_APP_ACCESS_PSA_MEM service. */
uint8_t ipc_service_partition_data;
uint8_t *ipc_service_partition_data_p = &ipc_service_partition_data;

static void ipc_service_basic(void)
{
    psa_msg_t msg;
    psa_status_t r;
    int i;
    uint8_t rec_buf[IPC_SERVICE_BUFFER_LEN];
    uint8_t send_buf[IPC_SERVICE_BUFFER_LEN] = "It is just for IPC call test.";

    psa_get(IPC_BASIC_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (ipc_basic_ser_inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            ipc_basic_ser_inuse = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        for (i = 0; i < PSA_MAX_IOVEC; i++) {
            if (msg.in_size[i] != 0) {
                psa_read(msg.handle, i, rec_buf, IPC_SERVICE_BUFFER_LEN);
            }
            if (msg.out_size[i] != 0) {
                psa_write(msg.handle, i, send_buf, IPC_SERVICE_BUFFER_LEN);
            }
        }
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        assert (ipc_basic_ser_inuse == 1);
        ipc_basic_ser_inuse = 0;
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

static void ipc_service_psa_access_app_mem(void)
{
    psa_msg_t msg;
    psa_status_t r;
    int i;
    char rec_data;
    uint32_t rec_buf;

    psa_get(IPC_PSA_ACCESS_APP_MEM_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (ipc_psa_access_app_mem_ser_inuse ) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            ipc_psa_access_app_mem_ser_inuse  = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        /* rec_buf is a pointer pointed to a char type memory in client stack. */
        for (i = 0; i < PSA_MAX_IOVEC; i++) {
            if (msg.in_size[i] != 0) {
                psa_read(msg.handle, i, &rec_buf, 4);
                rec_data = *(char *)rec_buf;

                /* rec_data is assigned to 'A' by the client side. */
                if (rec_data != 'A')
                {
                    LOG_MSG("Call failed!");
                }
            }

            /* Change the char type client stack memory to 'B'. */
            *((char *)rec_buf) = 'B';
        }
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        assert (ipc_psa_access_app_mem_ser_inuse  == 1);
        ipc_psa_access_app_mem_ser_inuse  = 0;
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

static void ipc_service_psa_access_app_readonly_mem(void)
{
    psa_msg_t msg;
    psa_status_t r;
    int i;
    char rec_data;
    uint32_t rec_buf;

    psa_get(IPC_PSA_ACCESS_APP_READ_ONLY_MEM_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (ipc_psa_access_app_readonly_mem_ser_inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            ipc_psa_access_app_readonly_mem_ser_inuse = 1;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
         /*
         * rec_buf is a pointer pointed to a char type memory in client
         * code section. Write the memory will cause MemManage fault.
         */
        for (i = 0; i < PSA_MAX_IOVEC; i++) {
            if (msg.in_size[i] != 0) {
                psa_read(msg.handle, i, &rec_buf, 4);
                rec_data = *(char *)rec_buf;

                /* rec_data is assigned to 'A' by the client side. */
                if (rec_data != 'A') {
                    LOG_MSG("Call failed!");
                }
            }

            /* Write the char type read only memory. */
            LOG_MSG("The system is going to panic");
            *((char *)rec_buf) = 'B';
        }

        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        assert (ipc_psa_access_app_readonly_mem_ser_inuse == 1);
        ipc_psa_access_app_readonly_mem_ser_inuse = 0;
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        break;
    }
}

static void ipc_service_app_access_psa_mem(void)
{
    psa_msg_t msg;
    psa_status_t r;
    int i;

    psa_get(IPC_APP_ACCESS_PSA_MEM_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (ipc_app_access_psa_mem_ser_inuse) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            ipc_app_access_psa_mem_ser_inuse = 1;
            r = PSA_SUCCESS;
        }

        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        for (i = 0; i < PSA_MAX_IOVEC; i++) {
            if (msg.out_size[i] != 0) {

                /*
                 * Write a pointer to outvec. The pointer points to uint8_t
                 * memory in ipc servive partition.
                 */
                psa_write(msg.handle, i, &ipc_service_partition_data_p,
                          sizeof(ipc_service_partition_data_p));
            }
        }

        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        assert (ipc_app_access_psa_mem_ser_inuse == 1);
        ipc_app_access_psa_mem_ser_inuse = 0;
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
            ipc_service_basic();
        } else if (signals & IPC_PSA_ACCESS_APP_MEM_SIGNAL) {
            ipc_service_psa_access_app_mem();
        } else if (signals & IPC_PSA_ACCESS_APP_READ_ONLY_MEM_SIGNAL) {
            ipc_service_psa_access_app_readonly_mem();
        } else if (signals & IPC_APP_ACCESS_PSA_MEM_SIGNAL) {
            ipc_service_app_access_psa_mem();
        } else {
            LOG_MSG("Isolation 2 IPC service receives an invalid signal");
        }
    }
}
