/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "fault_injection_hardening.h"
#include "psa/crypto.h"

#ifdef FIH_ENABLE_DELAY

#include MBEDTLS_CONFIG_FILE

/* Mbedtls implementation of the delay RNG. Can be replaced by any other RNG
 * implementation that is backed by an entropy source by altering these
 * functions. This is not provided as a header API and a C file implementation
 * due to issues with inlining.
 */

#ifdef MBEDTLS_NO_DEFAULT_ENTROPY_SOURCES
#error "FIH_ENABLE_DELAY requires an entropy source"
#endif /* MBEDTLS_NO_DEFAULT_ENTROPY_SOURCES */


int fih_delay_init(void)
{
    /* Crypto partiton in TF-M initialize the underlying entropy source at
     * partition init time with psa_crypto_init().
     */

    return 1;
}

unsigned char fih_delay_random_uchar(void)
{
    psa_status_t ret;
    unsigned char rand_value;

    ret = psa_generate_random(&rand_value, sizeof(rand_value));

    if (ret != PSA_SUCCESS) {
        FIH_PANIC;
    }

    return rand_value;
}

#endif /* FIH_ENABLE_DELAY */
