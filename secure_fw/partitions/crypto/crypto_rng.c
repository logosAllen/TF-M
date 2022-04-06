/*
 * Copyright (c) 2019-2022, Arm Limited. All rights reserved.
 * Copyright (c) 2021, Nordic Semiconductor ASA.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>

#include "tfm_mbedcrypto_include.h"

#include "tfm_crypto_api.h"
#include "tfm_crypto_defs.h"

/*!
 * \addtogroup psa_library_shim_layer
 *
 */

/*!@{*/
psa_status_t tfm_crypto_random_interface(psa_invec in_vec[],
                                         size_t in_len,
                                         psa_outvec out_vec[],
                                         size_t out_len,
                                         mbedtls_svc_key_id_t *encoded_key)
{
    uint8_t *output = out_vec[0].base;
    size_t output_size = out_vec[0].len;

    /* encoded_key is not currently used by this module  */
    (void)encoded_key;

    return psa_generate_random(output, output_size);
}
/*!@}*/
