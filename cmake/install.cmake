#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Generate correct filename
string(TOUPPER ${TFM_PLATFORM} TFM_PLATFORM_UPPERCASE)
string(REGEX REPLACE "-" "_" TFM_PLATFORM_UPPERCASE_UNDERSCORE ${TFM_PLATFORM_UPPERCASE})

install(DIRECTORY ${CMAKE_BINARY_DIR}/bin/
        DESTINATION ${TFM_INSTALL_PATH}/outputs/${TFM_PLATFORM_UPPERCASE_UNDERSCORE}
)

set(PSA_API_INC_DIR ${CMAKE_SOURCE_DIR}/interface/include)
set(PSA_API_SRC_DIR ${CMAKE_SOURCE_DIR}/interface/src)

set(INSTALL_PSA_API_INC_DIR    ${TFM_INSTALL_PATH}/interface/include)
set(INSTALL_PSA_API_SRC_DIR    ${TFM_INSTALL_PATH}/interface/src)
set(INSTALL_PSA_API_LIB_DIR    ${TFM_INSTALL_PATH}/interface/lib)

# export NS static lib
install(TARGETS psa_api_ns
        ARCHIVE
        DESTINATION ${TFM_INSTALL_PATH}/interface
)

# export veneer lib
if (NOT TFM_MULTI_CORE_TOPOLOGY)
    install(FILES       ${CMAKE_BINARY_DIR}/secure_fw/s_veneers.o
            DESTINATION ${INSTALL_PSA_API_LIB_DIR})
endif()

####################### export headers #########################################

install(FILES       ${PSA_API_INC_DIR}/psa/client.h
                    ${PSA_API_INC_DIR}/psa/error.h
        DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa)

install(FILES       ${PSA_API_INC_DIR}/os_wrapper/common.h
                    ${PSA_API_INC_DIR}/os_wrapper/mutex.h
        DESTINATION ${INSTALL_PSA_API_INC_DIR}/os_wrapper)

install(FILES       ${CMAKE_BINARY_DIR}/generated/interface/include/psa_manifest/sid.h
        DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa_manifest)

install(FILES       ${PSA_API_INC_DIR}/tfm_api.h
                    ${PSA_API_INC_DIR}/tfm_ns_interface.h
                    ${PSA_API_INC_DIR}/tfm_ns_svc.h
        DESTINATION ${INSTALL_PSA_API_INC_DIR})

install(FILES       ${PSA_API_INC_DIR}/ext/tz_context.h
        DESTINATION ${INSTALL_PSA_API_INC_DIR}/ext)

if (TFM_MULTI_CORE_TOPOLOGY)
    install(FILES       ${PSA_API_INC_DIR}/tfm_multi_core_api.h
                        ${PSA_API_INC_DIR}/tfm_ns_mailbox.h
                        ${PSA_API_INC_DIR}/tfm_mailbox.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR})
else()
    install(FILES       ${CMAKE_BINARY_DIR}/generated/interface/include/tfm_veneers.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR}/tfm/veneers)
endif()

if (TFM_NS_CLIENT_IDENTIFICATION)
    install(FILES       ${PSA_API_INC_DIR}/tfm_nspm_api.h
                        ${PSA_API_INC_DIR}/tfm_nspm_svc_handler.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR})
endif()

if (TFM_PARTITION_PROTECTED_STORAGE)
    install(FILES       ${PSA_API_INC_DIR}/psa/protected_storage.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa)
endif()

if (TFM_PARTITION_INTERNAL_TRUSTED_STORAGE)
    install(FILES       ${PSA_API_INC_DIR}/psa/internal_trusted_storage.h
                        ${PSA_API_INC_DIR}/psa/storage_common.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa)
endif()

if (TFM_PARTITION_CRYPTO)
    install(FILES       ${PSA_API_INC_DIR}/psa/crypto_extra.h
                        ${PSA_API_INC_DIR}/psa/crypto_compat.h
                        ${PSA_API_INC_DIR}/psa/crypto.h
                        ${PSA_API_INC_DIR}/psa/crypto_client_struct.h
                        ${PSA_API_INC_DIR}/psa/crypto_sizes.h
                        ${PSA_API_INC_DIR}/psa/crypto_struct.h
                        ${PSA_API_INC_DIR}/psa/crypto_types.h
                        ${PSA_API_INC_DIR}/psa/crypto_values.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa)
    install(FILES       ${PSA_API_INC_DIR}/tfm_crypto_defs.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR})
endif()

if (TFM_PARTITION_INITIAL_ATTESTATION)
    install(FILES       ${PSA_API_INC_DIR}/psa/initial_attestation.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR}/psa)
endif()

if(TFM_PARTITION_AUDIT_LOG)
    install(FILES       ${PSA_API_INC_DIR}/psa_audit_api.h
                        ${PSA_API_INC_DIR}/psa_audit_defs.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR})
endif()

if(TFM_PARTITION_PLATFORM)
    install(FILES       ${PSA_API_INC_DIR}/tfm_platform_api.h
            DESTINATION ${INSTALL_PSA_API_INC_DIR})
endif()

####################### export sources #########################################

if (TFM_MULTI_CORE_TOPOLOGY)
    install(FILES       ${PSA_API_SRC_DIR}/tfm_ns_mailbox.c
                        ${PSA_API_SRC_DIR}/tfm_multi_core_api.c
                        ${PSA_API_SRC_DIR}/tfm_multi_core_psa_ns_api.c
            DESTINATION ${INSTALL_PSA_API_SRC_DIR})
else()
    install(FILES       ${PSA_API_SRC_DIR}/tfm_ns_interface.c
            DESTINATION ${INSTALL_PSA_API_SRC_DIR})

    if(TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_psa_ns_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()

if (TFM_NS_CLIENT_IDENTIFICATION)
    install(FILES       ${PSA_API_SRC_DIR}/tfm_nspm_api.c
                        ${PSA_API_SRC_DIR}/tfm_nspm_svc_handler.c
            DESTINATION ${INSTALL_PSA_API_SRC_DIR})
endif()

if (TFM_PARTITION_PROTECTED_STORAGE)
    if (TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_ps_ipc_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    else()
        install(FILES       ${PSA_API_SRC_DIR}/tfm_ps_func_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()

if (TFM_PARTITION_INTERNAL_TRUSTED_STORAGE)
    if (TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_its_ipc_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    else()
        install(FILES       ${PSA_API_SRC_DIR}/tfm_its_func_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()

if (TFM_PARTITION_CRYPTO)
    if (TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_crypto_ipc_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    else()
        install(FILES       ${PSA_API_SRC_DIR}/tfm_crypto_func_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()

if (TFM_PARTITION_INITIAL_ATTESTATION)
    if (TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_initial_attestation_ipc_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    else()
        install(FILES       ${PSA_API_SRC_DIR}/tfm_initial_attestation_func_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()

if(TFM_PARTITION_AUDIT_LOG)
    install(FILES       ${PSA_API_SRC_DIR}/tfm_audit_func_api.c
            DESTINATION ${INSTALL_PSA_API_SRC_DIR})
endif()

if(TFM_PARTITION_PLATFORM)
    if(TFM_PSA_API)
        install(FILES       ${PSA_API_SRC_DIR}/tfm_platform_ipc_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    else()
        install(FILES       ${PSA_API_SRC_DIR}/tfm_platform_func_api.c
                DESTINATION ${INSTALL_PSA_API_SRC_DIR})
    endif()
endif()


##################### Export image signing information #########################

set(INSTALL_IMAGE_SIGINING_DIR ${TFM_INSTALL_PATH}/image_signing)

if(BL2)
    install(DIRECTORY bl2/ext/mcuboot/scripts
            DESTINATION ${INSTALL_IMAGE_SIGINING_DIR})

    if (MCUBOOT_ENC_IMAGES)
        install(FILES ${MCUBOOT_KEY_ENC}
                DESTINATION ${INSTALL_IMAGE_SIGINING_DIR}/keys)
    endif()

    install(FILES $<TARGET_OBJECTS:signing_layout_s>
            DESTINATION ${INSTALL_IMAGE_SIGINING_DIR}/layout_files)

    if(MCUBOOT_IMAGE_NUMBER GREATER 1)
        install(FILES $<TARGET_OBJECTS:signing_layout_ns>
                DESTINATION ${INSTALL_IMAGE_SIGINING_DIR}/layout_files)

        install(FILES ${MCUBOOT_KEY_NS}
                DESTINATION ${INSTALL_IMAGE_SIGINING_DIR}/keys)
    else()
        install(FILES ${MCUBOOT_KEY_S}
                DESTINATION ${INSTALL_IMAGE_SIGINING_DIR}/keys)
    endif()
endif()
