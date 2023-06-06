/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSS_SECURE_WORD_COPY_H__
#define __RSS_SECURE_WORD_COPY_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void secure_word_copy(volatile uint32_t *dst, volatile const uint32_t *src, size_t word_count);

#ifdef __cplusplus
}
#endif

#endif /* __RSS_KMU_SLOT_IDS_H__ */
