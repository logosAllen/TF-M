/*
 * Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
 * Copyright (c) 2020-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_HAL_ITS_H__
#define __TFM_HAL_ITS_H__

#include <stddef.h>
#include <stdint.h>

#include "Driver_Flash.h"
#include "flash_layout.h"
#include "tfm_hal_defs.h"
#include "psa/crypto.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The name of the ARM_DRIVER_FLASH to use for ITS */
#ifndef TFM_HAL_ITS_FLASH_DRIVER
#error "TFM_HAL_ITS_FLASH_DRIVER must be defined by the target in flash_layout.h"
#endif

/* The size of the ITS flash device's physical program unit. Must be equal to
 * TFM_HAL_ITS_FLASH_DRIVER.GetInfo()->program_unit, but required at compile
 * time.
 */
#ifndef TFM_HAL_ITS_PROGRAM_UNIT
#error "TFM_HAL_ITS_PROGRAM_UNIT must be defined by the target in flash_layout.h"
#elif (TFM_HAL_ITS_PROGRAM_UNIT < 1)
#error "TFM_HAL_ITS_PROGRAM_UNIT must be greater than 1"
#elif (TFM_HAL_ITS_PROGRAM_UNIT & (TFM_HAL_ITS_PROGRAM_UNIT - 1) != 0)
#error "TFM_HAL_ITS_PROGRAM_UNIT must be a power of two"
#endif

/**
 * \brief Struct containing information required from the platform at runtime
 *        to configure the ITS filesystem.
 */
struct tfm_hal_its_fs_info_t {
    uint32_t flash_area_addr;  /**< Location of the block of flash to use for
                                *   ITS
                                */
    size_t flash_area_size;    /**< Number of bytes of flash to use for ITS */
    uint8_t sectors_per_block; /**< Number of erase sectors per logical FS block
                                */
};

/**
 * \brief The flash driver to use for ITS.
 */
extern ARM_DRIVER_FLASH TFM_HAL_ITS_FLASH_DRIVER;

/**
 * \brief Retrieve the filesystem config for ITS.
 *
 * Note that this function should ensure that the values returned do
 * not result in a security compromise.
 *
 * \param [out] fs_info  Filesystem config information
 *
 * \return A status code as specified in \ref tfm_hal_status_t
 * If an error is detected within this function, is should leave the
 * content of the parameters unchanged.
 *
 * \retval TFM_HAL_SUCCESS              The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT  Invalid parameter
 */
enum tfm_hal_status_t
tfm_hal_its_fs_info(struct tfm_hal_its_fs_info_t *fs_info);

#ifdef TFM_ITS_ENCRYPT

/**
 * \brief Struct containing information required from the platform to perform
 *        encryption/decryption of ITS files.
 */
struct tfm_hal_its_aead_ctx{
    uint8_t *deriv_label;
    size_t deriv_label_size;
    uint8_t *add;
    size_t add_size;
    uint8_t *nonce;
    size_t nonce_size;
    uint8_t *tag;
    size_t tag_size;
};

/**
 * \brief Get the seed to be used as part of the nonce.
 *
 * \details The nonce seed has to be unique for each reset in order to avoid reusing nonces.
 *          Thus a pseudorandom number needs to be used to fill this nonce seed.
 *
 * \param [out] nonce_seed      Pointer to the nonce seed
 * \param [in]  nonce_seed_size Size of the nonce seed in bytes
 *
 * \retval PSA_SUCCESS                The operation completed successfully
 * \retval PSA_ERROR_INVALID_ARGUMENT Invalid argument
 * \retval PSA_ERROR_GENERIC_ERROR    Failed to fill the nonce seed because of an internal error
 */
psa_status_t tfm_hal_its_aead_get_nonce_seed(uint8_t *nonce_seed,
                                             size_t nonce_seed_size);

/**
 * \brief Set the derivation label for the AEAD operation.
 *
 * \param [in] ctx               AEAD context for ITS object
 * \param [in] deriv_label       Pointer to the derivation label
 * \param [in] derive_label_size Size of the derivation label in bytes
 *
 * \retval PSA_SUCCESS                The operation completed successfully
 * \retval PSA_ERROR_INVALID_ARGUMENT Invalid argument
 */
psa_status_t tfm_hal_its_aead_set_deriv_label(struct tfm_hal_its_aead_ctx *ctx,
                                              uint8_t *deriv_label,
                                              size_t deriv_label_size);

/**
 * \brief Set the nonce for the AEAD operation.
 *
 * \param [in] ctx        AEAD context for ITS object
 * \param [in] nonce      Pointer to the nonce
 * \param [in] nonce_size Size of the nonce in bytes
 *
 * \retval PSA_SUCCESS                The operation completed successfully
 * \retval PSA_ERROR_INVALID_ARGUMENT Invalid argument
 */
psa_status_t tfm_hal_its_aead_set_nonce(struct tfm_hal_its_aead_ctx *ctx,
                                        uint8_t *nonce,
                                        size_t nonce_size);

/**
 * \brief Set the additional data for the AEAD operation.
 *
 * \param [in] ctx      AEAD context for ITS object
 * \param [in] add      Pointer to the additional data
 * \param [in] add_size Size of the additional data in bytes
 *
 * \retval PSA_SUCCESS                The operation completed successfully
 * \retval PSA_ERROR_INVALID_ARGUMENT Invalid argument
 */
psa_status_t tfm_hal_its_aead_set_add(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *add,
                                      size_t add_size);

/**
 * \brief Set the authentication tag for the AEAD operation.
 *
 * \param [in] ctx      AEAD context for ITS object
 * \param [in] tag      Pointer to the authentication tag
 * \param [in] tag_size Size of the authentication tag in bytes
 *
 * \retval PSA_SUCCESS                The operation completed successfully
 * \retval PSA_ERROR_INVALID_ARGUMENT Invalid argument
 */
psa_status_t tfm_hal_its_aead_set_tag(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *tag,
                                      size_t tag_size);

/**
 * \brief Perform authenticated encryption.
 *
 * \param [in]  ctx               AEAD context for ITS object
 * \param [in]  plaintext         Pointer to the plaintext
 * \param [in]  plaintext_size    Size of the plaintext in bytes
 * \param [out] ciphertext        Pointer to the ciphertext
 * \param [in]  ciphertext_size   Size of the ciphertext in bytes
 * \param [out] ciphertext_output Number of bytes written to the ciphertext
 *
 * \return PSA_SUCCESS on succesfull operation or a valid PSA error code
 */
psa_status_t tfm_hal_its_aead_encrypt(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *plaintext,
                                      size_t plaintext_size,
                                      uint8_t *ciphertext,
                                      size_t ciphertext_size,
                                      size_t *ciphertext_output);

/**
 * \brief Perform authenticated decryption.
 *
 * \param [in]  ctx               AEAD context for ITS object
 * \param [in]  ciphertext        Pointer to the ciphertext
 * \param [in]  ciphertext_size   Size of the ciphertext in bytes
 * \param [in]  plaintext         Pointer to the plaintext
 * \param [in]  plaintext_size    Size of the plaintext in bytes
 * \param [out] plaintext_output  Number of bytes written to the plaintext
 *
 * \return PSA_SUCCESS on succesfull operation or a valid PSA error code
 */
psa_status_t tfm_hal_its_aead_decrypt(struct tfm_hal_its_aead_ctx *ctx,
                                      uint8_t *ciphertext,
                                      size_t ciphertext_size,
                                      uint8_t *plaintext,
                                      size_t plaintext_size,
                                      size_t *plaintext_output);

#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_ITS_H__ */
