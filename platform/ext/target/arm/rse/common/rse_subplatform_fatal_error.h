/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_SUBPLATFORM_FATAL_ERROR_H__
#define __RSE_SUBPLATFORM_FATAL_ERROR_H__

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void rse_subplatform_fatal_err(uint32_t err, void *sp);

#ifdef __cplusplus
}
#endif

#endif /* __RSE_SUBPLATFORM_FATAL_ERROR_H__ */
