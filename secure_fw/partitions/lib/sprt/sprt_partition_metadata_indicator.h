/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SPRT_PARTITION_METADATA_INDICATOR_H__
#define __SPRT_PARTITION_METADATA_INDICATOR_H__

__attribute__((section("PMETAIND")))
struct partition_meta_t *p_partition_metadata;

#define PARTITION_METADATA_INDICATOR p_partition_metadata

#endif /* __SPRT_PARTITION_METADATA_INDICATOR_H__ */
