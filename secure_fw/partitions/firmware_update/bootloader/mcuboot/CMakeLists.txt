#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

if(BUILD_BOOTLOADER_INDEPENDENT)
    include(${BL2_INSTALL_PATH}/mcuboot_secure_config.cmake)
endif()

add_library(tfm_fwu_mcuboot_util INTERFACE)

target_sources(tfm_fwu_mcuboot_util
    INTERFACE
        ${MCUBOOT_PATH}/boot/bootutil/src/bootutil_public.c
        ${MCUBOOT_PATH}/boot/bootutil/src/tlv.c
        ${TFM_ROOT_SOURCE_DIR}/bl2/src/flash_map.c
        ${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot/flash_map_extended.c
        ./tfm_mcuboot_fwu.c
        $<$<BOOL:${DEFAULT_MCUBOOT_FLASH_MAP}>:${TFM_ROOT_SOURCE_DIR}/bl2/src/default_flash_map.c>
)

target_include_directories(tfm_fwu_mcuboot_util
    INTERFACE
        $<$<BOOL:${BUILD_BOOTLOADER_INDEPENDENT}>:${BL2_INSTALL_PATH}>
        ${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot/include
        ${MCUBOOT_PATH}/boot/bootutil/include
        ${MCUBOOT_PATH}/boot/bootutil/src
        ${CMAKE_CURRENT_SOURCE_DIR}/../
        ${MBEDCRYPTO_PATH}/include
)

target_link_libraries(tfm_fwu_mcuboot_util
    INTERFACE
        platform_region_defs
        $<$<NOT:$<BOOL:${BUILD_BOOTLOADER_INDEPENDENT}>>:mcuboot_config>
)

target_link_libraries(tfm_psa_rot_partition_fwu
    PRIVATE
        tfm_fwu_mcuboot_util
)

target_compile_definitions(tfm_psa_rot_partition_fwu
    PRIVATE
        MCUBOOT_${MCUBOOT_UPGRADE_STRATEGY}
        $<$<BOOL:${MCUBOOT_DIRECT_XIP_REVERT}>:MCUBOOT_DIRECT_XIP_REVERT>
)
