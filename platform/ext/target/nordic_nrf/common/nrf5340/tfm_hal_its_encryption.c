/*
 * Copyright (c) 2022 Arm Limited. All rights reserved.
 * Copyright (c) 2022 Nordic Semiconductor ASA.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "platform/include/tfm_platform_system.h"
#include "platform/include/tfm_hal_its.h"
#include "psa/crypto.h"

#include "nrf_cc3xx_platform_derived_key.h"
#include "nrf_cc3xx_platform.h"
#include "nrf_cc3xx_platform_kmu.h"
#include "tfm_memory_utils.h"
#include <string.h>

#define ITS_ENCRYPTION_SUCCESS 0

#define HUK_KMU_SLOT 2
#define HUK_KMU_SIZE_BITS 256

static bool ctx_is_valid(struct tfm_hal_its_aead_ctx *ctx)
{
    bool ret;

    if (ctx == NULL) {
        return false;
    }

    ret = (ctx->deriv_label == NULL && ctx->deriv_label_size != 0) ||
          (ctx->add == NULL && ctx->add_size != 0) ||
          (ctx->nonce == NULL && ctx->nonce_size != 0) ||
          (ctx->tag == NULL && ctx->tag_size != 0);

    return !ret;
}

static psa_status_t tfm_hal_its_aead_init(struct tfm_hal_its_aead_ctx *ctx,
                                          nrf_cc3xx_platform_derived_key_ctx_t *platform_ctx)
{

    int err = NRF_CC3XX_PLATFORM_ERROR_INTERNAL;

    if (!ctx_is_valid(ctx) || platform_ctx == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    err = nrf_cc3xx_platform_derived_key_init(platform_ctx);
    if (err != NRF_CC3XX_PLATFORM_SUCCESS) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    err = nrf_cc3xx_platform_derived_key_set_info(platform_ctx,
                                                  HUK_KMU_SLOT,
                                                  HUK_KMU_SIZE_BITS,
                                                  ctx->deriv_label,
                                                  ctx->deriv_label_size);
    if (err != NRF_CC3XX_PLATFORM_SUCCESS) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    err = nrf_cc3xx_platform_derived_key_set_cipher(platform_ctx,
                                                    ALG_CHACHAPOLY_256_BIT);

    if (err != NRF_CC3XX_PLATFORM_SUCCESS) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    err = nrf_cc3xx_platform_derived_key_set_auth_info(platform_ctx,
                                                       ctx->nonce,
                                                       ctx->nonce_size,
                                                       ctx->add,
                                                       ctx->add_size,
                                                       ctx->tag,
                                                       ctx->tag_size);
    if (err != NRF_CC3XX_PLATFORM_SUCCESS) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    return PSA_SUCCESS;
}

static psa_status_t tfm_hal_its_aead_crypt(nrf_cc3xx_platform_derived_key_ctx_t *platform_ctx,
                                          uint8_t *plaintext,
                                          size_t plaintext_size,
                                          uint8_t *ciphertext,
                                          size_t ciphertext_size,
                                          bool is_encrypt)
{
    int err = NRF_CC3XX_PLATFORM_ERROR_INTERNAL;

    if (is_encrypt) {
        err = nrf_cc3xx_platform_derived_key_encrypt(platform_ctx,
                                                     ciphertext,
                                                     plaintext_size,
                                                     plaintext);
    } else {
        err = nrf_cc3xx_platform_derived_key_decrypt(platform_ctx,
                                                     plaintext,
                                                     ciphertext_size,
                                                     ciphertext);
    }

    if (err != NRF_CC3XX_PLATFORM_SUCCESS) {
        return PSA_ERROR_HARDWARE_FAILURE;
    }

    return PSA_SUCCESS;
}

static void tfm_hal_its_aead_cleanup(nrf_cc3xx_platform_derived_key_ctx_t *platform_ctx)
{
    if(platform_ctx != NULL){
        tfm_memset(platform_ctx, 0x0, sizeof(nrf_cc3xx_platform_derived_key_ctx_t));
    }
}

psa_status_t tfm_hal_its_aead_get_nonce_seed(uint8_t *nonce_seed,
                                             size_t nonce_seed_size)
{
    if(nonce_seed == NULL){
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    /* TODO: Add a random nonce seed when the runtime function is implemented */
    tfm_memset(nonce_seed, 0x5, nonce_seed_size);

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_set_deriv_label(struct tfm_hal_its_aead_ctx *ctx,
                                              uint8_t *deriv_label,
                                              size_t deriv_label_size)
{
    if (ctx == NULL || deriv_label == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    ctx->deriv_label = deriv_label;
    ctx->deriv_label_size = deriv_label_size;

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_set_nonce(struct tfm_hal_its_aead_ctx *ctx,
                                        uint8_t *nonce,
                                        size_t nonce_size)
{
    if (ctx == NULL || nonce == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    ctx->nonce = nonce;
    ctx->nonce_size = nonce_size;

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_set_add(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *add,
                                      size_t add_size)
{
    if (ctx == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    if (add == NULL && add_size != 0) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    ctx->add = add;
    ctx->add_size = add_size;

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_set_tag(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *tag,
                                      size_t tag_size)
{
    if (ctx == NULL || tag == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    ctx->tag = tag;
    ctx->tag_size = tag_size;

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_encrypt(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *plaintext,
                                      size_t plaintext_size,
                                      uint8_t *ciphertext,
                                      size_t ciphertext_size,
                                      size_t *ciphertext_output)
{
    nrf_cc3xx_platform_derived_key_ctx_t platform_ctx = {0};
    psa_status_t err = PSA_ERROR_HARDWARE_FAILURE;

    if (ciphertext_output == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    *ciphertext_output = 0;

    err = tfm_hal_its_aead_init(ctx,
                                &platform_ctx);
    if (err != PSA_SUCCESS) {
        return err;
    }

    err = tfm_hal_its_aead_crypt(&platform_ctx,
                                 plaintext,
                                 plaintext_size,
                                 ciphertext,
                                 ciphertext_size,
                                 true);
    if (err != PSA_SUCCESS) {
        return err;
    }


    tfm_hal_its_aead_cleanup(&platform_ctx);

    *ciphertext_output = plaintext_size;

    return PSA_SUCCESS;
}

psa_status_t tfm_hal_its_aead_decrypt(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *ciphertext,
                                      size_t ciphertext_size,
                                      uint8_t *plaintext,
                                      size_t plaintext_size,
                                      size_t *plaintext_output)
{
    nrf_cc3xx_platform_derived_key_ctx_t platform_ctx = {0};
    psa_status_t err = PSA_ERROR_HARDWARE_FAILURE;

    if (plaintext_output == NULL) {
        return PSA_ERROR_INVALID_ARGUMENT;
    }

    *plaintext_output = 0;

    err = tfm_hal_its_aead_init(ctx,
                                &platform_ctx);
    if (err != PSA_SUCCESS) {
        return err;
    }

    err = tfm_hal_its_aead_crypt(&platform_ctx,
                                 plaintext,
                                 plaintext_size,
                                 ciphertext,
                                 ciphertext_size,
                                 false);
    if (err != PSA_SUCCESS) {
        return err;
    }


    tfm_hal_its_aead_cleanup(&platform_ctx);

    *plaintext_output = ciphertext_size;

    return PSA_SUCCESS;
}
