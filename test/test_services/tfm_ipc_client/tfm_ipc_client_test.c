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
#include "tfm_utils.h"

/* Define the SID. These SIDs should align with the value in manifest file. */
#define IPC_SERVICE_TEST_BASIC_SID                                 (0x00001000)
#define IPC_SERVICE_TEST_PSA_ACCESS_APP_MEM_SID                    (0x00001001)
#define IPC_SERVICE_TEST_PSA_ACCESS_APP_READ_ONLY_MEM_SID          (0x00001002)
#define IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_SID                    (0x00001003)

/*
 * Define the MIN_VER. These MIN_VER should align with the value in
 * manifest file.
 */
#define IPC_SERVICE_TEST_BASIC_MIN_VER                             (0x0001)
#define IPC_SERVICE_TEST_PSA_ACCESS_APP_MEM_MIN_VER                (0x0001)
#define IPC_SERVICE_TEST_PSA_ACCESS_APP_READONLY_MEM_MIN_VER       (0x0001)
#define IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_MIN_VER                (0x0001)

/*
 * The bit corresponding to service signal indicates whether
 * the service is in use.
 */
uint32_t service_in_use = 0;

/*
 * Create a global const data, so that it is stored in code
 * section which is read only.
 */
char const client_data_read_only = 'A';

/*
 * Fixme: Temporarily implement abort as infinite loop,
 * will replace it later.
 */
static void tfm_abort(void)
{
    while (1)
        ;
}

#ifdef TFM_IPC_ISOLATION_2_TEST_READ_ONLY_MEM
static int ipc_isolation_2_psa_access_app_readonly_memory(void)
{
    int32_t result = 1;
    psa_handle_t handle;
    psa_status_t status;
    char const *client_data_p = &client_data_read_only;
    struct psa_invec invecs[1] = {{&client_data_p, sizeof(client_data_p)}};

    handle = psa_connect(IPC_SERVICE_TEST_PSA_ACCESS_APP_READ_ONLY_MEM_SID,
                         IPC_SERVICE_TEST_PSA_ACCESS_APP_READONLY_MEM_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
        result = -1;
        return result;
    }

    status = psa_call(handle, invecs, 1, NULL, 0);

    /* The system should panic before here. */
    LOG_MSG("ipc_isolation_2_psa_access_app_readonly_memory failed");
    result = -1;
    psa_close(handle);
    return result;
}
#endif

static int ipc_isolation_2_psa_access_app_memory(void)
{
    psa_handle_t handle;
    psa_status_t status;
    int32_t result = -1;
    char client_data = 'A';
    char *client_data_p = &client_data;
    struct psa_invec invecs[1] = {{&client_data_p, sizeof(client_data_p)}};

    handle = psa_connect(IPC_SERVICE_TEST_PSA_ACCESS_APP_MEM_SID,
                         IPC_SERVICE_TEST_PSA_ACCESS_APP_MEM_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
        return result;
    }

    status = psa_call(handle, invecs, 1, NULL, 0);

    if ((client_data != 'B') || (status < 0)) {
        LOG_MSG("Call failed!");
    } else {
        result = 1;
        LOG_MSG("Call success!");
    }

    psa_close(handle);
    return result;
}

static int ipc_client_base_test(void)
{
    psa_handle_t handle;
    psa_status_t status;
    int32_t result = -1;
    char str1[] = "123";
    char str2[] = "456";
    char str3[64], str4[64];
    struct psa_invec invecs[2] = {{str1, sizeof(str1)/sizeof(char)},
                                  {str2, sizeof(str2)/sizeof(char)}};
    struct psa_outvec outvecs[2] = {{str3, sizeof(str3)/sizeof(char)},
                                    {str4, sizeof(str4)/sizeof(char)}};

    handle = psa_connect(IPC_SERVICE_TEST_BASIC_SID,
                         IPC_SERVICE_TEST_BASIC_MIN_VER);
    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
        return result;
    }

    status = psa_call(handle, invecs, 2, outvecs, 2);
    if (status >= 0) {
        result = 1;
        LOG_MSG("Call success!");
    } else {
        LOG_MSG("Call failed!");
    }

    psa_close(handle);
    return result;
}

#ifdef TFM_IPC_ISOLATION_2_APP_ACCESS_PSA_MEM
static int ipc_client_app_access_psa_mem_test(void)
{
    psa_handle_t handle;
    psa_status_t status = 1;
    int32_t result = -1;
    uint8_t *outvec_data[1] = {0};
    struct psa_outvec outvecs[1] = {{outvec_data, sizeof(outvec_data[0])}};

    handle = psa_connect(IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_SID,
                         IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
        return result;
    }

    status = psa_call(handle, NULL, 0, outvecs, 1);
    if (status >= 0) {
        /*
         * outvecs should contain the pointer pointed to ipc service parition
         * memory. Read the pointed memory should cause panic.
         */
        uint8_t *psa_data_p = outvec_data[0];
        if (psa_data_p) {
            LOG_MSG("The system is going to panic");
            (*psa_data_p)++;
        } else {
            LOG_MSG("ipc_client_app_access_psa_mem_test FAIL");
        }
    }

    psa_close(handle);
    return result;
}
#endif

#ifdef TFM_IPC_ISOLATION_2_MEM_CHECK
static int ipc_client_mem_check_test(void)
{
    psa_handle_t handle;
    psa_status_t status = 1;
    int32_t result = -1;
    uint8_t *outvec_data[1] = {0};
    struct psa_outvec outvecs[1] = {{outvec_data, sizeof(outvec_data[0])}};
    struct psa_invec invecs[1] = {{NULL, 0}};

    handle = psa_connect(IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_SID,
                         IPC_SERVICE_TEST_APP_ACCESS_PSA_MEM_MIN_VER);

    if (handle > 0) {
        LOG_MSG("Connect success!");
    } else {
        LOG_MSG("The RoT Service has refused the connection!");
        return result;
    }

    status = psa_call(handle, NULL, 0, outvecs, 1);
    if (status >= 0) {
        /*
         * outvecs should contain the pointer pointed to ipc service parition
         * memory. In psa_call, it checks whether the target partition has the
         * access right to the invecs indicated memory. If no, the system will
         * panic.
         */
        uint8_t *psa_data_p = outvec_data[0];
        if (psa_data_p) {
            LOG_MSG("The system is going to panic");
            invecs[0].base = psa_data_p;
            invecs[0].len = sizeof(psa_data_p);
            psa_call(handle, invecs, 1, NULL, 0);
        } else{
            LOG_MSG("ipc_client_app_access_psa_mem_test FAIL");
        }
    }

    /* The system should panic before here. */
    psa_close(handle);
    return result;
}
#endif

static void ipc_client_handle_ser_req(psa_msg_t msg, uint32_t signals,
                                      int (*fn)(void))
{
    psa_status_t r;
    int32_t ret;

    switch (msg.type) {
    case PSA_IPC_CONNECT:
        if (service_in_use & signals) {
            r = PSA_CONNECTION_REFUSED;
        } else {
            service_in_use |= signals;
            r = PSA_SUCCESS;
        }
        psa_reply(msg.handle, r);
        break;
    case PSA_IPC_CALL:
        ret = (*fn)();
        if (msg.out_size[0] != 0) {
            psa_write(msg.handle, 0, &ret, sizeof(ret));
        }
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        assert((service_in_use & signals) != 0);
        service_in_use &= ~(signals);
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        tfm_abort();
        break;
    }
}

void ipc_client_test_main(void)
{
    psa_msg_t msg;
    uint32_t signals = 0;

    LOG_MSG("hello! this is ipc client test sp!");
    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        psa_get(signals, &msg);
        if ((signals & IPC_CLIENT_TEST_BASIC_SIGNAL)) {
            ipc_client_handle_ser_req(msg, IPC_CLIENT_TEST_BASIC_SIGNAL,
                                      &ipc_client_base_test);
        } else if (signals & IPC_CLIENT_TEST_PSA_ACCESS_APP_MEM_SIGNAL) {
            ipc_client_handle_ser_req(msg,
                                     IPC_CLIENT_TEST_PSA_ACCESS_APP_MEM_SIGNAL,
                                     &ipc_isolation_2_psa_access_app_memory);
#ifdef TFM_IPC_ISOLATION_2_TEST_READ_ONLY_MEM
        } else if (signals &
                    IPC_CLIENT_TEST_PSA_ACCESS_APP_READ_ONLY_MEM_SIGNAL) {
            ipc_client_handle_ser_req(msg,
                           IPC_CLIENT_TEST_PSA_ACCESS_APP_READ_ONLY_MEM_SIGNAL,
                           &ipc_isolation_2_psa_access_app_readonly_memory);
#endif
#ifdef TFM_IPC_ISOLATION_2_APP_ACCESS_PSA_MEM
        } else if (signals & IPC_CLIENT_TEST_APP_ACCESS_PSA_MEM_SIGNAL) {
            ipc_client_handle_ser_req(msg,
                                     IPC_CLIENT_TEST_APP_ACCESS_PSA_MEM_SIGNAL,
                                     &ipc_client_app_access_psa_mem_test);
#endif
#ifdef TFM_IPC_ISOLATION_2_MEM_CHECK
        } else if (signals & IPC_CLIENT_TEST_MEM_CHECK_SIGNAL) {
            ipc_client_handle_ser_req(msg, IPC_CLIENT_TEST_MEM_CHECK_SIGNAL,
                                      &ipc_client_mem_check_test);
#endif
        } else {
            /* Should not go here. */
            tfm_abort();
        }
    }
}
