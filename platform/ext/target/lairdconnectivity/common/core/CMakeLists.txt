#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
# Copyright (c) 2020, Nordic Semiconductor ASA.
# Copyright (c) 2021, Laird Connectivity.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)
set(CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})

#========================= Platform common defs ===============================#

# Specify the location of platform specific build dependencies.

target_add_scatter_file(tfm_s
    $<$<C_COMPILER_ID:GNU>:${CMAKE_SOURCE_DIR}/platform/ext/target/lairdconnectivity/common/core/gcc/lairdconnectivity_bl5340_s.ld>
)

if(NS)
    target_add_scatter_file(tfm_ns
        $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/gcc/lairdconnectivity_bl5340_ns.ld>
    )
    target_link_libraries(CMSIS_5_tfm_ns
        INTERFACE
            CMSIS_5_RTX_V8MMN
    )
endif()

if(BL2)
    target_add_scatter_file(bl2
            $<$<C_COMPILER_ID:GNU>:${CMAKE_CURRENT_SOURCE_DIR}/gcc/lairdconnectivity_bl5340_bl2.ld>
    )
endif()

#========================= Platform Secure ====================================#

target_include_directories(platform_s
    PUBLIC
        .
        ../../../nordic_nrf/common/core/native_drivers
        ../../../nordic_nrf/common/core/nrfx
        ../../../nordic_nrf/common/core/nrfx/mdk
        ../../../nordic_nrf/common/core/nrfx/drivers/include
        ${PLATFORM_DIR}/..
)

target_sources(platform_s
    PRIVATE
        cmsis_drivers/Driver_Flash.c
        cmsis_drivers/Driver_QSPI.c
        cmsis_drivers/Driver_USART.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_uarte.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_nvmc.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twim.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twi_twim.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_qspi.c
        ../../../nordic_nrf/common/core/nrfx_glue.c
        ../../../nordic_nrf/common/core/native_drivers/mpu_armv8m_drv.c
        ../../../nordic_nrf/common/core/native_drivers/spu.c
        ../../../nordic_nrf/common/core/spm_hal.c
        ../../../nordic_nrf/common/core/tfm_hal_isolation.c
        nv_counters.c
        plat_test.c
)

target_compile_options(platform_s
    PUBLIC
        ${COMPILER_CMSE_FLAG}
)

#========================= Platform Non-Secure ================================#

target_include_directories(platform_ns
    PUBLIC
        .
        ../../../nordic_nrf/common/core/nrfx
        ../../../nordic_nrf/common/core/nrfx/mdk
        ../../../nordic_nrf/common/core/nrfx/drivers/include
        ${PLATFORM_DIR}/..
    PRIVATE
        ${PLATFORM_DIR}/../interface/include
)

target_sources(platform_ns
    PRIVATE
        cmsis_drivers/Driver_USART.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_uarte.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twim.c
        ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twi_twim.c
        ../../../nordic_nrf/common/core/nrfx_glue.c
        plat_test.c
)

#========================= Platform BL2 =======================================#

if(BL2)
    target_include_directories(platform_bl2
        PUBLIC
            .
            ../../../nordic_nrf/common/core/nrfx
            ../../../nordic_nrf/common/core/nrfx/mdk
            ../../../nordic_nrf/common/core/nrfx/drivers/include
        PRIVATE
            ${PLATFORM_DIR}/..
    )

    target_sources(platform_bl2
        PRIVATE
            boot_hal.c
            cmsis_drivers/Driver_Flash.c
            cmsis_drivers/Driver_QSPI.c
            cmsis_drivers/Driver_USART.c
            ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_uarte.c
            ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_nvmc.c
            ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twim.c
            ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_twi_twim.c
            ../../../nordic_nrf/common/core/nrfx/drivers/src/nrfx_qspi.c
            ../../../nordic_nrf/common/core/nrfx_glue.c
            nv_counters.c
    )
endif()
