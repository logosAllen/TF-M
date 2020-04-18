/*
 * t_cose_sign.h
 *
 * Copyright (c) 2019, Laurence Lundblade. All rights reserved.
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * See BSD-3-Clause license in README.md
 */

#ifndef __T_COSE_VERIFY_H__
#define __T_COSE_VERIFY_H__

#include <stdint.h>

#include "t_cose_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Context for signature verification.  It is about 24 bytes on a
 * 64-bit machine and 12 bytes on a 32-bit machine.
 */
struct t_cose_verify_ctx {
    /* Private data structure */
    struct t_cose_key     verification_key;
    int32_t               option_flags;
};

#ifdef __cplusplus
}
#endif


#endif /* __T_COSE_VERIFY_H__ */
