#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0076 NEW)
cmake_policy(SET CMP0079 NEW)

#========================= Platform BL2 =======================================#
if(BL2)
    #TODO import policy
    target_include_directories(platform_bl2
        PUBLIC
            $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:${PLATFORM_DIR}/ext/accelerator/interface>
            ${MCUBOOT_PATH}/boot/bootutil/include
            ${TFM_SOURCE_DIR}/bl2/ext/mcuboot/include
            ${TFM_SOURCE_DIR}/secure_fw/spm/include/boot
    )

    target_sources(platform_bl2
        PRIVATE
            ext/common/boot_hal_bl2.c
            $<$<BOOL:${PLATFORM_DEFAULT_UART_STDOUT}>:${PLATFORM_DIR}/ext/common/uart_stdout.c>
            $<$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>:${PLATFORM_DIR}/ext/common/template/nv_counters.c>
            $<$<BOOL:${PLATFORM_DEFAULT_ROTPK}>:${PLATFORM_DIR}/ext/common/template/tfm_rotpk.c>
            $<$<OR:$<AND:$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>,$<BOOL:${TFM_PARTITION_PROTECTED_STORAGE}>>,$<BOOL:${PLATFORM_DEFAULT_OTP}>>:${PLATFORM_DIR}/ext/common/template/flash_otp_nv_counters_backend.c>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:${PLATFORM_DIR}/ext/common/template/otp_flash.c>
    )

    target_link_libraries(platform_bl2
        PUBLIC
            platform_common_interface
            platform_region_defs
            cmsis_stack_override
        PRIVATE
            bl2_hal
            mcuboot_config
    )

    target_compile_definitions(platform_bl2
        PUBLIC
            BL2
            MCUBOOT_${MCUBOOT_UPGRADE_STRATEGY}
            $<$<BOOL:${MCUBOOT_DIRECT_XIP_REVERT}>:MCUBOOT_DIRECT_XIP_REVERT>
            $<$<BOOL:${SYMMETRIC_INITIAL_ATTESTATION}>:SYMMETRIC_INITIAL_ATTESTATION>
            $<$<BOOL:${MCUBOOT_HW_KEY}>:MCUBOOT_HW_KEY>
            MCUBOOT_FIH_PROFILE_${MCUBOOT_FIH_PROFILE}
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:PLATFORM_DEFAULT_OTP>
            $<$<BOOL:${OTP_NV_COUNTERS_RAM_EMULATION}>:OTP_NV_COUNTERS_RAM_EMULATION>
            $<$<BOOL:${TFM_DUMMY_PROVISIONING}>:TFM_DUMMY_PROVISIONING>
            $<$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>:PLATFORM_DEFAULT_NV_COUNTERS>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP_WRITEABLE}>:OTP_WRITEABLE>
    )

    target_compile_options(platform_bl2
        PUBLIC
            ${BL2_COMPILER_CP_FLAG}
    )
endif()

if(BL1 AND PLATFORM_DEFAULT_BL1)
    #========================= Platform BL1_1 =====================================#

    target_include_directories(platform_bl1_1_interface
        INTERFACE
            ${PLATFORM_DIR}
            ${PLATFORM_DIR}/include
            ${PLATFORM_DIR}/ext/cmsis
            ${PLATFORM_DIR}/ext/driver
            ${TFM_SOURCE_DIR}/secure_fw/spm/include/boot
    )

    target_link_libraries(platform_bl1_1_interface
        INTERFACE
            platform_region_defs
            platform_common_interface
            cmsis_stack_override
    )

    target_compile_definitions(platform_bl1_1_interface
        INTERFACE
            $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:CRYPTO_HW_ACCELERATOR>
            $<$<BOOL:${TFM_BL1_LOGGING}>:TFM_BL1_LOGGING>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:PLATFORM_DEFAULT_OTP>
            $<$<BOOL:${OTP_NV_COUNTERS_RAM_EMULATION}>:OTP_NV_COUNTERS_RAM_EMULATION>
            $<$<BOOL:${TFM_DUMMY_PROVISIONING}>:TFM_DUMMY_PROVISIONING>
            $<$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>:PLATFORM_DEFAULT_NV_COUNTERS>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP_WRITEABLE}>:OTP_WRITEABLE>
            $<$<BOOL:${TFM_BL1_MEMORY_MAPPED_FLASH}>:TFM_BL1_MEMORY_MAPPED_FLASH>
            $<$<BOOL:${TFM_BL1_2_IN_OTP}>:TFM_BL1_2_IN_OTP>
    )

    target_sources(platform_bl1_1
        PRIVATE
            ${PLATFORM_DIR}/ext/common/boot_hal_bl1_1.c
            ${PLATFORM_DIR}/ext/common/uart_stdout.c
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:${PLATFORM_DIR}/ext/common/template/flash_otp_nv_counters_backend.c>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:${PLATFORM_DIR}/ext/common/template/otp_flash.c>
    )

    target_link_libraries(platform_bl1_1
        PUBLIC
            platform_bl1_1_interface
            platform_region_defs
        PRIVATE
            tfm_fih
            tfm_fih_headers
    )

    #========================= Platform BL1_2 =====================================#

    target_include_directories(platform_bl1_2
        PRIVATE
            ${PLATFORM_DIR}
            ${PLATFORM_DIR}/include
            ${PLATFORM_DIR}/ext/cmsis
            ${PLATFORM_DIR}/ext/driver
            ${TFM_SOURCE_DIR}/secure_fw/spm/include/boot
    )

    target_link_libraries(platform_bl1_2
        INTERFACE
            platform_region_defs
            platform_common_interface
            cmsis_stack_override
    )

    target_compile_definitions(platform_bl1_2
        INTERFACE
            $<$<BOOL:${CRYPTO_HW_ACCELERATOR}>:CRYPTO_HW_ACCELERATOR>
            $<$<BOOL:${TFM_BL1_LOGGING}>:TFM_BL1_LOGGING>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:PLATFORM_DEFAULT_OTP>
            $<$<BOOL:${OTP_NV_COUNTERS_RAM_EMULATION}>:OTP_NV_COUNTERS_RAM_EMULATION>
            $<$<BOOL:${TFM_DUMMY_PROVISIONING}>:TFM_DUMMY_PROVISIONING>
            $<$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>:PLATFORM_DEFAULT_NV_COUNTERS>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP_WRITEABLE}>:OTP_WRITEABLE>
            $<$<BOOL:${TFM_BL1_MEMORY_MAPPED_FLASH}>:TFM_BL1_MEMORY_MAPPED_FLASH>
            $<$<BOOL:${TFM_BL1_2_IN_OTP}>:TFM_BL1_2_IN_OTP>
    )

    target_sources(platform_bl1_2
        PRIVATE
            ${PLATFORM_DIR}/ext/common/boot_hal_bl1_2.c
            $<$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>:${PLATFORM_DIR}/ext/common/template/nv_counters.c>
            $<$<OR:$<BOOL:${PLATFORM_DEFAULT_NV_COUNTERS}>,$<BOOL:${PLATFORM_DEFAULT_OTP}>>:${PLATFORM_DIR}/ext/common/template/flash_otp_nv_counters_backend.c>
            $<$<BOOL:${PLATFORM_DEFAULT_OTP}>:${PLATFORM_DIR}/ext/common/template/otp_flash.c>
    )

    target_link_libraries(platform_bl1_2
        PUBLIC
            platform_bl1_1_interface
        PRIVATE
            tfm_fih
            tfm_fih_headers
            platform_region_defs
            bl1_1_shared_lib_interface
    )

    # BL1 reuses TF-M FIH
    add_subdirectory(${TFM_SOURCE_DIR}/lib/fih ${CMAKE_CURRENT_BINARY_DIR}/fih)
endif()
