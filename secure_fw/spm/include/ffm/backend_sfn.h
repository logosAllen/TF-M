/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BACKEND_SFN_H__
#define __BACKEND_SFN_H__

/* Calculate the service set. In SFN, nothing is calculated. */
#define BACKEND_SERVICE_SET(set, p_service)

#define BACKEND_SPM_INIT() tfm_spm_init()

/* Assign stack and stack limit. */
#define BACKEND_STACK_INIT(sp, sp_limit, buf, sz) do {                     \
            sp             = ((uint32_t)(buf) + (uint32_t)(sz)) & ~0x7UL;  \
            sp_limit       = ((uint32_t)(buf) + 7) & ~0x7UL;               \
        } while (0)

#endif /* __BACKEND_SFN_H__ */
