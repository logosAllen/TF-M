/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/**
 * \file sic_drv.h
 * \brief Driver for Arm Secure Instruction Cache (SIC).
 */

#ifndef __SIC_DRV_H__
#define __SIC_DRV_H__

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Arm SIC error enumeration types
 */
enum sic_error_t {
    SIC_ERROR_NONE,
    SIC_ERROR_INVALID_REGION,
    SIC_ERROR_INVALID_ADDRESS,
    SIC_ERROR_INVALID_SIZE,
    SIC_ERROR_INVALID_ALIGNMENT,
    SIC_ERROR_NO_HW_SUPPORT,
    SIC_ERROR_INVALID_OP_WHILE_ENABLED,
    SIC_ERROR_RBG_SEED_ALREADY_SET,
};

/**
 * \brief Arm SIC Authentication AXI manager Priviliged/Unpriviliged config types
 */
enum sic_axim_priv_t {
    SIC_AXIM_PRIV_FORWARD = 0b00,
    SIC_AXIM_PRIV_UNPRIV  = 0b10,
    SIC_AXIM_PRIV_PRIV    = 0b11,
};

/**
 * \brief Arm SIC Authentication AXI manager Secure/Non-Secure config types
 */
enum sic_axim_secure_t {
    SIC_AXIM_SECURE_FORWARD = 0b00,
    SIC_AXIM_SECURE_SEC     = 0b10,
    SIC_AXIM_SECURE_NONSEC  = 0b11,
};

/**
 * \brief Arm SIC Authentication AXI manager Data/Instruction config types
 */
enum sic_axim_dinst_t {
    SIC_AXIM_DINST_FORWARD     = 0b00,
    SIC_AXIM_DINST_DATA        = 0b10,
    SIC_AXIM_DINST_INSTRUCTION = 0b11,
};

/**
 * \brief Arm SIC Authentication AXI manager Cacheability config types
 */
enum sic_axim_cache_t {
    SIC_AXIM_CACHE_FORWARD = 0b00,
    SIC_AXIM_CACHE_FALSE   = 0b10,
    SIC_AXIM_CACHE_TRUE    = 0b11,
};

/**
 * \brief Arm SIC Authentication AXI manager configuration struct
 */
struct sic_auth_axim_config_t {
    enum sic_axim_priv_t   priv;
    enum sic_axim_secure_t secure;
    enum sic_axim_dinst_t  dinst;
    enum sic_axim_cache_t  bufferable;
    enum sic_axim_cache_t  modifiable;
    enum sic_axim_cache_t  allocate;
    enum sic_axim_cache_t  other_allocate;
};

/**
 * \brief Arm SIC digest size configuration types
 */
enum sic_digest_size_t {
    SIC_DIGEST_SIZE_128 = 0x1,
    SIC_DIGEST_SIZE_256 = 0x2,
};

/**
 * \brief Arm SIC digest size configuration types
 */
enum sic_digest_config_t {
    SIC_DIGEST_COMPARE_FIRST_QWORD = 0x0,
    SIC_DIGEST_COMPARE_LAST_QWORD = 0x1,
    SIC_DIGEST_COMPARE_ALL,
};

/**
 * \brief Arm SIC Decryption keysize configuration types
 */
enum sic_decrypt_keysize_t {
    SIC_DECRYPT_KEYSIZE_128 = 0x0,
    SIC_DECRYPT_KEYSIZE_256 = 0x0
};

/**
 * \brief Arm SIC Decryption mitigation config struct
 */
struct sic_decrypt_mitigations_config_t {
    bool aes_dfa_enable;
    bool aes_dummy_enable;
    bool aes_dummy_valid_phase_enable;
    bool aes_dummy_valid_key_enable;
    uint8_t aes_dr_pre_rounds_max;
    uint8_t aes_dr_post_rounds_max;
    uint8_t aes_dr_valid_rounds_max;
};

/**
 * \brief Arm SIC PMON mode configuration types
 */
enum sic_pmon_counting_mode_t {
    SIC_PMON_COUNT_EVENTS = 0x0,
    SIC_PMON_COUNT_WORDS  = 0x1
};


/**
 * \brief Arm SIC PMON counters struct
 */
struct sic_pmon_counters_t {
    uint32_t page_hit_counter;
    uint32_t page_miss_counter;
    uint32_t bypass_counter;
};

/**
 * \brief Arm SIC device configuration structure
 */
struct sic_dev_cfg_t {
    const uint32_t base;                         /*!< SIC base address */
};

/**
 * \brief Arm SIC device structure
 */
struct sic_dev_t {
    const struct sic_dev_cfg_t* const cfg;       /*!< SIC configuration */
};

#define SIC_DECRYPT_DR_NONCE_BYTE_LEN (0x8)

enum sic_error_t sic_enable(struct sic_dev_t *dev);
enum sic_error_t sic_disable(struct sic_dev_t *dev);

size_t sic_page_size_get(struct sic_dev_t *dev);
uint32_t sic_page_count_get(struct sic_dev_t *dev);

enum sic_error_t sic_auth_init(struct sic_dev_t *dev,
                               enum sic_digest_size_t digest_size,
                               enum sic_digest_config_t digest_config,
                               uintptr_t base, size_t size);

enum sic_error_t sic_auth_enable(struct sic_dev_t *dev);
enum sic_error_t sic_auth_disable(struct sic_dev_t *dev);

enum sic_error_t sic_auth_invalidate_pages(struct sic_dev_t *dev);

enum sic_error_t sic_auth_axim_cfg_set(struct sic_dev_t *dev,
                                       const struct sic_auth_axim_config_t *cfg);

enum sic_error_t sic_auth_axim_cfg_get(struct sic_dev_t *dev,
                                       struct sic_auth_axim_config_t *cfg);

enum sic_error_t sic_auth_table_set(struct sic_dev_t *dev, uint32_t *data,
                                    size_t data_len, size_t table_offset);

enum sic_error_t sic_decrypt_init(struct sic_dev_t *dev,
                                  enum sic_decrypt_keysize_t decrypt_keysize,
                                  bool decrypt_padding_enable);

enum sic_error_t sic_decrypt_region_enable(struct sic_dev_t *dev,
                                           uint8_t region_idx,
                                           uintptr_t base, size_t size,
                                           uint32_t fw_revision,
                                           uint32_t *nonce, uint32_t *key);

enum sic_error_t sic_decrypt_region_disable(struct sic_dev_t *dev,
                                            uint8_t region_idx);

enum sic_error_t sic_decrypt_mitigations_set(struct sic_dev_t *dev,
                                             const struct sic_decrypt_mitigations_config_t *cfg);
enum sic_error_t sic_decrypt_mitigations_get(struct sic_dev_t *dev,
                                             struct sic_decrypt_mitigations_config_t *cfg);

enum sic_error_t sic_decrypt_rbg_seed_set(struct sic_dev_t *dev,
                                          const uint8_t *seed,
                                          size_t seed_len);

enum sic_error_t sic_pmon_enable(struct sic_dev_t *dev,
                                 enum sic_pmon_counting_mode_t counting_mode,
                                 bool timer_enable, uint32_t timer_val);

enum sic_error_t sic_pmon_disable(struct sic_dev_t *dev);

enum sic_error_t sic_pmon_get_stats(struct sic_dev_t *dev,
                                    struct sic_pmon_counters_t *counters);

#ifdef __cplusplus
}
#endif

#endif /* __SIC_DRV_H__ */
