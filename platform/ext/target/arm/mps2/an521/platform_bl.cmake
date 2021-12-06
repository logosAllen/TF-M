#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

target_sources(bl2
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/cmsis_core/startup_an521.c
)

target_add_scatter_file(bl2
    $<$<C_COMPILER_ID:ARMClang>:${CMAKE_CURRENT_SOURCE_DIR}/armclang/mps2_an521_bl2.sct>
    $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/gcc/mps2_an521_bl2.ld>
    $<$<C_COMPILER_ID:IAR>:${CMAKE_CURRENT_SOURCE_DIR}/iar/mps2_an521_bl2.icf>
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
