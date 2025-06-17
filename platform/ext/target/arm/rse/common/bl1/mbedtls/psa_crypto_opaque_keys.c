/*
 * Copyright (c) 2025, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#include "psa/crypto_opaque_keys.h"
#include "psa_crypto_opaque_key_ids.h"
#include "kmu_drv.h"

/* KMU keys are 256-bit long */
#define OPAQUE_KEY_SIZE ((size_t)32)

/**
 * @brief           Return the corresponding key size of the corresponding
 *                  opaque key.
 *
 * @param key_id    Opaque key ID.
 * @return size_t   The opaque key ID size in bytes.
 */
inline size_t psa_opaque_key_size(size_t key_id) {
    return OPAQUE_KEY_SIZE;
}

/**
 * @brief           translate they key id of an opaque key to its corresponding
 *                  HW key ID. The latter makes sense to actual consumer of
 *                  they key.
 *
 * @param[in] key_id    The opaque key ID.
 * @return size_t       The HW key slot ID.
 */
inline size_t psa_opaque_key_id_to_hw_id(size_t key_id) {
    switch (key_id) {
        case PSA_OPAQUE_KEY_ID_KRTL:
            return KMU_HW_SLOT_KRTL;

        case PSA_OPAQUE_KEY_ID_HUK:
            return KMU_HW_SLOT_HUK;

        case PSA_OPAQUE_KEY_ID_GUK:
            return KMU_HW_SLOT_GUK;

        case PSA_OPAQUE_KEY_ID_KP_CM:
            return KMU_HW_SLOT_KP_CM;

        case PSA_OPAQUE_KEY_ID_KCE_CM:
            return KMU_HW_SLOT_KCE_CM;

        case PSA_OPAQUE_KEY_ID_KP_DM:
            return KMU_HW_SLOT_KP_DM;

        case PSA_OPAQUE_KEY_ID_KCE_DM:
            return KMU_HW_SLOT_KCE_DM;
    }

    if ((key_id >= PSA_OPAQUE_KEY_ID_USER_SLOT_MIN) && (key_id <= PSA_OPAQUE_KEY_ID_USER_SLOT_MAX)) {
        return KMU_USER_SLOT_MIN + (key_id - PSA_OPAQUE_KEY_ID_USER_SLOT_MIN);
    }

    return PSA_OPAQUE_KEY_ID_INVALID;
}

/**
 * @brief           translate they key id of a HW key to its corresponding
 *                  Opaque key ID.
 *
 * @param[in] key_id    The HW key slot ID.
 * @return size_t       The opaque key ID.
 */
inline size_t psa_hw_key_id_to_opaque_id(size_t key_id) {
    switch (key_id) {
        case KMU_HW_SLOT_KRTL:
            return PSA_OPAQUE_KEY_ID_KRTL;

        case KMU_HW_SLOT_HUK:
            return PSA_OPAQUE_KEY_ID_HUK;

        case KMU_HW_SLOT_GUK :
            return PSA_OPAQUE_KEY_ID_GUK;

        case KMU_HW_SLOT_KP_CM :
            return PSA_OPAQUE_KEY_ID_KP_CM;

        case KMU_HW_SLOT_KCE_CM :
            return PSA_OPAQUE_KEY_ID_KCE_CM;

        case KMU_HW_SLOT_KP_DM :
            return PSA_OPAQUE_KEY_ID_KP_DM;

        case KMU_HW_SLOT_KCE_DM :
            return PSA_OPAQUE_KEY_ID_KCE_DM;
    }

    if ((key_id >= KMU_USER_SLOT_MIN ) && (key_id <= KMU_USER_SLOT_MAX)) {
        return  PSA_OPAQUE_KEY_ID_USER_SLOT_MIN + (key_id - KMU_USER_SLOT_MIN);
    }

    return PSA_OPAQUE_KEY_ID_INVALID;
}
