/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include "attestation.h"
#include "attestation_core_impl.h"
#include "psa_initial_attestation_api.h"


#define IAT_VERSION_1 (1u)

/*!
 * \var iat_version
 *
 * \brief Indicates the version of the initial attestation token encoding
 */
static uint32_t iat_version = IAT_VERSION_1;

/*!
 * \var key_registered
 *
 * \brief Indicates whether the attestation key was registered to crypto
 *        service or not.
 */
static uint32_t key_registered = 0;

#define MAX_BOOT_STATUS 512

/*!
 * \var boot_status
 *
 * \brief Array variable to store the boot status in service's memory.
 *
 * \details Boot status comes from the secure bootloader and primarily stored
 *          on a memory area which is shared between bootloader and SPM.
 *          SPM provides the \ref tfm_core_get_boot_data() API to retrieve
 *          the service related data from shared area.
 */

/* FixMe: Enforcement of 4 byte alignment can be removed as soon as memory type
 *        is configured in the MPU to be normal, instead of device, which
 *        prohibits unaligned access.
 */
__attribute__ ((aligned(4)))
static uint8_t boot_status[MAX_BOOT_STATUS];

enum psa_attest_err_t attest_init(void)
{
    enum tfm_status_e res;

    res = tfm_core_get_boot_data(TLV_MAJOR_IAS, boot_status, MAX_BOOT_STATUS);
    if (res != TFM_SUCCESS) {
        return PSA_ATTEST_ERR_INIT_FAILED;
    }

    return PSA_ATTEST_ERR_SUCCESS;
}

/* Initial implementation of attestation service:
 *  - data is TLV encoded
 *  - token is not signed yet
 *  - only fixed set of claims are supported
 *  - external claims are not handled, expect challenge object
 */
enum psa_attest_err_t
initial_attest_get_token(const psa_invec  *in_vec,  uint32_t num_invec,
                               psa_outvec *out_vec, uint32_t num_outvec)
{
    __attribute__ ((aligned(4)))    
    enum tfm_status_e tfm_err;
    uint32_t res;
    enum tfm_plat_err_t res_plat;
    enum psa_attest_err_t attest_err = PSA_ATTEST_ERR_SUCCESS;

    int32_t caller_id;

    enum tfm_spm_security_lifecycle_t security_lifecycle;

    uint8_t boot_seed[BOOT_SEED_SIZE];

    uint8_t instance_id[INSTANCE_ID_MAX_SIZE];
    uint32_t instance_id_size = sizeof(instance_id);

    uint8_t hw_version[HW_VERSION_MAX_SIZE];
    uint32_t hw_version_size = sizeof(hw_version);

    uint8_t implementation_id[IMPLEMENTATION_ID_MAX_SIZE];
    uint32_t implementation_id_size = sizeof(implementation_id);

    const uint8_t *challenge_buf = (uint8_t *)in_vec[0].base;
    size_t   challenge_buf_size  = in_vec[0].len;
    uint8_t *token_buf           = (uint8_t *)out_vec[0].base;
    size_t  *token_buf_size      = &(out_vec[0].len);

    /* Register attestation key to crypto service at first call */
    if (key_registered == 0) {
        attest_err = attest_get_and_register_initial_attestation_key();

        if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
            goto error;
        } else {
            key_registered = 1;
        }
    }

    attest_err = attest_verify_challenge_size(challenge_buf_size);
    if (attest_err != PSA_ATTEST_ERR_SUCCESS) {
        goto error;
    }

    tfm_err = tfm_core_memory_permission_check((void *)challenge_buf,
                                               challenge_buf_size,
                                               TFM_MEMORY_ACCESS_RO);
    if (tfm_err != TFM_SUCCESS) {
        attest_err =  PSA_ATTEST_ERR_INVALID_INPUT;
        goto error;
    }

    tfm_err = tfm_core_memory_permission_check(token_buf,
                                               *token_buf_size,
                                               TFM_MEMORY_ACCESS_RW);
    if (tfm_err != TFM_SUCCESS) {
        attest_err =  PSA_ATTEST_ERR_INVALID_INPUT;
        goto error;
    }

    res = tfm_plat_get_boot_seed(sizeof(boot_seed), boot_seed);
    if (res != TFM_PLAT_ERR_SUCCESS) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }


    /* FixMe: Remove this #if when MPU will be configured properly. Currently
     *        in case of TFM_LVL == 3 unaligned access triggers a usage fault
     *        exception.
     */
#if TFM_LVL == 1

    res_plat = tfm_plat_get_instance_id(&instance_id_size, instance_id);
    if (res_plat != TFM_PLAT_ERR_SUCCESS) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res_plat = tfm_plat_get_hw_version(&hw_version_size, hw_version);
    if (res_plat != TFM_PLAT_ERR_SUCCESS) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    res_plat = tfm_plat_get_implementation_id(&implementation_id_size, implementation_id);
    if (res_plat != TFM_PLAT_ERR_SUCCESS) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

#endif /* TFM_LVL == 1 */

    res = tfm_core_get_caller_client_id(&caller_id);
    if (res != 0) {
        return PSA_ATTEST_ERR_CLAIM_UNAVAILABLE;
    }

    security_lifecycle = tfm_spm_hal_get_security_lifecycle();

    attest_err = initial_attest_get_token_impl( challenge_buf,
                                                challenge_buf_size,
                                                token_buf,
                                                token_buf_size,
                                                boot_status,
                                                boot_seed,
                                                instance_id,
                                                hw_version,
                                                implementation_id,
                                                iat_version,
                                                caller_id,
                                                security_lifecycle);
error:
    return attest_err;
}

/* Initial implementation, just returns with hard coded value */
enum psa_attest_err_t
initial_attest_get_token_size(const psa_invec  *in_vec,  uint32_t num_invec,
                                    psa_outvec *out_vec, uint32_t num_outvec)
{
    uint32_t  challenge_size = in_vec[0].len;
    uint32_t *token_buf_size = (uint32_t *)out_vec[0].base;

    return (initial_attest_get_token_size_impl(challenge_size,
                                                    token_buf_size));
}
