/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PROFILE_MEDIUM_H__
#define __CONFIG_PROFILE_MEDIUM_H__

/* Disable PSA Crypto asymmetric key encryption module */
#define CRYPTO_ASYM_ENCRYPT_MODULE_ENABLED  0

/* Size of the ITS internal data transfer buffer */
#define ITS_BUF_SIZE                        32

#endif /* __CONFIG_PROFILE_MEDIUM_H__ */
