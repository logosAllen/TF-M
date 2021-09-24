/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __SPM_THREAD_H__
#define __SPM_THREAD_H__

#include "load/spm_load_api.h"

void spm_thread_init(struct partition_head_t *head);

#endif /* __SPM_THREAD_H__ */
