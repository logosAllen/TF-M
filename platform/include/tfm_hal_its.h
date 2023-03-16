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

#ifdef TFM_ITS_ENCRYPTED
#include "psa/crypto.h"
#include "tfm_hal_its_encryption.h"
#endif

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

#ifdef TFM_ITS_ENCRYPTED

/**
 * \brief Generate an encryption nonce
 *
 * \details The nonce has to be unique for every encryption using the same key,
 *          even across resets.
 * \param [out] nonce           Pointer to the nonce
 * \param [in]  nonce_size      Size of the nonce in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 * \retval TFM_HAL_ERROR_GENERIC       Failed to fill the nonce seed because of
 *                                     an internal error
 */
enum tfm_hal_status_t tfm_hal_its_aead_generate_nonce(uint8_t *nonce,
                                                      const size_t nonce_size);

/**
 * \brief Set the derivation label for the AEAD operation.
 *
 * \details This label will be used to derive the AEAD key from a long-term
 *          key-derivation key.
 *          Each file should have it's own label resulting in a different key
 *          for each file.
 *
 * \param [in] ctx               AEAD context for ITS object
 * \param [in] deriv_label       Pointer to the derivation label
 * \param [in] derive_label_size Size of the derivation label in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 */
enum tfm_hal_status_t tfm_hal_its_aead_set_deriv_label(
                                         struct tfm_hal_its_auth_crypt_ctx *ctx,
                                         const uint8_t *deriv_label,
                                         const size_t deriv_label_size);

/**
 * \brief Set the nonce for the AEAD operation.
 *
 * \details The nonce should be created with tfm_hal_its_aead_generate_nonce()
 *          to ensure it is unique for every single encryption with the same key
 *          label.
 *
 * \param [in] ctx        AEAD context for ITS object
 * \param [in] nonce      Pointer to the nonce
 * \param [in] nonce_size Size of the nonce in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 */
enum tfm_hal_status_t tfm_hal_its_aead_set_nonce(
                                         struct tfm_hal_its_auth_crypt_ctx *ctx,
                                         const uint8_t *nonce,
                                         const size_t nonce_size);

/**
 * \brief Set the pointer to the additional authenticated data for the AEAD
 *        operation.
 *
 * \details Set the pointer for the additional authenticated data, this pointer
 *          must be valid until the AEAD operation is finished by calling
 *          tfm_hal_its_aead_encrypt() or tfm_hal_its_aead_decrypt().
 *
 * \param [in] ctx      AEAD context for ITS object
 * \param [in] ad       Pointer to the additional data
 * \param [in] ad_size  Size of the additional data in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 */
enum tfm_hal_status_t tfm_hal_its_aead_set_ad(
                                         struct tfm_hal_its_auth_crypt_ctx *ctx,
                                         const uint8_t *ad,
                                         const size_t ad_size);

/**
 * \brief Perform authenticated encryption.
 *
 * \details Perform the the AEAD encryption.
 *          It will start with deriving a key based long-term key-derivation
 *          key and the provided derivation label.
 *          This derived key will then be used to perform the AEAD operation.
 *          Therefore the following functions have to
 *          be called first, so all parameters for the operation are known.
 *          tfm_hal_its_aead_set_deriv_label()
 *          tfm_hal_its_aead_set_nonce()
 *          tfm_hal_its_aead_set_ad()
 *
 *
 * \param [in]  ctx               AEAD context for ITS object
 * \param [in]  plaintext         Pointer to the plaintext
 * \param [in]  plaintext_size    Size of the plaintext in bytes
 * \param [out] ciphertext        Pointer to the ciphertext
 * \param [in]  ciphertext_size   Size of the ciphertext in bytes
 * \param [out] tag               Authentication tag
 * \param [in]  tag_size          Authentication tag size in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 * \retval TFM_HAL_ERROR_GENERIC       Failed to encrypt
 */
enum tfm_hal_status_t tfm_hal_its_aead_encrypt(
                                         struct tfm_hal_its_auth_crypt_ctx *ctx,
                                         const uint8_t *plaintext,
                                         const size_t plaintext_size,
                                         uint8_t *ciphertext,
                                         const size_t ciphertext_size,
                                         uint8_t *tag,
                                         const size_t tag_size);

/**
 * \brief Perform authenticated decryption.
 *
 * \details To perform the the AEAD decryption, the following functions have to
 *          be called first, so all parameters for the operation are known.
 *          tfm_hal_its_aead_set_deriv_label()
 *          tfm_hal_its_aead_set_nonce()
 *          tfm_hal_its_aead_set_ad()
 *
 * \param [in]  ctx               AEAD context for ITS object
 * \param [in]  ciphertext        Pointer to the ciphertext
 * \param [in]  ciphertext_size   Size of the ciphertext in bytes
 * \param [in]  tag               Authentication tag
 * \param [in]  tag_size          Authentication tag size in bytes
 * \param [out] plaintext         Pointer to the plaintext
 * \param [in]  plaintext_size    Size of the plaintext in bytes
 *
 * \retval TFM_HAL_SUCCESS             The operation completed successfully
 * \retval TFM_HAL_ERROR_INVALID_INPUT Invalid argument
 * \retval TFM_HAL_ERROR_GENERIC       Failed to decrypt
 */
enum tfm_hal_status_t tfm_hal_its_aead_decrypt(
                                         struct tfm_hal_its_auth_crypt_ctx *ctx,
                                         const uint8_t *ciphertext,
                                         const size_t ciphertext_size,
                                         const uint8_t *tag,
                                         const size_t tag_size,
                                         uint8_t *plaintext,
                                         const size_t plaintext_size);

#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_HAL_ITS_H__ */
