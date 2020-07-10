#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
project(tfm_ns LANGUAGES ASM C)

############################# Test integration #################################

add_library(tfm_ns_integration_test STATIC EXCLUDE_FROM_ALL)

target_sources(tfm_ns_integration_test
    PRIVATE
        tfm_integ_test.c
)

target_include_directories(tfm_ns_integration_test
    PUBLIC
        .
)

target_link_libraries(tfm_ns_integration_test
    PUBLIC
        $<$<BOOL:${TEST_NS}>:tfm_ns_tests>
    PRIVATE
        psa_interface
        CMSIS_5_tfm_ns
        $<TARGET_PROPERTY:platform_ns,PLATFORM_RTX_LIB_PATH>
        psa_api_ns
)

target_compile_definitions(tfm_ns_integration_test
    PUBLIC
        $<$<BOOL:${TEST_NS}>:TEST_FRAMEWORK_NS>
        $<$<BOOL:${TEST_S}>:TEST_FRAMEWORK_S>
)

############################# TFM NS app #######################################

add_executable(tfm_ns)

target_sources(tfm_ns
    PRIVATE
        $<TARGET_PROPERTY:platform_ns,PLATFORM_STARTUP>
        main_ns.c
        os_wrapper_cmsis_rtos_v2.c
)

get_target_property(scatter_file  platform_ns PLATFORM_SCATTER)
target_add_scatter_file(tfm_ns ${scatter_file})

target_link_libraries(tfm_ns
    PRIVATE
        psa_api_ns
        platform_ns
        CMSIS_5_tfm_ns
        $<TARGET_PROPERTY:platform_ns,PLATFORM_RTX_LIB_PATH>
        tfm_s_veneers
        $<$<OR:$<BOOL:${TEST_NS}>,$<BOOL:${TEST_S}>>:tfm_ns_integration_test>
        psa_printf_api
)

set_target_properties(tfm_ns PROPERTIES
    SUFFIX ".axf"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_convert_to_bin_target(tfm_ns)

############################# CMSIS ############################################

include(FetchContent)

set(FETCHCONTENT_QUIET FALSE)
cmake_policy(SET CMP0079 NEW)

add_library(CMSIS_5_tfm_ns INTERFACE)

target_sources(CMSIS_5_tfm_ns
    INTERFACE
        ${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Config/RTX_Config.c
        ${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Source/rtx_lib.c
)

target_include_directories(CMSIS_5_tfm_ns
    INTERFACE
        ${CMSIS_5_PATH}/CMSIS/Core/Include
        ${CMSIS_5_PATH}/CMSIS/RTOS2/Include
        ${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Include
        ${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Config
)

target_link_libraries(CMSIS_5_tfm_ns
    INTERFACE
        platform_ns
)
