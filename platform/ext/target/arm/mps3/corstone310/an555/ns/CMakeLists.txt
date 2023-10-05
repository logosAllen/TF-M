#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file is exported to NS side during CMake installation phase and renamed
# to CMakeLists.txt. It instructs how to build a platform on non-secture side.
# The structure and sources list are fully platform specific.

set(TFM_CRYPTO_TEST_ALG_CFB             OFF         CACHE BOOL      "Test CFB cryptography mode" FORCE)

add_library(platform_ns)

target_sources(platform_ns
    PRIVATE
        Driver_USART.c
        device/source/startup_corstone310.c
        device/source/system_core_init.c
        platform_ns_device_definition.c
        uart_cmsdk_drv.c
        uart_stdout.c
        systimer_armv8-m_drv.c
)

target_include_directories(platform_ns
    PRIVATE
        retarget
    PUBLIC
        cmsis
        device
        device/config
        device/include
        include
)

target_compile_definitions(platform_ns
    PUBLIC
        $<$<BOOL:${PLATFORM_DEFAULT_CRYPTO_KEYS}>:PLATFORM_DEFAULT_CRYPTO_KEYS>
)

target_link_libraries(platform_ns INTERFACE tfm_config)

if(${BL2})
    target_compile_definitions(platform_ns
        PUBLIC
            BL2=${BL2}
            BL2_HEADER_SIZE=${BL2_HEADER_SIZE}
            BL2_TRAILER_SIZE=${BL2_TRAILER_SIZE}
    )
endif()
