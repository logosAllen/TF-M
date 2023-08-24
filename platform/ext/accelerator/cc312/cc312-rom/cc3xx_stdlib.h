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

/**
 * \brief This is a requirement for the maximum number of words that can
 *        be copied through a single call to \ref cc3xx_dpa_hardened_word_copy
 *
 * \note This isn't a configurable value in cc3xx_config.h as the initial values
 *       of the permutation buffer need to be updated if it is increased.
 */ 
#define CC3XX_STDLIB_SECURE_COPY_MAX_WORDS (8)

/**
 * \brief                        Copy a series of words in a randomised order.
 *                               Intended to be used as a DPA countermeasure
 *                               when copying key materal.
 *
 * \Note                         This function may take a variable amount of
 *                               time to execute.
 *
 * \param[out] dst               Destination buffer to copy into
 * \param[in]  src               Source buffer to copy from.
 * \param[in]  word_count        The amount of words to copy.
 */
void cc3xx_dpa_hardened_word_copy(volatile uint32_t *dst,
                                  volatile const uint32_t *src, size_t word_count);
/**
 * \brief Securely erases the buffer pointed by buf by overwriting it with random values. Assumes
 *        the size of the buffer in bytes is a multiple of 4
 *
 * \param[in,out] buf       Pointer to the input buffer, must be 4 byte aligned
 * \param[in]     len_words Length in words of the input buffer
 *
 */
void cc3xx_secure_erase_buffer(uint32_t *buf, size_t len_words);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_STDLIB_H */
