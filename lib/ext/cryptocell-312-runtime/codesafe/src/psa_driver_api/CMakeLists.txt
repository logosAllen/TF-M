#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

target_include_directories(${CC312_LIB_TARGET}
    PUBLIC
        include
        .
)

target_sources(${CC312_LIB_TARGET}
    PRIVATE
        src/cc3xx_psa_hash.c
        src/cc3xx_psa_cipher.c
        src/cc3xx_psa_mac.c

        src/cc3xx_internal_aes.c
        src/cc3xx_internal_chacha20.c
)

target_compile_definitions(${CC312_LIB_TARGET}
    PUBLIC
        MBEDTLS_PSA_CRYPTO_DRIVERS
        PSA_CRYPTO_DRIVER_CC3XX

        # TEST DEFINITIONS
        CC3XX_HAS_AES
        CC3XX_HAS_CHACHA
        CC3XX_HAS_ALG_CBC
        CC3XX_HAS_ALG_CBC_PKCS7
        CC3XX_HAS_ALG_CTR
        CC3XX_HAS_ALG_OFB
)
