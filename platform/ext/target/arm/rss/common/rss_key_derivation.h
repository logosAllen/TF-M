/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSS_KEY_DERIVATION_H__
#define __RSS_KEY_DERIVATION_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

int rss_get_boot_state(uint8_t *state, size_t state_buf_len,
                       size_t *state_size);

int rss_derive_vhuk_seed(uint8_t *vhuk_seed, size_t vhuk_seed_buf_len,
                         size_t *vhuk_seed_size);

int rss_derive_cpak_seed(uint32_t kmu_output_slot);

int rss_derive_dak_seed(uint32_t kmu_output_slot);

int rss_derive_vhuk(uint8_t *vhuk_seeds, size_t vhuk_seeds_len,
                    uint32_t kmu_output_slot);

int rss_derive_session_key(uint8_t *ivs, size_t ivs_len,
                           uint32_t kmu_output_slot);

#ifdef __cplusplus
}
#endif

#endif /* __RSS_KEY_DERIVATION_H__ */
