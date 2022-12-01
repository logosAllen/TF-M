/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "config_crypto.h"

#include "crypto_library.h"

#include "mbedtls/build_info.h"

#ifndef MBEDTLS_PSA_CRYPTO_KEY_ID_ENCODES_OWNER
#error "MBEDTLS_PSA_CRYPTO_KEY_ID_ENCODES_OWNER must be selected in Mbed TLS config file"
#endif

/*!
 * \defgroup tfm_crypto_library Set of functions implementing the abstractions of the underlying cryptographic
 *                              library that implements the PSA Crypto APIs to provide the PSA Crypto core
 *                              functionality to the TF-M Crypto service. Currently it supports only an
 *                              mbed TLS based abstraction.
 */
/*!@{*/
tfm_crypto_library_key_id_t tfm_crypto_library_key_id_init(int32_t owner, psa_key_id_t key_id)
{
    return mbedtls_svc_key_id_make(owner, key_id);
}

void tfm_crypto_core_library_get_version(char *version, size_t version_size)
{
    if (!version_size) {
        return;
    }

    /* By design, 18 is the maximum ever size of the string returned through MBEDTLS_VERSION_STRING_FULL
     * For details, look into mbedtls/version.h for mbedtls_version_get_string_full()
     */
    if (version_size < 18) {
        version[0] = '\0';
    }

    memcpy(version, MBEDTLS_VERSION_STRING_FULL,
           version_size < sizeof(MBEDTLS_VERSION_STRING_FULL) ?
           version_size : sizeof(MBEDTLS_VERSION_STRING_FULL));
}
/*!@}*/
