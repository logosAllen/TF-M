/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__
#define __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__

#include <psa/crypto.h>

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

#endif /* __CC3XX_OPAQUE_BUILTIN_KEYS_PUBLIC_H__ */
