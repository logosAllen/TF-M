#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
cmake_policy(SET CMP0079 NEW)

add_library(tfm_partition_attestation STATIC)

target_sources(tfm_partition_attestation PRIVATE
    tfm_attestation.c
    tfm_attestation_req_mngr.c
    attestation_core.c
    attestation_key.c
    attest_token.c
)

target_include_directories(tfm_partition_attestation
    PUBLIC
        .
)

target_link_libraries(tfm_partition_attestation 
    PRIVATE 
        tfm_secure_api
        platform_s
        tfm_qcbor
        tfm_t_cose
        secure_fw
        psa_interface
)

# if (ATTEST_INCLUDE_OPTIONAL_CLAIMS)
#     target_compile_definitions(tfm_partition_attestation PRIVATE INCLUDE_OPTIONAL_CLAIMS)
# endif()

# if (ATTEST_INCLUDE_TEST_CODE)
#     target_compile_definitions(tfm_partition_attestation PRIVATE INCLUDE_TEST_CODE)
# endif()

# if (ATTEST_INCLUDE_COSE_KEY_ID)
#     target_compile_definitions(tfm_partition_attestation PRIVATE INCLUDE_COSE_KEY_ID)
# endif()

# if (ATTEST_BOOT_INTERFACE STREQUAL "INDIVIDUAL_CLAIMS")
#     target_compile_definitions(tfm_partition_attestation PRIVATE INDIVIDUAL_SW_COMPONENTS)
# endif()

########################### Attest defs ########################################

add_library(tfm_attestation_defs INTERFACE)

target_include_directories(tfm_attestation_defs
    INTERFACE
        .
)

############################ Secure API ########################################

target_sources(tfm_secure_api
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tfm_attestation_secure_api.c
)

# The veneers give warnings about not being properly declared so they get hidden
# to not overshadow _real_ warnings.
set_source_files_properties(tfm_attestation_secure_api.c
    PROPERTIES
        COMPILE_FLAGS -Wno-implicit-function-declaration
)

############################ Partition Defs ####################################

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_partition_attestation
)


target_compile_definitions(tfm_partition_defs
    INTERFACE
    TFM_PARTITION_INITIAL_ATTESTATION
)
