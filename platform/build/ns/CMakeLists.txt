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

if (EXISTS ${PLATFORM_DIR}/ext/target/${TFM_PLATFORM}/preload_ns.cmake)
    include(${PLATFORM_DIR}/ext/target/${TFM_PLATFORM}/preload_ns.cmake)
    tfm_toolchain_reload_compiler()
endif()

add_library(platform_ns STATIC EXCLUDE_FROM_ALL)

add_subdirectory(${PLATFORM_DIR}/ext/target/${TFM_PLATFORM} ${CMAKE_CURRENT_BINARY_DIR}/target)

target_sources(platform_ns
    PRIVATE
        $<$<BOOL:${PLATFORM_DEFAULT_UART_STDOUT}>:${PLATFORM_DIR}/ext/common/uart_stdout.c>
        $<$<AND:$<NOT:$<BOOL:${SYMMETRIC_INITIAL_ATTESTATION}>>,$<BOOL:${TEST_NS_ATTESTATION}>>:${PLATFORM_DIR}/ext/common/template/tfm_initial_attest_pub_key.c>
    PUBLIC
        $<$<OR:$<BOOL:${TEST_S_FPU}>,$<BOOL:${TEST_NS_FPU}>>:${PLATFORM_DIR}/ext/common/test_interrupt.c>
)

target_link_libraries(platform_ns
    PUBLIC
        platform_common_interface
        platform_region_defs
        platform_ns_fih_headers
        tfm_ns_interface
)

target_compile_definitions(platform_ns
    PUBLIC
        $<$<STREQUAL:${CONFIG_TFM_FLOAT_ABI},hard>:CONFIG_TFM_FLOAT_ABI=2>
        $<$<STREQUAL:${CONFIG_TFM_FLOAT_ABI},soft>:CONFIG_TFM_FLOAT_ABI=0>
        $<$<BOOL:${TEST_NS_FPU}>:TEST_NS_FPU>
        $<$<BOOL:${CONFIG_TFM_ENABLE_CP10CP11}>:CONFIG_TFM_ENABLE_CP10CP11>
        $<$<BOOL:${PLATFORM_DEFAULT_CRYPTO_KEYS}>:PLATFORM_DEFAULT_CRYPTO_KEYS>
    PRIVATE
        $<$<BOOL:${TEST_NS_SLIH_IRQ}>:TEST_NS_SLIH_IRQ>
)

target_compile_options(platform_ns
    PUBLIC
        ${COMPILER_CP_FLAG}
)

########################### Dummy definitions from FIH ############################

add_library(platform_ns_fih_headers INTERFACE)

target_include_directories(platform_ns_fih_headers
    INTERFACE
        $<BUILD_INTERFACE:${TFM_ROOT_SOURCE_DIR}/lib/fih/inc>
)

# Turn off TF-M FIH in non-secure build. Only include the dummy definitions
target_compile_definitions(platform_ns_fih_headers
    INTERFACE
        TFM_FIH_PROFILE_OFF
)

target_compile_options(platform_ns_fih_headers
    INTERFACE
        $<$<C_COMPILER_ID:GNU>:-Wno-unused-value>
)
