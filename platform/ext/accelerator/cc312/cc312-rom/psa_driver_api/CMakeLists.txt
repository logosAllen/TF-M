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
)

target_include_directories(cc312_rom_psa_api
    PUBLIC
        .
        include
)

target_link_libraries(cc312_rom_psa_api
    PRIVATE
        cc312_rom
)
