#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.11)
cmake_policy(SET CMP0076 NEW)

add_library(platform_s STATIC)
add_library(platform_region_defs INTERFACE)
if(NS)
    add_library(platform_ns STATIC)
endif()
if (BL2)
    add_library(platform_bl2 STATIC)
endif()

set(PLATFORM_DIR ${CMAKE_CURRENT_LIST_DIR})

add_subdirectory(ext/target/${TFM_PLATFORM})

#========================= Platform Secure ====================================#


target_include_directories(platform_s
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/common>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/driver>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/cmsis>
        $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:${CMAKE_CURRENT_SOURCE_DIR}/ext/accelerators/interface>
)

target_sources(platform_s
    PRIVATE
        ext/common/template/attest_hal.c
        ext/common/tfm_platform.c
        $<$<BOOL:BUILD_UART_STDOUT>:ext/common/uart_stdout.c>
        $<$<NOT:$<STREQUAL:${CRYPTO_HW_ACCELERATOR_OTP_STATE},ENABLED>>:ext/common/template/crypto_keys.c>
)

target_link_libraries(platform_s
    PRIVATE
        psa_interface
        tfm_secure_api
        platform_region_defs
        $<$<BOOL:${BL2}>:platform_bl2>
)

#========================= Platform Non-Secure ================================#

#TODO options
set(BUILD_UART_STDOUT ON)

if(NS)
    target_include_directories(platform_ns
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/common>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/driver>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/common>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/cmsis>
    )

    target_sources(platform_ns
        PRIVATE
            $<$<BOOL:${BUILD_UART_STDOUT}>:ext/common/uart_stdout.c>
    )

    target_link_libraries(platform_ns
        PRIVATE
            platform_region_defs
    )
endif()

#========================= Platform BL2 =======================================#
if(BL2)
    #TODO import policy
    target_include_directories(platform_bl2
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/cmsis>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/driver>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/common>
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext>
            $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:${CMAKE_CURRENT_SOURCE_DIR}/ext/accelerators/interface>
    )

    target_sources(platform_bl2
        PRIVATE
            $<$<BOOL:BUILD_BOOT_HAL>:ext/common/boot_hal.c>
            $<$<BOOL:BUILD_TARGET_NV_COUNTERS>:ext/common/template/nv_counters.c>
            $<$<BOOL:BUILD_UART_STDOUT>:ext/common/uart_stdout.c>
            $<$<BOOL:BUILD_TARGET_HARDWARE_KEYS>:ext/common/template/tfm_rotpk.c>
            $<$<BOOL:BUILD_TARGET_HARDWARE_KEYS>:ext/common/template/tfm_initial_attestation_key_material.c>
            $<$<NOT:$<STREQUAL:${CRYPTO_HW_ACCELERATOR_OTP_STATE},ENABLED>>:ext/common/template/crypto_keys.c>
    )

    target_link_libraries(platform_bl2
        PRIVATE
            psa_interface
            platform_region_defs
            bl2_hal
    )
endif()

#========================= Platform region defs ===============================#

#TODO maybe just link the other platforms to this
target_compile_definitions(platform_region_defs
    INTERFACE
        $<$<BOOL:${BL2}>:BL2>
        $<$<BOOL:${DAUTH_CHIP_DEFAULT}>:DAUTH_CHIP_DEFAULT>
        $<$<BOOL:${BL2}>:MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}>
)
