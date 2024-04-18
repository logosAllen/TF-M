/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_KMU_KEYS_H__
#define __RSE_KMU_KEYS_H__

#include <stdint.h>
#include <stddef.h>

#include "tfm_plat_defs.h"
#include "rse_kmu_slot_ids.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief                     Derive a VHUK seed.
 *
 * \param[out] vhuk_seed         The buffer to derive the seed into.
 * \param[in]  vhuk_seed_buf_len The size of the seed buffer.
 * \param[out] vhuk_seed_size    The size of the seed.
 *
 * \return                       TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_derive_vhuk_seed(uint32_t *vhuk_seed, size_t vhuk_seed_buf_len,
                                         size_t *vhuk_seed_size);

/**
 * \brief                     setup the CPAK seed, and lock in a KMU slot.
 *
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_cpak_seed(void);

/**
 * \brief                     setup the DAK seed, and lock in a KMU slot.
 *
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_dak_seed(void);

/**
 * \brief                     setup the RoT CDI, and lock in a KMU slot.
 *
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_rot_cdi(void);

/**
 * \brief                     setup the VHUK, and lock in a KMU slot.
 *
 * \param[in]  vhuk_seeds     A buffer containing the seed values.
 * \param[in]  vhuk_seeds_len The size of the vhuk_seeds buffer. This must be
 *                            RSE_AMOUNT * 32 in size.
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_vhuk(const uint8_t *vhuk_seeds, size_t vhuk_seeds_len);

/**
 * \brief                     setup the session key, and lock into two KMU
 *                            slots.
 *
 * \note                      Due to a limitation in KMU key export, keys used
 *                            for AEAD (such as this one) require two slots. The
 *                            slots used will be `slot` and `slot + 1`. It is
 *                            invalid for `slot` to be `KMU_USER_SLOT_MAX`
 *
 * \param[in]  ivs            A buffer containing the iv values.
 * \param[in]  ivs_len        The size of the ivs buffer. This must be
 *                            RSE_AMOUNT * 32 in size.
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_session_key(const uint8_t *ivs, size_t ivs_len);

/**
 * \brief                     setup the CM provisioning key, and lock into two
 *                            KMU slots.
 *
 * \note                      Due to a limitation in KMU key export, keys used
 *                            for AEAD (such as this one) require two slots. The
 *                            slots used will be `slot` and `slot + 1`. It is
 *                            invalid for `slot` to be `KMU_USER_SLOT_MAX`
 *
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_cm_provisioning_key(void);

/**
 * \brief                     setup the DM provisioning key, and lock into two
 *                            KMU slots.
 *
 * \note                      Due to a limitation in KMU key export, keys used
 *                            for AEAD (such as this one) require two slots. The
 *                            slots used will be `slot` and `slot + 1`. It is
 *                            invalid for `slot` to be `KMU_USER_SLOT_MAX`
 *
 * \param[in]  slot           The KMU slot to setup and lock the seed into.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_dm_provisioning_key(void);

/**
 * \brief                     Setup the runtime secure image decryption key, and
 *                            lock in a KMU slot.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_runtime_secure_image_encryption_key(void);

/**
 * \brief                     Setup the runtime non-secure image decryption key,
 *                            and lock in a KMU slot.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_runtime_non_secure_image_encryption_key(void);

/**
 * \brief                     Setup the CC3XX PKA SRAM encryption key, and lock
 *                            into a KMU slot.
 *
 * \return                    TFM_PLAT_ERR_SUCCESS on success, non-zero on error.
 */
enum tfm_plat_err_t rse_setup_cc3xx_pka_sram_encryption_key(void);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_KMU_KEYS_H__ */
