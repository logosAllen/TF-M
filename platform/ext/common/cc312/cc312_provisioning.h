/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CC312_PROVISIONING_H__
#define __CC312_PROVISIONING_H__

#include "cc312_log.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Write the crypto keys to One-Time-Programmable memory
 *
 * The following keys is going to be provisioned:
 *  - Hardware Unique Key(HUK)
 *  - Hash of ROTPK
 *
 * \return 0 on success, non-zero otherwise
 */
int crypto_hw_accelerator_otp_provisioning();

#ifdef __cplusplus
}
#endif

#endif /* __CC312_PROVISIONING_H__ */
