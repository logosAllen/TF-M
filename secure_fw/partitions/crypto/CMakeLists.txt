#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
cmake_policy(SET CMP0079 NEW)

# TODO docstrings
set(CRYPTO_ENGINE_BUF_SIZE                    CACHE STRING "" )
set(CRYPTO_CONC_OPER_NUM                      CACHE STRING "" )
set(CRYPTO_KEY_MODULE_DISABLED          FALSE CACHE BOOL   "" )
set(CRYPTO_AEAD_MODULE_DISABLED         FALSE CACHE BOOL   "" )
set(CRYPTO_MAC_MODULE_DISABLED          FALSE CACHE BOOL   "" )
set(CRYPTO_HASH_MODULE_DISABLED         FALSE CACHE BOOL   "" )
set(CRYPTO_CIPHER_MODULE_DISABLED       FALSE CACHE BOOL   "" )
set(CRYPTO_GENERATOR_MODULE_DISABLED    FALSE CACHE BOOL   "" )
set(CRYPTO_GENERATOR_MODULE_DISABLED    TRUE  CACHE BOOL   "" )
set(CRYPTO_ASYMMETRIC_MODULE_DISABLED   FALSE CACHE BOOL   "" )
if (TFM_PSA_API)
    set(CRYPTO_IOVEC_BUFFER_SIZE FALSE CACHE BOOL "")
endif()

#TODO convert
#Get the definition of what files we need to build
set (ENABLE_CRYPTO ON)
#The backend of the service is based on Mbed Crypto
set (CRYPTO_ENGINE_MBEDTLS ON)

add_library(tfm_partition_crypto STATIC)

target_sources(tfm_partition_crypto
    PRIVATE
        crypto_init.c
        crypto_alloc.c
        crypto_cipher.c
        crypto_hash.c
        crypto_mac.c
        crypto_key.c
        crypto_aead.c
        crypto_asymmetric.c
        crypto_key_derivation.c
)

target_include_directories(tfm_partition_crypto
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
)

# Linking to external interfaces
target_link_libraries(tfm_partition_crypto
    PRIVATE
        tfm_secure_api
        platform_s
        mbedcrypto_crypto_service
)
target_compile_definitions(tfm_partition_crypto
    PRIVATE
    $<$<BOOL:${CRYPTO_KEY_MODULE_DISABLED}>:tfm_partition_crypto_KEY_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_AEAD_MODULE_DISABLED}>:tfm_partition_crypto_AEAD_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_MAC_MODULE_DISABLED}>:tfm_partition_crypto_MAC_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_CIPHER_MODULE_DISABLED}>:tfm_partition_crypto_CIPHER_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_HASH_MODULE_DISABLED}>:tfm_partition_crypto_HASH_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_GENERATOR_MODULE_DISABLED}>:tfm_partition_crypto_GENERATOR_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_ASYMMETRIC_MODULE_DISABLED}>:tfm_partition_crypto_ASYMMETRIC_MODULE_DISABLED>
    $<$<BOOL:${CRYPTO_ENGINE_BUF_SIZE}>:tfm_partition_crypto_ENGINE_BUF_SIZE=${CRYPTO_ENGINE_BUF_SIZE}>
    $<$<BOOL:${CRYPTO_CONC_OPER_NUM}>:tfm_partition_crypto_CONC_OPER_NUM=${CRYPTO_CONC_OPER_NUM}>
    MBEDTLS_CONFIG_FILE="tfm_mbedcrypto_config.h"
)

if(NOT DEFINED TFM_PSA_API AND DEFINED CRYPTO_IOVEC_BUFFER_SIZE)
    target_compile_definitions(tfm_partition_crypto
        PRIVATE
        tfm_partition_crypto_IOVEC_BUFFER_SIZE=${CRYPTO_IOVEC_BUFFER_SIZE}
    )
endif()

############################ Secure API ########################################

target_sources(tfm_secure_api
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tfm_crypto_secure_api.c
)

# The veneers give warnings about not being properly declared so they get hidden
# to not overshadow _real_ warnings.
set_source_files_properties(tfm_partition_crypto_secure_api.c
    PROPERTIES
        COMPILE_FLAGS -Wno-implicit-function-declaration
)

############################ Partition Defs ####################################

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_partition_crypto
)

target_compile_definitions(tfm_partition_defs
    INTERFACE
        TFM_PARTITION_CRYPTO
)

############################### MBEDCRYPTO #####################################
cmake_policy(SET CMP0079 NEW)

set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(CMAKE_POLICY_DEFAULT_CMP0048 NEW)
set(ENABLE_TESTING OFF)
set(ENABLE_PROGRAMS OFF)
set(ENABLE_DOCS OFF)
set(INSTALL_MBEDTLS OFF)
set(INSTALL_MBEDTLS_HEADERS OFF)

# Current variables
set(mbedcrypto_static_target mbedcrypto_crypto_service)
set(mbedcrypto_lib_target mbedcrypto_lib_crypto_service)
# Future variables
set(lib_target lib_crypto_service)
set(mbedcrypto_target mbedcrypto_crypto_service)
set(mbedtls_target mbedtls_crypto_service)
set(mbedx509_target mbedx509_crypto_service)

add_subdirectory(${MBEDCRYPTO_PATH} ${CMAKE_CURRENT_BINARY_DIR}/mbedcrypto)

target_include_directories(mbedcrypto_crypto_service
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_definitions(mbedcrypto_crypto_service
    PUBLIC
        MBEDTLS_CONFIG_FILE="tfm_mbedcrypto_config.h"
        PSA_CRYPTO_SECURE
)

target_link_libraries(mbedcrypto_crypto_service
    PRIVATE
        psa_interface
)
