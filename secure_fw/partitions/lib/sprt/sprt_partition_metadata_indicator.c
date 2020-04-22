/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

__attribute__((section("PMETAIND")))
struct sprt_runtime_t *g_partition_metadata;
