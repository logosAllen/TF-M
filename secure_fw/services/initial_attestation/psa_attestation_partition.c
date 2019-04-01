/*
* Copyright (c) 2018-2019 ARM Limited. All rights reserved.
*
* SPDX-License-Identifier: Apache-2.0
*
* Licensed under the Apache License, Version 2.0 (the License); you may
* not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
* http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an AS IS BASIS, WITHOUT
* WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*/

// ---------------------------------- Includes ---------------------------------

#include "psa_initial_attestation_api.h"
#include "attestation.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef TFM_PSA_API
#include "tfm_utils.h"
#include "tfm_attest_signal.h"
#include "tfm_client.h"
#include "psa_service.h"
#include <stdio.h>

// ------------------------- Partition's Main Thread ---------------------------
static void psa_attest_get_token(void)
{
    psa_msg_t msg = { 0 };
    enum psa_attest_err_t status = PSA_ATTEST_ERR_SUCCESS;

    if (PSA_SUCCESS != psa_get(PSA_ATTEST_GET_TOKEN, &msg)) {
        return;
    }
    switch (msg.type) {
        case PSA_IPC_CONNECT:
        case PSA_IPC_DISCONNECT: {
            break;
        }
        case PSA_IPC_CALL: {
            uint8_t challenge_buff[msg.in_size[0]];
            uint8_t token_buff[msg.out_size[0]];
            uint32_t bytes_read = 0;

            bytes_read = psa_read(msg.handle, 0,
                                  &challenge_buff, msg.in_size[0]);
            if (bytes_read != msg.in_size[0]) {
                free(challenge_buff);
                tfm_panic();
            }

            psa_invec in_vec[1] = { { &challenge_buff, msg.in_size[0] } };
            psa_outvec out_vec[1] = { { &token_buff, msg.out_size[0] } };

            status = initial_attest_get_token(in_vec, 1, out_vec, 1);
            if (status == PSA_ATTEST_ERR_SUCCESS) {
                psa_write(msg.handle, 0, out_vec[0].base, out_vec[0].len);
            }

            break;
        }

        default: {
            tfm_panic();
            break;
        }
    }

    psa_reply(msg.handle, status);
}

static void psa_attest_get_token_size(void)
{
    psa_msg_t msg = { 0 };
    enum psa_attest_err_t status = PSA_ATTEST_ERR_SUCCESS;

    if (PSA_SUCCESS != psa_get(PSA_ATTEST_GET_TOKEN_SIZE, &msg)) {
        return;
    }
    switch (msg.type) {
        case PSA_IPC_CONNECT:
        case PSA_IPC_DISCONNECT: {
            break;
        }
        case PSA_IPC_CALL: {
            uint32_t challenge_size;
            uint32_t token_size;
            uint32_t bytes_read = 0;

            bytes_read = psa_read(msg.handle, 0,
                                  &challenge_size, msg.in_size[0]);
            if (bytes_read != msg.in_size[0]) {
                tfm_panic();
            }

            psa_invec in_vec[1] = { { &challenge_size, msg.in_size[0] } };
            psa_outvec out_vec[1] = { { &token_size, msg.out_size[0] } };

            status = initial_attest_get_token_size(in_vec, 1, out_vec, 1);
            if (status == PSA_ATTEST_ERR_SUCCESS) {
                psa_write(msg.handle, 0, out_vec[0].base, out_vec[0].len);
            }

            break;
        }

        default: {
            tfm_panic();
            break;
        }
    }

    psa_reply(msg.handle, status);
}
#endif

enum psa_attest_err_t attest_partition_init(void)
{
    enum psa_attest_err_t err = PSA_ATTEST_ERR_SUCCESS;
    err = attest_init();    
#ifdef TFM_PSA_API
    while (1) {
        uint32_t signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & PSA_ATTEST_GET_TOKEN) {
            psa_attest_get_token();
        }
        else if (signals & PSA_ATTEST_GET_TOKEN_SIZE) {
            psa_attest_get_token_size();
        }
    }
#endif
    return err;  
}
