/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdio.h>
#include <assert.h>
#include "psa_client.h"
#include "secure_utilities.h"
#include "psa_service.h"
#include "tfm_ipc_client_partition.h"

/* These SID should be same with service manifest.*/
#define IPC_TEST_SERVICE1_SID                   (0x1000)
#define IPC_ACCESS_CLIENT_MEM_SID               (0x1001)
#define IPC_ACCESS_CLIENT_MEM__READ_ONLY_SID    (0x1002)

#define IPC_TEST_SERVICE1_MIN_VER               (0x0001)
#define IPC_ACCESS_CLIENT_MEM_MIN_VER           (0x0001)
#define IPC_ACESS_CLIENT_MEM_READ_ONLY_VER      (0x0001)
#define IPC_SERVICE_BUFFER_LEN                   64

static int inuse = 0;

/*
 * Create a global const data, so that it is stored in code
 * section which is read only.
 */
char const client_data_read_only = 'A';

#ifdef TFM_IPC_ISOLATION_2_TEST_READ_ONLY_MEM
static void ipc_isolation_2_psa_access_app_readonly_memory(void)
{
    psa_handle_t handle;
    psa_status_t status;
    char const *client_data_p = &client_data_read_only;
    struct psa_invec invecs[1] = {{&client_data_p, sizeof(client_data_p)}};
    struct psa_outvec outvecs[1] = {{&client_data_p, sizeof(client_data_p)}};

    LOG_MSG("hello! this is ipc client test sp!");

    handle = psa_connect(IPC_ACCESS_CLIENT_MEM__READ_ONLY_SID,
                         IPC_ACESS_CLIENT_MEM_READ_ONLY_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
    }

    status = psa_call(handle, invecs, 1, outvecs, 1);
    LOG_MSG("ipc_isolation_2_psa_access_app_readonly_memory failed");
    psa_close(handle);
}
#endif

static int ipc_isolation_2_psa_access_app_memory(void)
{
    psa_handle_t handle;
    psa_status_t status;
    char client_data = 'A';
    char *client_data_p = &client_data;
    struct psa_invec invecs[1] = {{&client_data_p, sizeof(client_data_p)}};
    struct psa_outvec outvecs[1] = {{&client_data_p, sizeof(client_data_p)}};

    LOG_MSG("hello! this is ipc client test sp!");

    handle = psa_connect(IPC_ACCESS_CLIENT_MEM_SID,
                         IPC_ACCESS_CLIENT_MEM_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
    }

    status = psa_call(handle, invecs, 1, outvecs, 1);

    if ((client_data != 'B') || (status < 0)) {
        LOG_MSG("Call failed!");
    } else {
        LOG_MSG("Call success!");
    }

    psa_close(handle);
    return 0;
}

static int ipc_client_base_test(void)
{
    psa_handle_t handle;
    psa_status_t status;
    char str1[] = "123";
    char str2[] = "456";
    char str3[64], str4[64];
    struct psa_invec invecs[2] = {{str1, sizeof(str1)/sizeof(char)},
                                  {str2, sizeof(str2)/sizeof(char)}};
    struct psa_outvec outvecs[2] = {{str3, sizeof(str3)/sizeof(char)},
                                    {str4, sizeof(str4)/sizeof(char)}};


    LOG_MSG("hello! this is ipc client test sp!");

    handle = psa_connect(IPC_TEST_SERVICE1_SID, IPC_TEST_SERVICE1_MIN_VER);
    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
    }

    status = psa_call(handle, invecs, 2, outvecs, 2);
    if (status >= 0) {
        LOG_MSG("Call success!");
    } else {
        LOG_MSG("Call failed!");
    }

    psa_close(handle);
    return 0;
}

static psa_status_t ipc_client_call(psa_msg_t *msg)
{
    int i;
    uint32_t rec_buf;
    char read_data;

    /*
     * The rec_buf is a pointer pointed to a char type data in ipc
     * service stack.
     */
    for (i = 0; i < PSA_MAX_IOVEC; i++) {
        if (msg->in_size[i] != 0) {
            psa_read(msg->handle, i, &rec_buf, 4);
            LOG_MSG("The system is going to panic");

            /* IPC client cannot access the ipc service stack memory. */
            read_data = *(char *)rec_buf;
            LOG_MSG("Error! It should not go here");
        }
    }
    return PSA_SUCCESS;
}

int ipc_client_test_main(void)
{
    uint32_t signals = 0;
    psa_msg_t msg;
    psa_status_t r;

    ipc_client_base_test();
    ipc_isolation_2_psa_access_app_memory();

#ifdef TFM_IPC_ISOLATION_2_TEST_READ_ONLY_MEM
    ipc_isolation_2_psa_access_app_readonly_memory();
#endif

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & IPC_HANDLE_APP_SERVICE_REQ_SIGNAL) {
            psa_get(IPC_HANDLE_APP_SERVICE_REQ_SIGNAL, &msg);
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
                psa_reply(msg.handle, ipc_client_call(&msg));
                break;
            case PSA_IPC_DISCONNECT:
                assert(inuse == 1);
                inuse = 0;
                psa_reply(msg.handle, PSA_SUCCESS);
                break;
            default:
                /* cannot get here? [broken SPM]. TODO*/
                break;
            }
        }
    }
}