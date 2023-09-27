#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_library(cc312_rom_psa_api STATIC)

# This layer is based on the cc312-rom driver, so it needs to have visibility of
# its include directories
set(CC3XX_ROM_INC_DIR "..")

target_sources(cc312_rom_psa_api
    PRIVATE
        ./src/cc3xx_psa_entropy.c
        ./src/cc3xx_psa_hash.c
        ./src/cc3xx_psa_init.c
        ./src/cc3xx_psa_mac.c
        ./src/cc3xx_psa_random.c
        ./src/cc3xx_psa_cipher.c
        ./src/cc3xx_psa_aead.c
        ./src/cc3xx_internal_cipher.c
)

# CC3XX_PSA_API_PLATFORM_CONFIG_DIR is used as a list of directories containing
# cc3xx_config.h and any other header filse required for platform configuration
# i.e. platform_base_address.h and similar
target_include_directories(cc312_rom_psa_api
    PUBLIC
        .
        include
        ${CC3XX_ROM_INC_DIR}
        ${CC3XX_PSA_API_PLATFORM_CONFIG_INC_DIR}
)

target_link_libraries(cc312_rom_psa_api
    PRIVATE
        cc312_rom
)
