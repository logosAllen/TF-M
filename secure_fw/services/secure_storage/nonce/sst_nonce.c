/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "sst_nonce.h"

#include "flash_layout.h"
#include "secure_fw/services/secure_storage/flash/sst_flash.h"
#include "secure_fw/services/secure_storage/sst_utils.h"

#ifndef SST_NONCE_AREA_ADDR
#error "SST_NONCE_AREA_ADDR must be defined by the target in flash_layout.h"
#define SST_NONCE_AREA_ADDR 0
#endif

#ifndef SST_NONCE_AREA_SIZE
#error "SST_NONCE_AREA_SIZE must be defined by the target in flash_layout.h"
#define SST_NONCE_AREA_SIZE 0
#endif

#ifndef SST_NONCE_SECTOR_BEGIN_ADDR
#error "SST_NONCE_SECTOR_BEGIN_ADDR must be defined by the target in \
        flash_layout.h"
#define SST_NONCE_SECTOR_BEGIN_ADDR  0
#endif

/* The enumeration sst_nonce_t defines 2 values */
#define NONCE_AREA_REQUIRED (SST_NONCE_SIZE * 2)

#if (SST_NONCE_AREA_SIZE < NONCE_AREA_REQUIRED)
#error "SST_NONCE_SIZE is smaller than the required space to store SST nonce \
       values"
#endif

/* FIXME: The NONCE value generation is predictable and NOT random.
 *        The NONCE value must be generated through a random number
 *        generator (RNG).
 */

/**
 * \brief Gets flash address based on the give nonce type
 *
 * \param[in] n_type Nonce type as described in \ref sst_nonce_t
 *
 * \return Returns flash address location for the given nonce type
 */
static uint32_t sst_get_nonce_flash_addr(enum sst_nonce_t n_type)
{
    switch (n_type) {
    case SST_SRK_NONCE:
        return SST_NONCE_AREA_ADDR;
    case SST_KEY_NONCE:
        return (SST_NONCE_AREA_ADDR + SST_NONCE_SIZE);
    /* default:  The default is not defined intentionally to force the
     *           compiler to check that all the enumeration values are
     *           covered in the switch.
     */
    }
}

/**
 * \brief Validates nonce value flash address based on the give nonce type
 *
 * \param[in] n_type Nonce type as described in \ref sst_nonce_t
 *
 * \return Returns SST_NONCE_VALID if the nonce value is valid. Otherwise,
 *         it returns SST_NONCE_INVALID.
 */
static int32_t sst_nonce_check_value(const uint8_t *nonce)
{
    uint32_t idx;

    for (idx = 0; idx < SST_NONCE_SIZE; idx++) {
        if (nonce[idx] != SST_FLASH_DEFAULT_VAL) {
            return SST_NONCE_VALID;
        }
    }

    return SST_NONCE_INVALID;
}

/**
 * \brief Writes nonce value in the flash address based on the give nonce type
 *
 * \param[in] n_type Nonce type as described in \ref sst_nonce_t
 * \param[in] nonce  Pointer to nonce value
 *
 * \return Returns values as described in \ref psa_sst_err_t
 */
static enum psa_sst_err_t write_nonce_value(enum sst_nonce_t n_type,
                                            const uint8_t *nonce)
{
    enum psa_sst_err_t err;
    uint8_t flash_sector_content[SST_SECTOR_SIZE];
    uint32_t nonce_addr;
    uint8_t *p_nonce = flash_sector_content;

    /* Reads the whole sector content */
    err = sst_flash_read_addr(SST_NONCE_SECTOR_BEGIN_ADDR, SST_SECTOR_SIZE,
                              flash_sector_content);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    /* Erases the sector content */
    err = sst_flash_erase_block_addr(SST_NONCE_SECTOR_BEGIN_ADDR);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    /* Copies nonce value in memory sector content */
    nonce_addr = sst_get_nonce_flash_addr(n_type);
    p_nonce += (nonce_addr - SST_NONCE_SECTOR_BEGIN_ADDR);
    sst_utils_memcpy(p_nonce, nonce, SST_NONCE_SIZE);

    /* Writes the sector content with the nonce value */
    err = sst_flash_write_addr(SST_NONCE_SECTOR_BEGIN_ADDR,
                               SST_SECTOR_SIZE, flash_sector_content);
    return err;
}

enum psa_sst_err_t sst_nonce_generate(uint32_t n_len, uint8_t *nonce)
{
    /* FIXME: This NONCE value generation is predictable and NOT random.
     *        The NONCE value must be generated through a random number
     *        generator (RNG).
     */
    static uint32_t val = 0x0BADC0DE;
    uint8_t *p_nonce = nonce;
    uint32_t n_bytes = n_len;

    if (n_len != SST_NONCE_SIZE) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    while (n_bytes) {
        if (n_bytes >= sizeof(val)) {
            sst_utils_memcpy(p_nonce, &val, sizeof(val));
            n_bytes -= sizeof(val);
            p_nonce += sizeof(val);
        } else {
            sst_utils_memcpy(p_nonce, &val, n_bytes);
            n_bytes = 0;
        }

        val++;
    }

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_nonce_read(enum sst_nonce_t n_type,
                                  uint32_t n_len, uint8_t *nonce)
{
    enum psa_sst_err_t err;
    uint32_t nonce_addr;

    if (n_len != SST_NONCE_SIZE) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    nonce_addr = sst_get_nonce_flash_addr(n_type);

    err = sst_flash_read_addr(nonce_addr, SST_NONCE_SIZE, nonce);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    return PSA_SST_ERR_SUCCESS;
}

enum psa_sst_err_t sst_nonce_write(enum sst_nonce_t n_type,
                                   uint32_t n_len, const uint8_t *nonce)
{
    int32_t valid_nonce;

    if (n_len != SST_NONCE_SIZE) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    valid_nonce = sst_nonce_check_value(nonce);
    if (valid_nonce == SST_NONCE_INVALID) {
        return PSA_SST_ERR_PARAM_ERROR;
    }

    return write_nonce_value(n_type, nonce);
}

int32_t sst_nonce_validate(const uint8_t *nonce, uint32_t n_len)
{
    if (n_len != SST_NONCE_SIZE) {
        return SST_NONCE_INVALID;
    }

    return sst_nonce_check_value(nonce);
}

enum psa_sst_err_t sst_nonce_invalidate(enum sst_nonce_t n_type)
{
    enum psa_sst_err_t err;
    uint8_t nonce[SST_NONCE_SIZE];
    uint32_t nonce_addr;
    int32_t is_valid;

    nonce_addr = sst_get_nonce_flash_addr(n_type);

    err = sst_flash_read_addr(nonce_addr, SST_NONCE_SIZE, nonce);
    if (err != PSA_SST_ERR_SUCCESS) {
        return err;
    }

    is_valid = sst_nonce_check_value(nonce);
    if (is_valid == SST_NONCE_INVALID) {
        return PSA_SST_ERR_SUCCESS;
    }

    sst_utils_memset(nonce, SST_FLASH_DEFAULT_VAL, SST_NONCE_SIZE);

    return write_nonce_value(n_type, nonce);
}
