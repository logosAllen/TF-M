/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
/**
 * \file psa/build_info.h
 *
 * \brief Build-time PSA configuration info
 *
 *  Include this file if you need to depend on the
 *  configuration options used when building the crypto
 *  library on the server side (i.e. in the service)
 */

#ifndef PSA_CRYPTO_BUILD_INFO_H
#define PSA_CRYPTO_BUILD_INFO_H

#if defined(TFM_CRYPTO_LIBRARY_IS_MBED_TLS)

/* These must be either installed or available in the path */
#include "mbedtls/build_info.h"
#include "mbedtls/private_access.h"

#else /* !TFM_CRYPTO_LIBRARY_IS_MBED_TLS */

/* In case the TF-M Crypto service is using another library
 * just use the PSA Crypto config file to present the service
 * config options towards the client side
 */
#include MBEDTLS_PSA_CRYPTO_CONFIG_FILE

#endif /* TFM_CRYPTO_LIBRARY_IS_MBED_TLS */

#endif /* PSA_CRYPTO_BUILD_INFO_H */
