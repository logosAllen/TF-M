/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* RSE does not have ITS */
#undef MBEDTLS_PSA_CRYPTO_STORAGE_C

#define MBEDTLS_PSA_STATIC_KEY_SLOTS

#undef MBEDTLS_PSA_STATIC_KEY_SLOT_BUFFER_SIZE
#define MBEDTLS_PSA_STATIC_KEY_SLOT_BUFFER_SIZE 144
