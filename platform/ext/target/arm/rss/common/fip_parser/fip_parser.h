/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __FIP_PARSER_H__
#define __FIP_PARSER_H__

#include "firmware_image_package.h"
#include "stddef.h"

#ifdef __cplusplus
extern "C" {
#endif

int fip_get_entry_by_uuid(uint32_t fip_base, uint32_t atu_map_size, uuid_t uuid,
                          uint64_t *offset, size_t *size);

#ifdef __cplusplus
}
#endif

#endif /* __FIP_PARSER_H__ */
