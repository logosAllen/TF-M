/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_AES_H
#define CC3XX_AES_H

#include "cc3xx_error.h"
#include "cc3xx_config.h"
#include "cc3xx_dma.h"

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define AES_IV_LEN 16
#define AES_CTR_LEN 16
#define AES_GCM_FIELD_POINT_SIZE 16
#define AES_GCM_TAG_LEN 16

#define AES_BLOCK_SIZE 16
#define AES_MAX_KEY_LEN 32

typedef enum {
    CC3XX_AES_DIRECTION_ENCRYPT = 0b0U,
    CC3XX_AES_DIRECTION_DECRYPT = 0b1U,
} cc3xx_aes_direction_t;

typedef enum {
    CC3XX_AES_MODE_ECB      = 0b0000U,
    CC3XX_AES_MODE_CBC      = 0b0001U,
    CC3XX_AES_MODE_CTR      = 0b0010U,
    CC3XX_AES_MODE_GCM      = 0b1010U,
    CC3XX_AES_MODE_CMAC     = 0b0111U,
    CC3XX_AES_MODE_CCM      = 0b1011U,
} cc3xx_aes_mode_t;

typedef enum {
    CC3XX_AES_KEYSIZE_128 = 0b00U,
    CC3XX_AES_KEYSIZE_192 = 0b01U,
    CC3XX_AES_KEYSIZE_256 = 0b10U,
} cc3xx_aes_keysize_t;

typedef enum {
    CC3XX_AES_KEY_ID_HUK      = 0x0U,  /*!< Hardware unique key. Also referred to as RKEK */
    CC3XX_AES_KEY_ID_KRTL     = 0x1U,  /*!< RTL Key */
    CC3XX_AES_KEY_ID_KCP      = 0x2U,  /*!< DM provisioning key */
    CC3XX_AES_KEY_ID_KCE      = 0x3U,  /*!< DM code encryption key */
    CC3XX_AES_KEY_ID_KPICV    = 0x4U,  /*!< CM provisioning key */
    CC3XX_AES_KEY_ID_KCEICV   = 0x5U,  /*!< CM code encryption key */
    CC3XX_AES_KEY_ID_GUK      = 0xFU,  /*!< Group unique key. See CCA spec for information */
    CC3XX_AES_KEY_ID_USER_KEY = 0xFFU, /*!< Key input into registers manually */
} cc3xx_aes_key_id_t;

/* Note that parts of the AES state that can be reconstructed without the data
 * input by the _update functions is not kept at this layer, and must be
 * preserved by the restartable layer.
 */
struct cc3xx_aes_state_t {
    cc3xx_aes_mode_t mode;
    cc3xx_aes_direction_t direction;

    uint32_t iv[AES_IV_LEN / sizeof(uint32_t)];
#if defined(CC3XX_CONFIG_AES_CCM_ENABLE) && defined(CC3XX_CONFIG_AES_TUNNELLING_ENABLE)
    uint32_t tun1_iv[AES_IV_LEN / sizeof(uint32_t)];
#endif /* defined(CC3XX_CONFIG_AES_CCM_ENABLE) && defined(CC3XX_CONFIG_AES_TUNNELLING_ENABLE) */
    uint32_t ctr[AES_CTR_LEN / sizeof(uint32_t)];

    size_t crypted_length;
    size_t authed_length;
#ifdef CC3XX_CONFIG_AES_CCM_ENABLE
    size_t aes_to_crypt_len;
    size_t aes_to_auth_len;
#endif /* CC3XX_CONFIG_AES_CCM_ENABLE */

#ifdef CC3XX_CONFIG_AES_GCM_ENABLE
    uint32_t gcm_field_point[AES_GCM_FIELD_POINT_SIZE / sizeof(uint32_t)];
    uint32_t ghash_key[AES_GCM_FIELD_POINT_SIZE / sizeof(uint32_t)];
#endif /* CC3XX_CONFIG_AES_GCM_ENABLE */
#if defined(CC3XX_CONFIG_AES_GCM_ENABLE) || defined(CC3XX_CONFIG_AES_CCM_ENABLE)
    uint32_t counter_0[AES_CTR_LEN / sizeof(uint32_t)];
#endif /* defined(CC3XX_CONFIG_AES_GCM_ENABLE) || defined(CC3XX_CONFIG_AES_CCM_ENABLE) */

#ifdef CC3XX_CONFIG_AES_CCM_ENABLE
    uint32_t ccm_initial_iv_buf[AES_CTR_LEN / sizeof(uint32_t)];
    size_t ccm_initial_iv_size;
#endif /* CC3XX_CONFIG_AES_CCM_ENABLE */

#if defined(CC3XX_CONFIG_AES_CCM_ENABLE) \
    || defined (CC3XX_CONFIG_AES_GCM_ENABLE) \
    || defined (CC3XX_CONFIG_AES_CMAC_ENABLE)
    size_t aes_tag_len;
#endif

    cc3xx_aes_key_id_t key_id;
    cc3xx_aes_keysize_t key_size;
    uint8_t key_buf[32];

    struct cc3xx_dma_state_t dma_state;
};

cc3xx_err_t cc3xx_aes_init(cc3xx_aes_direction_t direction,
                           cc3xx_aes_mode_t mode, cc3xx_aes_key_id_t key_id,
                           const uint32_t *key, cc3xx_aes_keysize_t key_size,
                           const uint32_t *iv, size_t iv_len);


void cc3xx_aes_get_state(struct cc3xx_aes_state_t *state);
cc3xx_err_t cc3xx_aes_set_state(const struct cc3xx_aes_state_t *state);

void cc3xx_aes_set_tag_len(uint32_t tag_len);
void cc3xx_aes_set_data_len(uint32_t to_crypt_len, uint32_t to_auth_len);

void cc3xx_aes_set_output_buffer(uint32_t *out, size_t out_len);
void cc3xx_aes_update(const uint8_t* in, size_t in_len);
void cc3xx_aes_update_authed_data(const uint8_t* in, size_t in_len);
cc3xx_err_t cc3xx_aes_finish(uint32_t *tag);
void cc3xx_aes_uninit(void);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_AES_H */
