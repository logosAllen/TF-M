#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_library(cc312_rom_psa_api STATIC)

target_sources(cc312_rom_psa_api
    PRIVATE
        ./src/cc3xx_psa_entropy.c
        ./src/cc3xx_psa_hash.c
        ./src/cc3xx_psa_init.c
        ./src/cc3xx_psa_mac.c
        ./src/cc3xx_psa_random.c
        ./src/cc3xx_psa_cipher.c
        ./src/cc3xx_psa_aead.c
        ./src/cc3xx_psa_asymmetric_signature.c
        ./src/cc3xx_psa_asymmetric_encryption.c
        ./src/cc3xx_psa_key_generation.c
        ./src/cc3xx_psa_key_agreement.c
        ./src/cc3xx_internal_cipher.c
)

target_include_directories(cc312_rom_psa_api
    PUBLIC
        .
        include
)

target_link_libraries(cc312_rom_psa_api
    PUBLIC
        cc312_rom
        platform_bl1_1_interface
)

# FixMe: Until the PSA Crypto core of mbed TLS is upgraded to integrate
#        cc3xx_random entry points into the driver wrapper, we must use
#        the existing mechanism based on the following definition and
#        associated mbedtls_psa_external_get_random() function
#
target_compile_definitions(cc312_rom_psa_api
    PUBLIC
        MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG
)
