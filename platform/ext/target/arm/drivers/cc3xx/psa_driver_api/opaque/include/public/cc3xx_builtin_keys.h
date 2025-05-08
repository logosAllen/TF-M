/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__
#define __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__

#include <psa/crypto.h>
#include <psa/crypto_values.h>
#include <stdint.h>
#include "tfm_plat_crypto_keys.h"


#define CC3XX_BUILTIN_KEY_LOADER_KEY_LOCATION 0x74000

#define CC3XX_KEY_USAGE (PSA_KEY_USAGE_ENCRYPT | PSA_KEY_USAGE_DECRYPT)

#define CC3XX_BUILTIN_KEY_LOADER_LIFETIME \
    PSA_KEY_LIFETIME_FROM_PERSISTENCE_AND_LOCATION(PSA_KEY_LIFETIME_PERSISTENT, CC3XX_BUILTIN_KEY_LOADER_KEY_LOCATION)

#define BYTE_TO_BITS(byte) (byte << 3)
#define BITS_TO_BYTE(bits) (bits >> 3)

#define BUILTIN_KEY_BIT_SIZE_128    BITS_TO_BYTE(128)
#define BUILTIN_KEY_BIT_SIZE_256    BITS_TO_BYTE(256)

#define CC3XX_BUILTIN_KEY_ID_MIN    MBEDTLS_PSA_KEY_ID_BUILTIN_MIN | 0x370

/**
 * \brief The persistent key identifiers for TF-M builtin keys.
 *
 * The value of TFM_BUILTIN_KEY_ID_MIN (and therefore of the whole range) is
 * completely arbitrary except for being inside the PSA builtin keys range.
 *
 */
enum cc3xx_key_id_builtin {
    CC3XX_BUILTIN_KEY_ID_USER0 = CC3XX_BUILTIN_KEY_ID_MIN,
    CC3XX_BUILTIN_KEY_ID_USER1,
    CC3XX_BUILTIN_KEY_ID_USER2,
    CC3XX_BUILTIN_KEY_ID_USER3,
    CC3XX_BUILTIN_KEY_ID_USER4,
    CC3XX_BUILTIN_KEY_ID_USER5,
    CC3XX_BUILTIN_KEY_ID_USER6,
    CC3XX_BUILTIN_KEY_ID_USER7,
    CC3XX_BUILTIN_KEY_ID_USER8,
    CC3XX_BUILTIN_KEY_ID_USER9,
    CC3XX_BUILTIN_KEY_ID_USER10,
    CC3XX_BUILTIN_KEY_ID_USER11,
    CC3XX_BUILTIN_KEY_ID_USER12,
    CC3XX_BUILTIN_KEY_ID_USER13,
    CC3XX_BUILTIN_KEY_ID_USER14,
    CC3XX_BUILTIN_KEY_ID_USER15,
    CC3XX_BUILTIN_KEY_ID_MAX,
};

psa_status_t cc3xx_get_key_buffer_size(mbedtls_svc_key_id_t key_id, size_t *len);

psa_status_t cc3xx_get_builtin_key(psa_drv_slot_number_t slot_number, psa_key_attributes_t *attributes,
                                   uint8_t *key_buffer, size_t key_buffer_size, size_t *key_buffer_length);

psa_status_t cc3xx_set_builtin_key(psa_drv_slot_number_t slot_number, psa_algorithm_t alg, psa_algorithm_t alg2,
                                   uint8_t *key_buffer, size_t key_buffer_size);

#endif /* __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__ */
