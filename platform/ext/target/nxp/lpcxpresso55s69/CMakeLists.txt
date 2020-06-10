#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

#========================= Platform region defs ===============================#

target_include_directories(platform_region_defs
    INTERFACE
        partition
)

#========================= Platform common defs ===============================#

# Specify the location of platform specific build dependencies.
if (${CMAKE_C_COMPILER_ID} STREQUAL "ARMClang")
    message(FATAL_ERROR "Compiler '${CMAKE_C_COMPILER_ID}' is not supported")
elseif (${CMAKE_C_COMPILER_ID} STREQUAL "GNU")
    set_target_properties(platform_s PROPERTIES
        PLATFORM_SCATTER "${PLATFORM_DIR}/ext/common/gcc/tfm_common_s.ld"
        PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armgcc/startup_LPC55S69_cm33_core0_s.S"
    )
    set_target_properties(platform_ns PROPERTIES
        PLATFORM_SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armgcc/LPC55S69_cm33_core0_ns.ld"
        PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/Device/Source/armgcc/startup_LPC55S69_cm33_core0_ns.S"
        PLATFORM_RTX_LIB_PATH "${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Library/GCC/libRTX_V8MMN.a"
    )

    target_compile_definitions(platform_s PUBLIC
        __STARTUP_CLEAR_BSS_MULTIPLE
        __STARTUP_COPY_MULTIPLE
    )
else()
    message(FATAL_ERROR "Compiler '${CMAKE_C_COMPILER_ID}' is not supported")
endif()

#TODO options
set(BUILD_NATIVE_DRIVERS True)
set(ATTEST_CLAIM_VALUE_CHECK ON)
# set(BUILD_TARGET_HARDWARE_KEYS OFF)

#========================= Platform Secure ====================================#

target_include_directories(platform_s
    PUBLIC
        .
        Native_Driver
        Native_Driver/project_template/s
        Device/Config
        Device/Include
        partition
        ${PLATFORM_DIR}/ext/common
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/uart
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/debug_console
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/str
        ${PLATFORM_DIR}/include
)

target_sources(platform_s
    PRIVATE
        target_cfg.c
        spm_hal.c
        Native_Driver/project_template/s/board.c
        Native_Driver/project_template/s/clock_config.c
        Native_Driver/project_template/s/hardware_init.c
        Native_Driver/project_template/s/peripherals.c
        Native_Driver/project_template/s/pin_mux.c
        Native_Driver/system_LPC55S69_cm33_core0.c
        ${PLATFORM_DIR}/ext/target/nxp/common/CMSIS_Driver/Driver_Flash.c
        ${PLATFORM_DIR}/ext/target/nxp/common/CMSIS_Driver/Driver_USART.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/lists/generic_list.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_manager.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_port_uart.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/uart/usart_adapter.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_casper.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_clock.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_common.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_ctimer.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_flexcomm.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_gpio.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_hashcrypt.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_iap.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_power.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_reset.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_rng.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_usart.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_assert.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_sbrk.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/debug_console/fsl_debug_console.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/str/fsl_str.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/mpu_armv8m_drv.c
        ${PLATFORM_DIR}/ext/common/template/attest_hal.c
        ${PLATFORM_DIR}/ext/common/tfm_platform.c
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/lists/generic_list.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_manager.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_port_uart.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/uart/usart_adapter.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_casper.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_clock.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_common.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_ctimer.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_flexcomm.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_gpio.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_hashcrypt.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_iap.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_power.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_reset.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_rng.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_usart.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_assert.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_sbrk.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/debug_console/fsl_debug_console.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/str/fsl_str.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${PLATFORM_DIR}/ext/target/nxp/lpcxpresso55s69/Native_Driver/system_LPC55S69_cm33_core0.c>
        $<$<BOOL:BUILD_TARGET_NV_COUNTERS>:${PLATFORM_DIR}/ext/common/template/nv_counters.c>
        $<$<BOOL:BUILD_PLAT_TEST>:${CMAKE_CURRENT_SOURCE_DIR}/plat_test.c>
        $<$<BOOL:BUILD_TARGET_HARDWARE_KEYS>:${PLATFORM_DIR}/ext/common/template/tfm_initial_attestation_key_material.c>
        $<$<BOOL:BUILD_TARGET_HARDWARE_KEYS>:${PLATFORM_DIR}/ext/common/template/tfm_rotpk.c>
        $<$<BOOL:TFM_PARTITION_PLATFORM>:${CMAKE_CURRENT_SOURCE_DIR}/services/src/tfm_platform_system.c>
)

target_compile_options(platform_s
    PUBLIC
        -mcmse
)

#========================= Platform Non-Secure ================================#

target_sources(platform_ns
    PRIVATE
        Native_Driver/system_LPC55S69_cm33_core0.c
        Native_Driver/project_template/ns/board.c
        Native_Driver/project_template/ns/hardware_init.c
        Native_Driver/project_template/ns/clock_config.c
        Native_Driver/project_template/ns/peripherals.c
        Native_Driver/project_template/ns/pin_mux.c
        ${PLATFORM_DIR}/ext/target/nxp/common/CMSIS_Driver/Driver_USART.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/lists/generic_list.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_manager.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager/serial_port_uart.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/uart/usart_adapter.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_casper.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_clock.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_common.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_ctimer.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_flexcomm.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_gpio.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_hashcrypt.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_iap.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_power.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_reset.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_rng.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers/fsl_usart.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_assert.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/fsl_sbrk.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/debug_console/fsl_debug_console.c
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/str/fsl_str.c
)

target_include_directories(platform_ns
    PUBLIC
        .
        Device/Config
        Device/Include
        Native_Driver
        Native_Driver/project_template/ns
        ${PLATFORM_DIR}/ext/common
        ${PLATFORM_DIR}/ext/driver
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/uart
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/components/serial_manager
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/drivers
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/debug_console
        ${PLATFORM_DIR}/ext/target/nxp/common/Native_Driver/utilities/str
)
