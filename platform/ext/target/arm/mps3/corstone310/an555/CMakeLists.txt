#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)

include(${CORSTONE310_COMMON_DIR}/common.cmake)

add_library(flash_drivers STATIC)

target_include_directories(flash_drivers
    PRIVATE
        ${PLATFORM_DIR}/ext/driver
        ${CORSTONE310_COMMON_DIR}/partition
        ${PLATFORM_DIR}/ext/target/arm/drivers/flash/common
        ${PLATFORM_DIR}/ext/target/arm/drivers/flash/emulated
)

target_sources(flash_drivers
    PRIVATE
        cmsis_drivers/Driver_Flash.c
        ${PLATFORM_DIR}/ext/target/arm/drivers/flash/emulated/emulated_flash_drv.c
)

if(BL_BUILD OR S_BUILD)
    target_link_libraries(flash_drivers
        PRIVATE
            cmsis_includes_s
    )
endif()

if(BL_BUILD)
    target_link_libraries(platform_bl2
        PRIVATE
            flash_drivers
    )
endif()

if(S_BUILD)
    target_link_libraries(platform_s
        PRIVATE
            flash_drivers
    )
endif()

if(NS_BUILD)
    target_link_libraries(platform_ns
        PRIVATE
            flash_drivers
    )
endif()
