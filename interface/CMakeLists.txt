#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
cmake_policy(SET CMP0076 NEW)
cmake_policy(SET CMP0079 NEW)

###################### PSA interface (header only) #############################

add_library(psa_interface INTERFACE)

target_include_directories(psa_interface
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/include/os_wrapper
)

# PSA interface files are generated from a template
add_dependencies(psa_interface
    tfm_generated_files
)

target_link_libraries(psa_interface
    INTERFACE
        tfm_partition_defs
)

#TODO options
if(TFM_PSA_API)
    set(TFM_NS_CLIENT_IDENTIFICATION OFF)
else()
    set(TFM_NS_CLIENT_IDENTIFICATION ON)
    set(CONFIG_TFM_ENABLE_CTX_MGMT ON)
endif()

target_compile_definitions(psa_interface
    INTERFACE
        $<$<BOOL:${TFM_PSA_API}>:TFM_PSA_API>
        $<$<BOOL:${TFM_NS_CLIENT_IDENTIFICATION}>:TFM_NS_CLIENT_IDENTIFICATION>
        $<$<BOOL:${CONFIG_TFM_ENABLE_CTX_MGMT}>:CONFIG_TFM_ENABLE_CTX_MGMT>
        $<$<BOOL:${TFM_ISOLATION_LVL}>:TFM_LVL=${TFM_ISOLATION_LVL}>
        $<$<VERSION_GREATER:${TFM_ISOLATION_LVL},1>:CONFIG_TFM_ENABLE_MEMORY_PROTECT>
        $<$<BOOL:${TFM_MULTI_CORE_TOPOLOGY}>:TFM_MULTI_CORE_TOPOLOGY>
)

###################### PSA printf api (S+NS lib) ###############################

add_library(psa_printf_api INTERFACE)

target_sources(psa_printf_api
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/log/tfm_log_raw.c
)

target_include_directories(psa_printf_api
    INTERFACE
        ./include
)

###################### PSA api (S lib) #########################################

add_library(psa_api_s INTERFACE)

target_sources(psa_api_s
    INTERFACE
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/src/psa/psa_client.c>
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/src/psa/psa_service.c>
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/src/psa/psa_lifecycle.c>
)

###################### PSA api (NS lib) ########################################

# For multicore code, the NS side may need different compile definitions.
# Because of this the target must be declared in `app/CMakeLists.txt`
if (NOT TFM_MULTI_CORE_TOPOLOGY)
    add_library(psa_api_ns STATIC)
endif()

target_sources(psa_api_ns
    PRIVATE
        $<$<BOOL:${TFM_NS_CLIENT_IDENTIFICATION}>:src/tfm_nspm_svc_handler.c>
        $<$<BOOL:${TFM_NS_CLIENT_IDENTIFICATION}>:src/tfm_nspm_api.c>
)

if (${TFM_PSA_API})
    target_sources(psa_api_ns PRIVATE
        src/tfm_platform_ipc_api.c
        src/tfm_ps_ipc_api.c
        src/tfm_its_ipc_api.c
        src/tfm_crypto_ipc_api.c
        src/tfm_initial_attestation_ipc_api.c
    )

    if (TFM_MULTI_CORE_TOPOLOGY)
        target_sources(psa_api_ns PRIVATE
            src/tfm_ns_mailbox.c
            src/tfm_multi_core_api.c
            src/tfm_multi_core_psa_ns_api.c
        )
    else()
        target_sources(psa_api_ns PRIVATE
           src/tfm_ns_interface.c
           src/tfm_psa_ns_api.c
        )
    endif()
else()
    target_sources(psa_api_ns PRIVATE
        src/tfm_platform_func_api.c
        src/tfm_audit_func_api.c
        src/tfm_ps_func_api.c
        src/tfm_its_func_api.c
        src/tfm_crypto_func_api.c
        src/tfm_initial_attestation_func_api.c
        src/tfm_psa_ns_api.c
    )
    if (NOT DEFINED TFM_MULTI_CORE_TOPOLOGY OR NOT TFM_MULTI_CORE_TOPOLOGY)
        target_sources(psa_api_ns PRIVATE
           src/tfm_ns_interface.c
        )
    endif()

endif()

target_link_libraries(psa_api_ns
    PUBLIC
        psa_interface
    PRIVATE
        platform_ns
        CMSIS_5_tfm_ns
)
