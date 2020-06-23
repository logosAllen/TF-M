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
    set_target_properties(platform_s PROPERTIES
        PLATFORM_SCATTER "${PLATFORM_DIR}/ext/common/armclang/tfm_common_s.sct"
        PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/armclang/startup_cmsdk_mps2_an521_s.s"
    )
    if(NS)
        set_target_properties(platform_ns PROPERTIES
            PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/armclang/startup_cmsdk_mps2_an521_ns.s"
            PLATFORM_SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/armclang/mps2_an521_ns.sct"
            PLATFORM_RTX_LIB_PATH "${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Library/ARM/RTX_V8MMN.lib"
        )
    endif()
    if(BL2)
        set_target_properties(platform_bl2 PROPERTIES
            PLATFORM_SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/armclang/mps2_an521_bl2.sct"
            PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/armclang/startup_cmsdk_mps2_an521_bl2.s"

        )
    endif()
elseif (${CMAKE_C_COMPILER_ID} STREQUAL "GNU")
    set_target_properties(platform_s PROPERTIES
        PLATFORM_SCATTER "${PLATFORM_DIR}/ext/common/gcc/tfm_common_s.ld"
        PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/gcc/startup_cmsdk_mps2_an521_s.S"
    )
    if(NS)
        set_target_properties(platform_ns PROPERTIES
            PLATFORM_SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/gcc/mps2_an521_ns.ld"
            PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/gcc/startup_cmsdk_mps2_an521_ns.S"
            PLATFORM_RTX_LIB_PATH "${CMSIS_5_PATH}/CMSIS/RTOS2/RTX/Library/GCC/libRTX_V8MMN.a"
        )
    endif()
    if(BL2)
        set_target_properties(platform_bl2 PROPERTIES
            PLATFORM_SCATTER "${CMAKE_CURRENT_SOURCE_DIR}/gcc/mps2_an521_bl2.ld"
            PLATFORM_STARTUP "${CMAKE_CURRENT_SOURCE_DIR}/gcc/startup_cmsdk_mps2_an521_bl2.S"
        )
    endif()

    target_compile_definitions(platform_s PUBLIC
        __STARTUP_CLEAR_BSS_MULTIPLE
        __STARTUP_COPY_MULTIPLE
    )
else()
    message(FATAL_ERROR "Compiler '${CMAKE_C_COMPILER_ID}' is not supported")
endif()

#TODO options
set(BUILD_NATIVE_DRIVERS True)

#========================= Platform Secure ====================================#

target_include_directories(platform_s
    PUBLIC
        .
        ..
        cmsis_drivers
        native_drivers
        partition
        retarget
        cmsis_core
        native_drivers/timer_cmsdk
        ${PLATFORM_DIR}/..
)

target_sources(platform_s
    PRIVATE
        cmsis_drivers/Driver_Flash.c
        cmsis_drivers/Driver_MPC.c
        cmsis_drivers/Driver_PPC.c
        cmsis_drivers/Driver_USART.c
        retarget/platform_retarget_dev.c
        cmsis_core/system_cmsdk_mps2_an521.c
        native_drivers/mpc_sie200_drv.c
        native_drivers/mpu_armv8m_drv.c
        native_drivers/ppc_sse200_drv.c
        spm_hal.c
        target_cfg.c
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${CMAKE_CURRENT_SOURCE_DIR}/native_drivers/ppc_sse200_drv.c>
        $<$<BOOL:BUILD_NATIVE_DRIVERS>:${CMAKE_CURRENT_SOURCE_DIR}/native_drivers/arm_uart_drv.c>
        $<$<BOOL:BUILD_PLAT_TEST>:${CMAKE_CURRENT_SOURCE_DIR}/plat_test.c>
        $<$<BOOL:BUILD_TIME>:${CMAKE_CURRENT_SOURCE_DIR}/native_drivers/timer_cmsdk/timer_cmsdk.c>
        $<$<BOOL:TFM_PARTITION_PLATFORM>:${CMAKE_CURRENT_SOURCE_DIR}/services/src/tfm_platform_system.c>
)

target_compile_options(platform_s
    PUBLIC
        -mcmse
)

#========================= Platform Non-Secure ================================#

if(NS)
    target_sources(platform_ns
        PRIVATE
            $<$<BOOL:BUILD_NATIVE_DRIVERS>:${CMAKE_CURRENT_SOURCE_DIR}/native_drivers/arm_uart_drv.c>
            cmsis_drivers/Driver_USART.c
            retarget/platform_retarget_dev.c
            cmsis_core/system_cmsdk_mps2_an521.c
    )

    target_include_directories(platform_ns
        PUBLIC
            .
            ${PLATFORM_DIR}/..
            retarget
            cmsis_core
            native_drivers
    )
endif()

#========================= Platform BL2 =======================================#

if(BL2)
    target_sources(platform_bl2
        PRIVATE
            $<$<STREQUAL:${CRYPTO_HW_ACCELERATOR_OTP_STATE},ENABLED>:${PLATFORM_DIR}/ext/common/template/crypto_keys.c>
            $<$<BOOL:BUILD_BOOT_HAL>:${CMAKE_CURRENT_SOURCE_DIR}/boot_hal.c>
            retarget/platform_retarget_dev.c
            cmsis_core/system_cmsdk_mps2_an521.c
            cmsis_drivers/Driver_Flash.c
            $<$<BOOL:BUILD_NATIVE_DRIVERS>:${CMAKE_CURRENT_SOURCE_DIR}/native_drivers/arm_uart_drv.c>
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
endif()
