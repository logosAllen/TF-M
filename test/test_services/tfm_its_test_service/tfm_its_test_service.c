/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifdef TFM_PSA_API
#include "psa/service.h"
#include "psa_manifest/tfm_its_test_service.h"
#else
#include "psa/client.h"
#endif

#include "psa/internal_trusted_storage.h"

#ifdef TFM_PSA_API
psa_status_t tfm_its_test_its_get(psa_msg_t *msg)
{
    psa_storage_uid_t uid;
    size_t p_data_length;
    uint8_t data[1];

    /* Check arguments */
    if (msg->in_size[0] != sizeof(uid)) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    (void)psa_read(msg->handle, 0, &uid, sizeof(uid));

    /* Attempt to read one byte from the caller-supplied UID and return the
     * resulting status value.
     */
    return psa_its_get(uid, 0, sizeof(data), data, &p_data_length);
}
#else /* TFM_PSA_API */
psa_status_t tfm_its_test_its_get(psa_invec *in_vec, size_t in_len,
                                  psa_outvec *out_vec, size_t out_len)
{
    psa_storage_uid_t uid;
    size_t p_data_length;
    uint8_t data[1];

    (void)out_vec;

    /* Check arguments */
    if ((in_len != 1) || (out_len != 0) || (in_vec[0].len != sizeof(uid))) {
        return PSA_ERROR_PROGRAMMER_ERROR;
    }

    uid = *((psa_storage_uid_t *)in_vec[0].base);

    /* Attempt to read one byte from the caller-supplied UID and return the
     * resulting status value.
     */
    return psa_its_get(uid, 0, sizeof(data), data, &p_data_length);
}
#endif /* TFM_PSA_API */

psa_status_t tfm_its_test_init(void)
{
#ifdef TFM_PSA_API
    psa_msg_t msg;

    while (1) {
        (void)psa_wait(TFM_ITS_TEST_SIGNAL, PSA_BLOCK);
        (void)psa_get(TFM_ITS_TEST_SIGNAL, &msg);
        switch (msg.type) {
        case PSA_IPC_CONNECT:
        case PSA_IPC_DISCONNECT:
            psa_reply(msg.handle, PSA_SUCCESS);
            break;
        case PSA_IPC_CALL:
            psa_reply(msg.handle, tfm_its_test_its_get(&msg));
            break;
        }
    }
#endif
    return PSA_SUCCESS;
}
