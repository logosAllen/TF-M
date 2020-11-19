#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

add_library(tfm_sprt STATIC)

target_include_directories(tfm_sprt
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_sources(tfm_sprt
    PRIVATE
        ./crt_memcmp.c
        ./crt_memcpy.c
        ./crt_memmove.c
        ./crt_memset.c
        ./service_api.c
        ../../protected_storage/tfm_ps_secure_api.c
        ../../audit_logging/tfm_audit_secure_api.c
        ../../initial_attestation/tfm_attest_secure_api.c
        ../../internal_trusted_storage/tfm_its_secure_api.c
        ../../crypto/tfm_crypto_secure_api.c
        ../../platform/tfm_platform_secure_api.c
)

target_link_libraries(tfm_sprt
    platform_s
    psa_interface
    tfm_boot_status
    tfm_secure_api
)
