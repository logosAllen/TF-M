#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)

add_executable(tfm_s)
add_library(secure_fw INTERFACE)
add_library(tfm_secure_api STATIC)
add_library(tfm_partitions INTERFACE)
# Lots of seperate things need to know which partitions are enabled, so this
# meta-target is provided so the related compile definitions can be collected in
# such a way that they don't cause issues with linking to the full spm (which is
# the other place these could be collected) Actual definitions are placed in the
# directories of the partitions
add_library(tfm_partition_defs INTERFACE)

add_subdirectory(partitions/lib/sprt)
add_subdirectory(partitions/audit_logging)
add_subdirectory(partitions/crypto)
add_subdirectory(partitions/initial_attestation)
add_subdirectory(partitions/protected_storage)
add_subdirectory(partitions/internal_trusted_storage)
add_subdirectory(partitions/platform)
add_subdirectory(spm)

target_include_directories(secure_fw
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/partitions>
)

target_link_libraries(secure_fw
    INTERFACE
        tfm_spm
        tfm_partitions
        $<$<BOOL:${TEST_S}>:tfm_s_tests>
)

target_sources(tfm_s
    PRIVATE
        $<TARGET_PROPERTY:platform_s,PLATFORM_STARTUP>
)

target_link_options(tfm_s
    PRIVATE
    --entry=Reset_Handler
)

get_target_property(scatter_file  platform_s PLATFORM_SCATTER)
target_add_scatter_file(tfm_s ${scatter_file})

# Secure scatter file is generated from a template
add_dependencies(tfm_s
    tfm_generated_files
)

target_link_libraries(tfm_s
    PRIVATE
        secure_fw
        platform_s
        psa_interface
        tfm_sprt
)

set_target_properties(tfm_s
    PROPERTIES
        SUFFIX ".axf"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

add_convert_to_bin_target(tfm_s)

###################### PSA api (S lib) #########################################

target_include_directories(psa_api_s
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

############################ Secure API ########################################

target_include_directories(tfm_secure_api
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(tfm_secure_api
    PRIVATE
        psa_interface
        platform_s
)

############################# Secure veneers ###################################

add_library(tfm_s_veneers STATIC)

target_sources(tfm_s_veneers
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/s_veneers.o
)

# Since s_veneers.o doesn't exist when this is evaluated by cmake we need to
# explicity specify what language it will use.
set_target_properties(tfm_s_veneers
    PROPERTIES
        LINKER_LANGUAGE C
)

# Pretend we have a command to generate the veneers, when in reality all that's
# needed is the dependency on tfm_s. This is required for the ninja build system
add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/s_veneers.o
    COMMAND
    DEPENDS tfm_s
)

target_link_options(tfm_s
    PRIVATE
        ${LINKER_VENEER_OUTPUT_FLAG}${CMAKE_CURRENT_BINARY_DIR}/s_veneers.o
)
