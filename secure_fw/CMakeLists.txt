#-------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
# Copyright (c) 2021-2022 Cypress Semiconductor Corporation (an Infineon
# company) or an affiliate of Cypress Semiconductor Corporation. All rights
# reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

if(POLICY CMP0123)
    cmake_policy(SET CMP0123 NEW)
endif()

list(APPEND CMAKE_MODULE_PATH ${TFM_SOURCE_DIR}/cmake)
include(version)
include(remote_library)

include(${CMAKE_CURRENT_LIST_DIR}/config/set_spe_config.cmake)

########################### Compiler configuration #############################

# Reset the toolchain flags
include(${TFM_TOOLCHAIN_FILE})
set(CMAKE_PROJECT_INCLUDE_BEFORE ${TFM_SOURCE_DIR}/cmake/disable_compiler_detection.cmake)

project("TF-M-SPE" VERSION ${TFM_VERSION} LANGUAGES C CXX ASM)
tfm_toolchain_reload_compiler()

# Synchronise the install path variables. If CMAKE_INSTALL_PREFIX is manually
# set then set both to the value of that, else set both to the value of
# TFM_INSTALL_PATH. This has to be done after the call to `project()`.
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX  ${TFM_INSTALL_PATH} CACHE PATH  "" FORCE)
else()
    set(TFM_INSTALL_PATH  ${CMAKE_INSTALL_PREFIX} CACHE PATH  "Path to which to install TF-M files" FORCE)
endif()

################################################################################

add_subdirectory(${TFM_SOURCE_DIR}/lib/ext
                 ${CMAKE_CURRENT_BINARY_DIR}/lib/ext)
add_subdirectory(${TFM_SOURCE_DIR}/lib/fih
                 ${CMAKE_CURRENT_BINARY_DIR}/lib/fih)
add_subdirectory(${TFM_SOURCE_DIR}/tools
                 ${CMAKE_CURRENT_BINARY_DIR}/tools)

########################### secure firmware build ##############################

add_executable(tfm_s)
add_library(secure_fw INTERFACE)

add_subdirectory(spm)
add_subdirectory(partitions)

target_include_directories(tfm_config
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/crypto
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/firmware_update
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/initial_attestation
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/internal_trusted_storage
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/platform
        ${CMAKE_CURRENT_SOURCE_DIR}/partitions/protected_storage
        ${CMAKE_CURRENT_SOURCE_DIR}/spm/include
        ${CMAKE_BINARY_DIR}/generated/interface/include
)

target_compile_definitions(tfm_config
    INTERFACE
        $<$<STREQUAL:${PS_CRYPTO_AEAD_ALG},PSA_ALG_GCM>:PS_CRYPTO_AEAD_ALG_GCM>
        $<$<STREQUAL:${PS_CRYPTO_AEAD_ALG},PSA_ALG_CCM>:PS_CRYPTO_AEAD_ALG_CCM>
        $<$<BOOL:${PS_ENCRYPTION}>:PS_ENCRYPTION>
)

target_include_directories(secure_fw
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/partitions>
)

target_link_libraries(secure_fw
    INTERFACE
        tfm_spm
        tfm_partitions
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

target_compile_options(tfm_s
    PUBLIC
        ${COMPILER_CP_FLAG}
)

target_link_options(tfm_s
    PRIVATE
        --entry=Reset_Handler
        $<$<C_COMPILER_ID:GNU>:-Wl,-Map=${CMAKE_BINARY_DIR}/bin/tfm_s.map>
        $<$<C_COMPILER_ID:ARMClang>:--map>
        $<$<C_COMPILER_ID:IAR>:--map\;${CMAKE_BINARY_DIR}/bin/tfm_s.map>
    PUBLIC
        ${LINKER_CP_OPTION}
)

add_convert_to_bin_target(tfm_s)

############################ Secure API ########################################

set_source_files_properties(
    ${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_svc.c
    ${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_cross.c
    ${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_sfn.c
    PROPERTIES
    COMPILE_FLAGS $<$<C_COMPILER_ID:GNU>:-Wno-unused-parameter>
    COMPILE_FLAGS $<$<C_COMPILER_ID:ARMClang>:-Wno-unused-parameter>
)

target_sources(tfm_sprt
    PRIVATE
        $<$<BOOL:${CONFIG_TFM_PSA_API_SUPERVISOR_CALL}>:${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_svc.c>
        $<$<BOOL:${CONFIG_TFM_PSA_API_CROSS_CALL}>:${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_cross.c>
        $<$<BOOL:${CONFIG_TFM_PSA_API_SFN_CALL}>:${CMAKE_CURRENT_SOURCE_DIR}/spm/cmsis_psa/psa_interface_sfn.c>
)

############################# Secure veneers ###################################

if(CONFIG_TFM_USE_TRUSTZONE)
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

    # Pretend we have a command to generate the veneers, when in reality all
    # that's needed is the dependency on tfm_s. This is required for the ninja
    # build system
    add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/s_veneers.o
        COMMAND
        DEPENDS tfm_s
    )

    target_link_options(tfm_s
        PRIVATE
            ${LINKER_VENEER_OUTPUT_FLAG}${CMAKE_CURRENT_BINARY_DIR}/s_veneers.o
    )
endif()

############################## SPE components ###################################

add_subdirectory(${TFM_SOURCE_DIR}/interface
                 ${CMAKE_CURRENT_BINARY_DIR}/interface)

if(BL2)
    add_subdirectory(${TFM_SOURCE_DIR}/bl2
                     ${CMAKE_CURRENT_BINARY_DIR}/bl2)
endif()
if(BL1 AND PLATFORM_DEFAULT_BL1)
    add_subdirectory(${TFM_SOURCE_DIR}/bl1/bl1_2
                     ${CMAKE_CURRENT_BINARY_DIR}/bl1/bl1_2)
    add_subdirectory(${TFM_SOURCE_DIR}/bl1/bl1_1
                     ${CMAKE_CURRENT_BINARY_DIR}/bl1/bl1_1)
endif()

add_subdirectory(${TFM_SOURCE_DIR}/platform ${CMAKE_CURRENT_BINARY_DIR}/platform)

if(CRYPTO_HW_ACCELERATOR)
    add_subdirectory(${TFM_SOURCE_DIR}/platform/ext/accelerator
                     ${CMAKE_CURRENT_BINARY_DIR}/platform/ext/accelerator)
endif()

if(TFM_S_REG_TEST OR TFM_NS_REG_TEST OR TEST_BL2 OR TEST_BL1_1 OR TEST_BL1_2)
    # Set to ${TFM_TEST_REPO_PATH}/test by default
    add_subdirectory(${TFM_TEST_PATH} ${CMAKE_CURRENT_BINARY_DIR}/test)
endif()

############################### CODE SHARING ###################################
if (TFM_CODE_SHARING)
    target_link_shared_code(tfm_s
        bl2
    )

    # mbedtls is build outside of tree, so we have to use the _from_dependency
    # version of this function to attach the custom_command to the tfm_s target.
    # It's also picky about stripping the symbols, so we just make them weak
    # instead.
    target_weaken_symbols_from_dependency(tfm_s crypto_service_mbedcrypto
        mbedtls_asn1*
        mbedtls_mpi*
        mbedtls_platform*
        mbedtls_rsa*

        #This group is only relevant if BL2 image encryption is on
        mbedtls_md*

        #This group has two functions that cause runtime errors when shared, so the
        #error-free ones are listed piece by piece
        mbedtls_internal_sha256*
        mbedtls_sha256_free
        mbedtls_sha256_init
        mbedtls_sha256_finish
        mbedtls_sha256_starts

        #Symbols necessary to make sharing additional functions possible
        mbedtls_calloc*
        mbedtls_free*

        #Miscellaneous functions
        mbedtls_exit*
        memset_func*
    )

endif()

######################### PSA Arch test secure build ###########################

# Workaround for PSA Arch test
# In theory, PSA Arch test shall be separated into NS and S part as well. Only S part shall be built
# here.
# However non-secure and secure builds are mixed in PSA Arch test. It is too difficult to separate
# PSA Arch test build.
# Run the whole PSA Arch test build here but only perform the secure specific settings.
if(TEST_PSA_API AND NOT PSA_ARCH_TESTS_BINARY_PATH)
    include(${TFM_TEST_REPO_PATH}/lib/ext/psa_arch_tests/secure.cmake)
endif()

############################ Config Check ######################################

include(${TFM_SOURCE_DIR}/config/check_config.cmake)

################################ Install #######################################

include(${CMAKE_CURRENT_SOURCE_DIR}/install.cmake)
