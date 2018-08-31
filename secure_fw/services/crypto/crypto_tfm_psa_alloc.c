/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <limits.h>

#include "tfm_crypto_defs.h"

/* Pre include Mbed TLS headers */
#define LIB_PREFIX_NAME __tfm_crypto__
#include "mbedtls_global_symbols.h"

/* Include the Mbed TLS configuration file, the way Mbed TLS does it
 * in each of its header files. */
#if !defined(MBEDTLS_CONFIG_FILE)
#include "platform/ext/common/tfm_mbedtls_config.h"
#else
#include MBEDTLS_CONFIG_FILE
#endif

#include "psa_crypto.h"

/* The file "psa_crypto_struct.h" contains definitions for
 * implementation-specific structs that are declared in "psa_crypto.h". */
#include "psa_crypto_struct.h"

/**
 * \brief This value defines the maximum number of simultaneous operations
 *        supported by this implementation.
 */
#define TFM_CRYPTO_CONC_OPER_NUM (8)

struct tfm_crypto_operation_s {
    uint32_t in_use;                /*!< Indicates if the operation is in use */
    enum tfm_crypto_psa_operation_type type; /*!< Type of the operation */
    union {
        psa_cipher_operation_t cipher;       /*!< Cipher operation context */
        psa_mac_operation_t mac;             /*!< MAC operation context */
        psa_hash_operation_t hash;           /*!< Hash operation context */
    } operation;
};

static struct tfm_crypto_operation_s operation[TFM_CRYPTO_CONC_OPER_NUM] ={{0}};

/*!
 * \defgroup public Public functions
 *
 */

/*!@{*/
enum tfm_crypto_err_t tfm_crypto_alloc_operation(
                                        enum tfm_crypto_psa_operation_type type,
                                                                    void **oper)
{
    uint32_t i = 0;

    for (i=0; i<TFM_CRYPTO_CONC_OPER_NUM; i++) {
        if (operation[i].in_use == TFM_CRYPTO_NOT_IN_USE) {
            operation[i].in_use = TFM_CRYPTO_IN_USE;
            operation[i].type = type;
            *oper = (void *) &(operation[i].operation);
            return TFM_CRYPTO_ERR_PSA_SUCCESS;
        }
    }

    return TFM_CRYPTO_ERR_PSA_ERROR_NOT_PERMITTED;
}

enum tfm_crypto_err_t tfm_crypto_release_operation(void *oper)
{
    uint32_t i = 0;

    for (i=0; i<TFM_CRYPTO_CONC_OPER_NUM; i++) {
        if ( (operation[i].in_use == TFM_CRYPTO_IN_USE) &&
             (((void *) &(operation[i].operation)) == oper) ) {
            operation[i].in_use = TFM_CRYPTO_NOT_IN_USE;
            return TFM_CRYPTO_ERR_PSA_SUCCESS;
        }
    }

    return TFM_CRYPTO_ERR_PSA_ERROR_INVALID_ARGUMENT;
}

enum tfm_crypto_err_t tfm_crypto_check_operation(
                                        enum tfm_crypto_psa_operation_type type,
                                                                     void *oper)
{
    uint32_t i = 0;

    for (i=0; i<TFM_CRYPTO_CONC_OPER_NUM; i++) {
        if ( (operation[i].in_use == TFM_CRYPTO_IN_USE) &&
             (((void *) &(operation[i].operation)) == oper) &&
             (operation[i].type == type) ) {
            return TFM_CRYPTO_ERR_PSA_SUCCESS;
        }
    }

    return TFM_CRYPTO_ERR_PSA_ERROR_INVALID_ARGUMENT;
}
/*!@}*/
