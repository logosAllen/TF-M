#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
# Copyright (c) 2022 Cypress Semiconductor Corporation (an Infineon company)
# or an affiliate of Cypress Semiconductor Corporation. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0076 NEW)
cmake_policy(SET CMP0079 NEW)

set(PLATFORM_DIR ${CMAKE_CURRENT_LIST_DIR})

add_library(platform_region_defs INTERFACE)
add_library(platform_common_interface INTERFACE)

if(SPE_BUILD)
    add_library(platform_s STATIC)
    add_library(platform_crypto_keys STATIC EXCLUDE_FROM_ALL)
endif()

if (BL_BUILD)
    add_library(platform_bl2 STATIC)

    if (BL1 AND PLATFORM_DEFAULT_BL1)
        add_library(platform_bl1 STATIC)
        add_library(platform_bl1_interface INTERFACE)
    endif()
endif()

if(NS_BUILD)
    add_library(platform_ns STATIC)
endif()

add_subdirectory(${PLATFORM_DIR}/ext/target/${TFM_PLATFORM} ${CMAKE_CURRENT_BINARY_DIR}/target)

# Control platform build
if(BL_BUILD)
    include(build/platform_bl.cmake)
endif()
if(SPE_BUILD)
    include(build/platform_s.cmake)
endif()
if(NS_BUILD)
    include(build/platform_ns.cmake)
endif()

#====================== CMSIS stack override interface ========================#

# NS linker scripts using the default CMSIS style naming conventions, while the
# secure and bl2 linker scripts remain untouched (region.h compatibility).
# To be compatible with the untouched files (which using ARMCLANG naming style),
# we have to override __INITIAL_SP and __STACK_LIMIT labels.

add_library(cmsis_stack_override INTERFACE)
target_compile_definitions(cmsis_stack_override
    INTERFACE
        $<$<C_COMPILER_ID:GNU>:__INITIAL_SP=Image$$ARM_LIB_STACK$$ZI$$Limit>
        $<$<C_COMPILER_ID:GNU>:__STACK_LIMIT=Image$$ARM_LIB_STACK$$ZI$$Base>
        $<$<C_COMPILER_ID:IAR>:__INITIAL_SP=ARM_LIB_STACK$$Limit>
        $<$<C_COMPILER_ID:IAR>:__STACK_LIMIT=ARM_LIB_STACK$$Base>
)

#========================= Platform Common interface ==========================#

target_include_directories(platform_common_interface
    INTERFACE
        ${CMAKE_CURRENT_LIST_DIR}/ext
        ${CMAKE_CURRENT_LIST_DIR}/ext/cmsis
        ${CMAKE_CURRENT_LIST_DIR}/ext/common
        ${CMAKE_CURRENT_LIST_DIR}/ext/driver
        ${CMAKE_CURRENT_LIST_DIR}/include
)

#========================= Platform region defs ===============================#

#TODO maybe just link the other platforms to this
target_compile_definitions(platform_region_defs
    INTERFACE
        $<$<BOOL:${BL1}>:BL1>
        $<$<BOOL:${BL2}>:BL2>
        BL2_HEADER_SIZE=${BL2_HEADER_SIZE}
        BL2_TRAILER_SIZE=${BL2_TRAILER_SIZE}
        BL1_HEADER_SIZE=${BL1_HEADER_SIZE}
        BL1_TRAILER_SIZE=${BL1_TRAILER_SIZE}
        $<$<BOOL:${PLATFORM_DEFAULT_BL1}>:PLATFORM_DEFAULT_BL1>
        $<$<BOOL:${SECURE_UART1}>:SECURE_UART1>
        DAUTH_${DEBUG_AUTHENTICATION}
        $<$<BOOL:${MCUBOOT_IMAGE_NUMBER}>:MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA_LEN=${MCUBOOT_SIGNATURE_KEY_LEN}>
        $<$<STREQUAL:${MCUBOOT_EXECUTION_SLOT},2>:LINK_TO_SECONDARY_PARTITION>
        $<$<BOOL:${TEST_PSA_API}>:PSA_API_TEST_${TEST_PSA_API}>
        $<$<BOOL:${TFM_CODE_SHARING}>:CODE_SHARING>
        $<$<OR:$<CONFIG:Debug>,$<CONFIG:relwithdebinfo>>:ENABLE_HEAP>
        PLATFORM_NS_NV_COUNTERS=${TFM_NS_NV_COUNTER_AMOUNT}
)
