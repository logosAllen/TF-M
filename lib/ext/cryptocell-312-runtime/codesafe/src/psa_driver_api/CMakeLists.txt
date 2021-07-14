#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

target_include_directories(${CC312_LIB_TARGET}
        PRIVATE
        include
        .
)

target_sources(${CC312_LIB_TARGET}
        PRIVATE
        # Entry points
        src/cc3xx_psa_cipher.c
        # Internal
        src/cc3xx_internal_aes.c
)

target_compile_definitions(${CC312_LIB_TARGET}
        PUBLIC
        MBEDTLS_PSA_CRYPTO_DRIVERS
        PSA_CRYPTO_DRIVER_CC3XX

        # Test definitions
        CC3XX_HAS_AES
        CC3XX_HAS_ALG_CBC
        CC3XX_HAS_ALG_CTR

        # Mbed TLS cipher test
        CIPHER_TEST
)
