/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_STDLIB_H
#define CC3XX_STDLIB_H

#include "stdint.h"
#include "stddef.h"

#ifdef __cplusplus
extern "C" {
#endif

void cc3xx_secure_word_copy(volatile uint32_t *dst, volatile const uint32_t *src, size_t word_count);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_STDLIB_H */
