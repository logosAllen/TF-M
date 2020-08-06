#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

set(STM_COMMON_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../common)

#========================= Platform region defs ===============================#

target_include_directories(platform_region_defs
    INTERFACE
        include
        ${STM_COMMON_DIR}/stm32l5xx/boards
)

target_compile_definitions(platform_region_defs
    INTERFACE
        $<$<OR:$<BOOL:${TEST_NS}>,$<BOOL:${TEST_S}>>:FLASH_LAYOUT_FOR_TEST>
)

#========================= Platform common defs ===============================#

# Specify the location of platform specific build dependencies.
target_sources(tfm_s
    PRIVATE
    $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_s.S>
)

target_add_scatter_file(tfm_s
    $<$<C_COMPILER_ID:GNU>:${PLATFORM_DIR}/ext/common/gcc/tfm_common_s.ld>
)

if(NS)
    target_sources(tfm_ns
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_ns.S>
    )
    target_add_scatter_file(tfm_ns
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/stm32l5xx_ns.ld>
    )
    target_link_libraries(tfm_ns
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Library/GCC/libRTX_V8MMN.a>
            # These libraries require linking to the veneers, so the veneers are
            # marked again here as a link dependency to get the ordering right
            tfm_s_veneers
    )
endif()

if(BL2)
    target_sources(bl2
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_bl2.S>
    )
    target_add_scatter_file(bl2
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/stm32l5xx_bl2.ld>
    )
endif()

#========================= Platform Secure ====================================#

target_include_directories(platform_s
    PUBLIC
        ${STM_COMMON_DIR}/stm32l5xx
        ${STM_COMMON_DIR}/stm32l5xx/Native_Driver
        ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver
        ${STM_COMMON_DIR}/stm32l5xx/Device/Include
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Inc
)

target_sources(platform_s
    PRIVATE
        ${STM_COMMON_DIR}/stm32l5xx/secure/system_stm32l5xx.c
        ${STM_COMMON_DIR}/stm32l5xx/secure/spm_hal.c
        ${STM_COMMON_DIR}/stm32l5xx/secure/target_cfg.c
        ${STM_COMMON_DIR}/stm32l5xx/secure/low_level_device.c
        ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver/low_level_flash.c
        ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver/low_level_com.c
        ${STM_COMMON_DIR}/stm32l5xx/Native_Driver/tick.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_flash.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_flash_ex.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_pwr_ex.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_gpio.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_uart.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_rcc.c
        ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_gtzc.c
        $<$<BOOL:${TFM_PARTITION_PLATFORM}>:${STM_COMMON_DIR}/stm32l5xx/secure/tfm_platform_system>
)

target_compile_options(platform_s
    PUBLIC
        -mcmse
)

target_compile_definitions(platform_s
    PUBLIC
        $<$<C_COMPILER_ID:GNU>:__STARTUP_CLEAR_BSS_MULTIPLE>
        $<$<C_COMPILER_ID:GNU>:__STARTUP_COPY_MULTIPLE>
)

#========================= Platform Non-Secure ================================#

if(NS)
    target_include_directories(platform_ns
        PUBLIC
            # ${STM_COMMON_DIR}/stm32l5xx/boards/nucleo_l552ze_q
            # ${STM_COMMON_DIR}/stm32l5xx
            # ${STM_COMMON_DIR}/stm32l5xx/Native_Driver
            # ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver
            ${STM_COMMON_DIR}/stm32l5xx/Device/Include
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Inc
            # ${MCUBOOT_PATH}/boot/bootutil/include
            # $<TARGET_PROPERTY:bl2,BINARY_DIR>/ext/mcuboot
            # ${CMAKE_SOURCE_DIR}/bl2/ext/mcuboot/include
    )

    target_sources(platform_ns
        PRIVATE
            ${STM_COMMON_DIR}/stm32l5xx/Device/Source/Templates/system_stm32l5xx.c
            ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver/low_level_com.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_pwr_ex.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_rcc.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_gpio.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_uart.c
            ${STM_COMMON_DIR}/stm32l5xx/Native_Driver/tick.c
    )
endif()

#========================= Platform BL2 =======================================#

if(BL2)
    target_include_directories(platform_bl2
        PUBLIC
            ${STM_COMMON_DIR}/stm32l5xx
            ${STM_COMMON_DIR}/stm32l5xx/Native_Driver
            ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver
            ${STM_COMMON_DIR}/stm32l5xx/Device/Include
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Inc
            ${MCUBOOT_PATH}/boot/bootutil/include
            $<TARGET_PROPERTY:bl2,BINARY_DIR>/ext/mcuboot
            ${CMAKE_SOURCE_DIR}/bl2/ext/mcuboot/include
    )

    target_sources(platform_bl2
        PRIVATE
            ${STM_COMMON_DIR}/stm32l5xx/Device/Source/Templates/system_stm32l5xx.c
            ${STM_COMMON_DIR}/stm32l5xx/bl2/boot_hal.c
            ${STM_COMMON_DIR}/stm32l5xx/bl2/tfm_low_level_security.c
            ${STM_COMMON_DIR}/stm32l5xx/secure/low_level_device.c
            ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver/low_level_flash.c
            ${STM_COMMON_DIR}/stm32l5xx/CMSIS_Driver/low_level_com.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_flash.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_flash_ex.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_pwr_ex.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_rcc.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_cortex.c
            ${STM_COMMON_DIR}/stm32l5xx/Native_Driver/mpu_armv8m_drv.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_gpio.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_uart.c
            ${STM_COMMON_DIR}/stm32l5xx/stm32l5xx_hal/Src/stm32l5xx_hal_gtzc.c
    )

    target_compile_options(platform_bl2
        PUBLIC
            -mcmse
    )
endif()
