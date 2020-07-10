#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)

#required_option([TFM_PARTITION_AUDIT_LOG, TFM_PARTITION_PLATFORM])





#Involve all IPC related sources in ipc's CMakeLists.inc, and switch core between IPC and Library.

#Create an object library to avoid compiling all source files twice, when two executables
#with different memory map need to be linked(BL2 non-swapping)

add_library(tfm_spm STATIC)
add_library(tfm_boot_status INTERFACE)

set(TFM_PARTITION_PLATFORM ON CACHE BOOL "Enable the TF-M Platform partition")

target_include_directories(tfm_spm
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/arch/include>
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/model_ipc/include>
    PRIVATE
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/model_ipc>
        $<$<NOT:$<BOOL:${TFM_PSA_API}>>:${CMAKE_CURRENT_SOURCE_DIR}/model_func>
        # TODO the IRQs are generated as paths from the root. This isn't ideal
        # and should maybe be changed
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../..>
)

target_sources(tfm_spm
    PRIVATE
        arch/tfm_arch.c
        init/tfm_boot_data.c
        init/tfm_core.c
        runtime/spm_api.c
        runtime/tfm_core_mem_check.c
        runtime/tfm_core_utils.c
        runtime/tfm_secure_api.c
        runtime/tfm_spm_services.c
        runtime/tfm_utils.c
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/spm_ipc.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/spm_psa_client_call.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_core_svcalls_ipc.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_message_queue.c>
        # $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_multi_core.c>
        # $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_multi_core_mem_check.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_nspm_ipc.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_pools.c>
        # $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_rpc.c>
        # $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_spe_mailbox.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_thread.c>
        $<$<BOOL:${TFM_PSA_API}>:model_ipc/tfm_wait.c>
        $<$<NOT:$<BOOL:${TFM_PSA_API}>>:model_func/spm_func.c>
        $<$<NOT:$<BOOL:${TFM_PSA_API}>>:model_func/tfm_core_svcalls_func.c>
        $<$<NOT:$<BOOL:${TFM_PSA_API}>>:model_func/tfm_nspm_func.c>
        $<$<NOT:$<BOOL:${TFM_PSA_API}>>:model_func/tfm_veneers.c>
        #TODO add other arches
        $<$<STREQUAL:${CMAKE_SYSTEM_ARCHITECTURE},armv8-m.base>:arch/tfm_arch_v8m_base.c>
        $<$<STREQUAL:${CMAKE_SYSTEM_ARCHITECTURE},armv8-m.main>:arch/tfm_arch_v8m_main.c>
)

target_link_libraries(tfm_spm
    PRIVATE
        psa_interface
        platform_s
        tfm_boot_status
        tfm_secure_api
        tfm_partitions
)

target_compile_definitions(tfm_spm
    PRIVATE
        $<$<CONFIG:Debug>:TFM_CORE_DEBUG>
)

add_dependencies(tfm_spm
    tfm_generated_files
)

# With constant optimizations on tfm_nspc_func emits a symbol that the linker
# doesn't like. It's unclear why this is, so I'll put a TODO here, but for the
# moment this fixes it with mimimal impact.
set_source_files_properties(tfm_nspm_func.c
    PROPERTIES
        COMPILE_FLAGS -fno-ipa-cp
)

# The veneers give warnings about not being properly declared so they get hidden
# to not overshadow _real_ warnings.
set_source_files_properties(tfm_secure_api.c
    PROPERTIES
        COMPILE_FLAGS -Wno-implicit-function-declaration
)

############################ Boot Status #######################################

target_include_directories(tfm_boot_status
    INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

############################ Secure API ########################################

target_include_directories(tfm_secure_api
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/model_ipc/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/arch/include>
)

############################# Secure veneers ###################################

# If this is added to the spm, it is discarded as it is not used. Since the spm
# is a static library it can't generate veneers under all compilers so instead
# this single file is added to the tfm_s target.
target_sources(tfm_s
    PRIVATE
    $<$<BOOL:${TFM_PSA_API}>:${CMAKE_CURRENT_SOURCE_DIR}/model_ipc/tfm_psa_api_veneers.c>
)
