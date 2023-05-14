#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)

# This CMake script is prepard by TF-M for building the non-secure side
# application and not used in secure build a tree being for export only.
# This file is renamed to spe/CMakeList.txt during installation phase

add_library(spe)

file(GLOB spe_sources "interface/src/*.c")

target_sources(spe
    PRIVATE
        ${spe_sources}
)

target_include_directories(spe
    PUBLIC
        interface/include
)

add_subdirectory(platform)

target_link_libraries(spe platform_ns)

target_add_scatter_file()

set(bin_dir ${CMAKE_BINARY_DIR})

add_custom_target(tfm_ns_binaries
    DEPENDS tfm_ns
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:tfm_ns> ${bin_dir}/tfm_ns.bin
    COMMAND ${CMAKE_OBJCOPY} -O elf32-littlearm $<TARGET_FILE:tfm_ns>  ${bin_dir}/tfm_ns.elf
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:tfm_ns> ${bin_dir}/tfm_ns.hex
)

add_custom_target(tfm_app_binaries
    DEPENDS tfm_ns_binaries
    COMMAND echo "=>= This target shall merges all binaries to the target single binary"
    COMMAND echo "=>= Incomplete"
)
