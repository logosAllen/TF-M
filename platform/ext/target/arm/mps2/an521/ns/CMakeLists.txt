#-------------------------------------------------------------------------------
# Copyright (c) 2020-2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file is exported to NS side during CMake installation phase and renamed
# to CMakeLists.txt. It lists and instructs on how to build platform support on
# non-secture(NS) side.

add_library(platform_ns)

target_sources(platform_ns
    PRIVATE
        arm_uart_drv.c
        timer_cmsdk.c
        uart_stdout.c
        Driver_USART.c
#        an521_ns_init.c
        cmsis_core/startup_an521.c
        cmsis_core/system_core_init.c
        retarget/platform_retarget_dev.c
)

target_include_directories(platform_ns
    PRIVATE
        retarget
    PUBLIC
        include
        cmsis
        cmsis_core
)

target_compile_definitions(platform_ns
    PUBLIC
        BL2_HEADER_SIZE=0x400
        BL2_TRAILER_SIZE=0x10400
        CONFIG_TFM_FLOAT_ABI=0
        CONFIG_TFM_USE_TRUSTZONE
        DAUTH_CHIP_DEFAULT
        MCUBOOT_IMAGE_NUMBER=2
        MCUBOOT_SIGN_RSA
        MCUBOOT_SIGN_RSA_LEN=3072
        PLATFORM_DEFAULT_CRYPTO_KEYS
        PLATFORM_NS_NV_COUNTERS
        PS_CRYPTO_AEAD_ALG_GCM
        PS_ENCRYPTION
        TFM_FIH_PROFILE_OFF
)
