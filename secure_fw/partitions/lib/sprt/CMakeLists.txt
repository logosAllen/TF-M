#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)

add_library(tfm_sprt STATIC)

target_sources(tfm_sprt
    PRIVATE
        ./tfm_libsprt_c_memcmp.c
        ./tfm_libsprt_c_memcpy.c
        ./tfm_libsprt_c_memmove.c
)

target_link_libraries(tfm_sprt
    psa_api_s
    psa_printf_api
    platform_s
    psa_interface
)
