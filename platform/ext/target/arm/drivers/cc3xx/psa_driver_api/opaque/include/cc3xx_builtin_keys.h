/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_OPAQUE_BUILTIN_KEYS_H__
#define __CC3XX_OPAQUE_BUILTIN_KEYS_H__

#include <psa/crypto.h>
#include <psa/crypto_values.h>
#include <stdint.h>
#include "tfm_plat_crypto_keys.h"

#include "public/cc3xx_builtin_key_ids.h"

#define CC3XX_BUILTIN_KEY_LOADER_KEY_LOCATION 0x74000

#define CC3XX_KEY_USAGE (PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT)

#define CC3XX_BUILTIN_KEY_LOADER_LIFETIME \
    PSA_KEY_LIFETIME_FROM_PERSISTENCE_AND_LOCATION(PSA_KEY_LIFETIME_PERSISTENT, CC3XX_BUILTIN_KEY_LOADER_KEY_LOCATION)

#define CC3XX_BUILTIN_KEY_SLOT_MIN      0x10
#define CC3XX_BUILTIN_KEY_SLOT_COUNT    (CC3XX_BUILTIN_KEY_SLOT_MAX - CC3XX_BUILTIN_KEY_SLOT_MIN)

#define CC3XX_BUILTIN_KEY_SLOT_INDEX(slot)      (slot - CC3XX_BUILTIN_KEY_SLOT_MIN)
#define CC3XX_BUILTIN_KEY_ID_PROM_SLOT(slot)    (CC3XX_BUILTIN_KEY_ID_MIN + CC3XX_BUILTIN_KEY_SLOT_INDEX(slot))

extern const struct kmu_key_export_config_t aes_key0_export_config_128;
extern const struct kmu_key_export_config_t aes_key0_export_config_256;
extern const struct kmu_key_export_config_t aes_key1_export_config_128;
extern const struct kmu_key_export_config_t aes_key1_export_config_256;

enum cc3xx_psa_drv_slot_number {
    CC3XX_BUILTIN_KEY_SLOT_USER0 = CC3XX_BUILTIN_KEY_SLOT_MIN,
    CC3XX_BUILTIN_KEY_SLOT_USER1,
    CC3XX_BUILTIN_KEY_SLOT_USER2,
    CC3XX_BUILTIN_KEY_SLOT_USER3,
    CC3XX_BUILTIN_KEY_SLOT_USER4,
    CC3XX_BUILTIN_KEY_SLOT_USER5,
    CC3XX_BUILTIN_KEY_SLOT_USER6,
    CC3XX_BUILTIN_KEY_SLOT_USER7,
    CC3XX_BUILTIN_KEY_SLOT_USER8,
    CC3XX_BUILTIN_KEY_SLOT_USER9,
    CC3XX_BUILTIN_KEY_SLOT_USER10,
    CC3XX_BUILTIN_KEY_SLOT_USER11,
    CC3XX_BUILTIN_KEY_SLOT_USER12,
    CC3XX_BUILTIN_KEY_SLOT_USER13,
    CC3XX_BUILTIN_KEY_SLOT_USER14,
    CC3XX_BUILTIN_KEY_SLOT_USER15,
    CC3XX_BUILTIN_KEY_SLOT_MAX,
};

struct cc3xx_builtin_key_store {
    enum cc3xx_key_id_builtin       key_id;
    enum cc3xx_psa_drv_slot_number  slot_number;
    uint32_t                        key_bit_size;
    psa_algorithm_t                 algorithm;
    psa_algorithm_t                 algorithm2;
};

psa_status_t cc3xx_get_key_buffer_size(mbedtls_svc_key_id_t key_id, size_t *len);

psa_status_t cc3xx_get_builtin_key(psa_drv_slot_number_t slot_number, psa_key_attributes_t *attributes,
                                   uint8_t *key_buffer, size_t key_buffer_size, size_t *key_buffer_length);

psa_status_t cc3xx_set_builtin_key(psa_drv_slot_number_t slot_number, psa_algorithm_t alg, psa_algorithm_t alg2,
                                   uint8_t *key_buffer, size_t key_buffer_size);

#endif /* __CC3XX_OPAQUE_BUILTIN_KEYS_H__ */
