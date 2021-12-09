#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

target_sources(bl2
    PRIVATE
        $<$<C_COMPILER_ID:ARMClang>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armclang/startup_cmsdk_musca_bl2.s>
        $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/gcc/startup_cmsdk_musca_bl2.S>
        $<$<C_COMPILER_ID:IAR>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/iar/startup_cmsdk_musca_bl2.s>
)
target_add_scatter_file(bl2
        $<$<C_COMPILER_ID:ARMClang>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armclang/musca_bl2.sct>
        $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/gcc/musca_bl2.ld>
        $<$<C_COMPILER_ID:IAR>:${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/iar/musca_bl2.icf>
)

target_sources(platform_bl2
    PRIVATE
        Device/Source/system_core_init.c
        Device/Source/device_definition.c
        CMSIS_Driver/Driver_GFC100_EFlash.c
        Native_Driver/uart_pl011_drv.c
        CMSIS_Driver/Driver_USART.c
        Native_Driver/gfc100_eflash_drv.c
        Native_Driver/musca_b1_eflash_drv.c
        Native_Driver/musca_b1_scc_drv.c
)

target_include_directories(platform_bl2
    PUBLIC
        partition
        Device/Include
    INTERFACE
        cc312
    PRIVATE
        .
        CMSIS_Driver/Config
        Device/Config
        Native_Driver
        ${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot/include # for fih.h interop only
        ${MCUBOOT_PATH}/boot/bootutil/include # for fault_injection_hardening.h only
        ${CMAKE_BINARY_DIR}/bl2/ext/mcuboot # for mcuboot_config.h only
        Native_Driver
        Libraries
)
