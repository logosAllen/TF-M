/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_secure_client_2_api.h"
#include "psa/internal_trusted_storage.h"

#ifdef TFM_PSA_API
#include "psa/service.h"
#include "psa_manifest/tfm_secure_client_2.h"
#else
#include "psa/client.h"
#endif

/* UID to test partition access control */
#define TEST_UID_ACCESS_CONTROL 42U

static psa_status_t tfm_secure_client_2_test_its_access_control(void)
{
    size_t p_data_length;
    uint8_t data[1];

    /* Attempt to get one byte from the UID and return the resulting status */
    return psa_its_get(TEST_UID_ACCESS_CONTROL, 0, sizeof(data), data,
                       &p_data_length);
}

static psa_status_t tfm_secure_client_2_dispatch(int32_t id)
{
    switch (id) {
    case TFM_SECURE_CLIENT_2_TEST_ITS_ACCESS_CONTROL:
        return tfm_secure_client_2_test_its_access_control();
    default:
        return PSA_ERROR_PROGRAMMER_ERROR;
    }
}

#ifdef TFM_PSA_API
void tfm_secure_client_2_init(void)
{
    psa_msg_t msg;

    while (1) {
        (void)psa_wait(TFM_SECURE_CLIENT_2_SIGNAL, PSA_BLOCK);
        (void)psa_get(TFM_SECURE_CLIENT_2_SIGNAL, &msg);
        switch (msg.type) {
        case PSA_IPC_CONNECT:
        case PSA_IPC_DISCONNECT:
            psa_reply(msg.handle, PSA_SUCCESS);
            break;
        default:
            psa_reply(msg.handle, tfm_secure_client_2_dispatch(msg.type));
            break;
        }
    }
}
#else /* TFM_PSA_API */
psa_status_t tfm_secure_client_2_init(void)
{
    return PSA_SUCCESS;
}

psa_status_t tfm_secure_client_2_call(psa_invec *in_vec, size_t in_len,
                                      psa_outvec *out_vec, size_t out_len)
{
    int32_t id;

    (void)out_vec;

    if (in_len != 1 || out_len != 0 || in_vec[0].len != sizeof(id)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    id = *((int32_t *)in_vec[0].base);

    return tfm_secure_client_2_dispatch(id);
}
#endif /* TFM_PSA_API */
