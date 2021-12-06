#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0079 NEW)

if(BL_BUILD)
    add_library(bl2_crypto_hw STATIC)
endif()
if(SPE_BUILD)
    add_library(crypto_service_crypto_hw STATIC)
endif()

add_subdirectory(${CRYPTO_HW_ACCELERATOR_TYPE})

################################ BL2 ###########################################

if(BL_BUILD)
    target_include_directories(bl2_crypto_hw
        PUBLIC
            interface
    )

    target_compile_definitions(bl2_crypto_hw
        PUBLIC
            CRYPTO_HW_ACCELERATOR
    )
endif()

############################ Crypto Service ####################################

if(SPE_BUILD)
    target_include_directories(crypto_service_crypto_hw
        PUBLIC
            interface
    )

    target_compile_definitions(crypto_service_crypto_hw
        PUBLIC
            CRYPTO_HW_ACCELERATOR
    )
endif()
