#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

target_sources(bl2
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/cmsis_core/startup_an521.c
)

target_add_scatter_file(bl2
    $<$<C_COMPILER_ID:ARMClang>:${PLATFORM_DIR}/ext/common/armclang/tfm_common_bl2.sct>
    $<$<C_COMPILER_ID:GNU>:${PLATFORM_DIR}/ext/common/gcc/tfm_common_bl2.ld>
    $<$<C_COMPILER_ID:IAR>:${PLATFORM_DIR}/ext/common/iar/tfm_common_bl2.icf>
)

target_sources(platform_bl2
    PRIVATE
        retarget/platform_retarget_dev.c
        cmsis_core/system_core_init.c
        cmsis_drivers/Driver_Flash.c
        native_drivers/arm_uart_drv.c
        cmsis_drivers/Driver_USART.c
)

target_include_directories(platform_bl2
    PUBLIC
        partition
        cmsis_core
        retarget
    PRIVATE
        .
        ${PLATFORM_DIR}/..
        native_drivers
)
