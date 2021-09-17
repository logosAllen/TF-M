/**
 * \file entropy.h
 *
 * \brief Entropy accumulator implementation
 */
/*
 *  Copyright The Mbed TLS Contributors
 *  SPDX-License-Identifier: Apache-2.0
 *
 *  Licensed under the Apache License, Version 2.0 (the "License"); you may
 *  not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS, WITHOUT
 *  WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef CC3XX_PSA_DRIVER_ENTROPY_H
#define CC3XX_PSA_DRIVER_ENTROPY_H

#include "cc3xx_psa_hash.h"
#include "psa/crypto.h"
#include <stddef.h>

#define CC3XX_ENTROPY_MAX_SOURCES                                              \
    20 /**< Maximum number of sources supported                                \
        */
#define CC3XX_ENTROPY_MAX_GATHER                                               \
    144 /**< Maximum amount requested from entropy sources */
#define CC3XX_ENTROPY_BLOCK_SIZE                                               \
    32 /**< Block size of entropy accumulator (SHA-256) */
#define CC3XX_ENTROPY_SOURCE_STRONG 1 /**< Entropy source is strong   */
#define CC3XX_ENTROPY_SOURCE_WEAK 0   /**< Entropy source is weak     */
#define CC3XX_ENTROPY_MIN_HARDWARE 32 /**< Minimum for the hardware source */
#define CC3XX_ENTROPY_BLOCK_SIZE                                               \
    32 /**< Entropy block size for SHA-256 is 32 bytes */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief           Entropy poll callback pointer
 *
 * \param data      Callback-specific data pointer
 * \param output    Data to fill
 * \param len       Maximum size to provide
 * \param olen      The actual amount of bytes put into the buffer (Can be 0)
 *
 * \return          0 if no critical failures occurred,
 *                  MBEDTLS_ERR_ENTROPY_SOURCE_FAILED otherwise
 */
typedef psa_status_t (*cc3xx_entropy_f_source_ptr)(unsigned char *output,
                                                   size_t len, size_t *olen);

/**
 * \brief           Entropy source state
 */
typedef struct cc3xx_entropy_source_state {
    cc3xx_entropy_f_source_ptr f_source; /**< The entropy source callback */
    size_t size;                         /**< Amount received in bytes */
    size_t threshold; /**< Minimum bytes required before release */
    int strong;       /**< Is the source strong? */
} cc3xx_entropy_source_state;

/**
 * \brief           Entropy context structure
 */
typedef struct cc3xx_entropy_context {
    int accumulator_started;
    cc3xx_hash_operation_t accumulator;
    int source_count;
    cc3xx_entropy_source_state source[CC3XX_ENTROPY_MAX_SOURCES];
} cc3xx_entropy_context;

/**
 * \brief           Initialize the context
 *
 * \param ctx       Entropy context to initialize
 */
psa_status_t cc3xx_entropy_init(cc3xx_entropy_context *ctx);

/**
 * \brief           Free the data in the context
 *
 * \param ctx       Entropy context to free
 */
void cc3xx_entropy_free(cc3xx_entropy_context *ctx);

/**
 * \brief           Adds an entropy source to poll
 *                  (Thread-safe if MBEDTLS_THREADING_C is enabled)
 *
 * \param ctx       Entropy context
 * \param f_source  Entropy function
 * \param p_source  Function data
 * \param threshold Minimum required from source before entropy is released
 *                  ( with mbedtls_entropy_func() ) (in bytes)
 * \param strong    MBEDTLS_ENTROPY_SOURCE_STRONG or
 *                  MBEDTLS_ENTROPY_SOURCE_WEAK.
 *                  At least one strong source needs to be added.
 *                  Weaker sources (such as the cycle counter) can be used as
 *                  a complement.
 *
 * \return          0 if successful or MBEDTLS_ERR_ENTROPY_MAX_SOURCES
 */
psa_status_t cc3xx_entropy_add_source(cc3xx_entropy_context *ctx,
                                      cc3xx_entropy_f_source_ptr f_source,
                                      size_t threshold, int strong);

/**
 * \brief           Trigger an extra gather poll for the accumulator
 *                  (Thread-safe if MBEDTLS_THREADING_C is enabled)
 *
 * \param ctx       Entropy context
 *
 * \return          0 if successful, or MBEDTLS_ERR_ENTROPY_SOURCE_FAILED
 */
psa_status_t cc3xx_entropy_gather(cc3xx_entropy_context *ctx);

/**
 * \brief           Retrieve entropy from the accumulator
 *                  (Maximum length: MBEDTLS_ENTROPY_BLOCK_SIZE)
 *                  (Thread-safe if MBEDTLS_THREADING_C is enabled)
 *
 * \param data      Entropy context
 * \param output    Buffer to fill
 * \param len       Number of bytes desired, must be at most
 * MBEDTLS_ENTROPY_BLOCK_SIZE
 *
 * \return          0 if successful, or MBEDTLS_ERR_ENTROPY_SOURCE_FAILED
 */
int cc3xx_entropy_func(void *data, unsigned char *output, size_t len);

/**
 * \brief           Add data to the accumulator manually
 *                  (Thread-safe if MBEDTLS_THREADING_C is enabled)
 *
 * \param ctx       Entropy context
 * \param data      Data to add
 * \param len       Length of data
 *
 * \return          0 if successful
 */
psa_status_t cc3xx_entropy_update_manual(cc3xx_entropy_context *ctx,
                                         const unsigned char *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_PSA_DRIVER_ENTROPY_H */