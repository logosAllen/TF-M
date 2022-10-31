/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __CONFIG_PROFILE_SMALL_H__
#define __CONFIG_PROFILE_SMALL_H__


/* The max number of concurrent operations that can be active (allocated) at any time in Crypto */
#define CRYPTO_CONC_OPER_NUM                4

/*
 * Heap size for the crypto backend
 * Profile Small assigns a much smller heap size for backend crypto library as
 * asymmetric cryptography is not enabled and multi-part operations are enabled
 * only.
 * Assign 0x100 bytes for each operation and totally 0x400 byets for max 4
 * concurrent operation as set in CRYPTO_CONC_OPER_NUM above.
 */
#define CRYPTO_ENGINE_BUF_SIZE              0x400

/* Disable PSA Crypto asymmetric key signature module */
#define CRYPTO_ASYM_SIGN_MODULE_DISABLED    1

/* Disable PSA Crypto asymmetric key encryption module */
#define CRYPTO_ASYM_ENCRYPT_MODULE_DISABLED 1

/*
 * Only enable multi-part operations in Hash, MAC, AEAD and symmetric ciphers,
 * to optimize memory footprint in resource-constrained devices.
 */
#define CRYPTO_SINGLE_PART_FUNCS_DISABLED   1

/* Size of the ITS internal data transfer buffer */
#define ITS_BUF_SIZE                        32

/* The maximal number of secure services that are connected or requested at the same time */
#define CONFIG_TFM_CONN_HANDLE_MAX_NUM      3


#endif /* __CONFIG_PROFILE_SMALL_H__ */
