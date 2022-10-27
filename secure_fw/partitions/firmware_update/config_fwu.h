/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PARTITION_CRYPTO_H__
#define __CONFIG_PARTITION_CRYPTO_H__


/* The maximum permitted size for block in psa_fwu_write, in bytes. */
#ifndef PSA_FWU_MAX_BLOCK_SIZE
#define PSA_FWU_MAX_BLOCK_SIZE         1024
#endif

/* Size of the FWU internal data transfer buffer */
#ifndef TFM_FWU_BUF_SIZE
#define TFM_FWU_BUF_SIZE               PSA_FWU_MAX_BLOCK_SIZE
#endif

/* The stack size of the Firmware Update Secure Partition */
#ifndef FWU_STACK_SIZE
#define FWU_STACK_SIZE                 0x600
#endif


#endif /* __CONFIG_PARTITION_CRYPTO_H__ */
