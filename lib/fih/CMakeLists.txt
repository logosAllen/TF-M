#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

add_library(tfm_fih STATIC)

target_sources(tfm_fih
    PRIVATE
        src/fault_injection_hardening.c
        src/fault_injection_hardening_random_delay.c
)

target_include_directories(tfm_fih
    PRIVATE
        ${MBEDCRYPTO_PATH}/include
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>

)

target_link_libraries(tfm_fih
    PRIVATE
        crypto_service_mbedcrypto_config
        $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:crypto_service_crypto_hw>
)

target_compile_definitions(tfm_fih
    PUBLIC
        TFM_FIH_PROFILE_${TFM_FIH_PROFILE}
        $<$<STREQUAL:${TFM_FIH_PROFILE},LOW>:TFM_FIH_PROFILE_ON>
        $<$<STREQUAL:${TFM_FIH_PROFILE},MEDIUM>:TFM_FIH_PROFILE_ON>
        $<$<STREQUAL:${TFM_FIH_PROFILE},HIGH>:TFM_FIH_PROFILE_ON>
)