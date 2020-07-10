#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
cmake_policy(SET CMP0079 NEW)

add_library(tfm_partition_its STATIC)

target_include_directories(tfm_partition_its
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/flash_fs>
)

target_sources(tfm_partition_its
    PRIVATE
        tfm_its_req_mngr.c
        tfm_internal_trusted_storage.c
        its_utils.c
        flash/its_flash.c
        flash/its_flash_nand.c
        flash/its_flash_nor.c
        flash/its_flash_ram.c
        flash/its_flash_info_internal.c
        flash/its_flash_info_external.c
        flash_fs/its_flash_fs.c
        flash_fs/its_flash_fs_dblock.c
        flash_fs/its_flash_fs_mblock.c
)

target_link_libraries(tfm_partition_its 
    PRIVATE
        tfm_secure_api
        platform_s
        psa_interface
        tfm_partition_ps
)

#TODO options
set(ITS_CREATE_FLASH_LAYOUT ON)
set(ITS_VALIDATE_METADATA_FROM_FLASH ON)

target_compile_definitions(tfm_partition_its
    PRIVATE
        $<$<BOOL:${ITS_CREATE_FLASH_LAYOUT}>:ITS_CREATE_FLASH_LAYOUT>
        $<$<BOOL:${ITS_VALIDATE_METADATA_FROM_FLASH}>:ITS_VALIDATE_METADATA_FROM_FLASH>
)

############################ Secure API ########################################

target_sources(tfm_secure_api
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/tfm_its_secure_api.c
)

# The veneers give warnings about not being properly declared so they get hidden
# to not overshadow _real_ warnings.
set_source_files_properties(tfm_its_secure_api.c
    PROPERTIES
        COMPILE_FLAGS -Wno-implicit-function-declaration
)

############################ Partition Defs ####################################

target_link_libraries(tfm_partitions
    INTERFACE
        tfm_partition_its
)

target_compile_definitions(tfm_partition_defs
    INTERFACE
        TFM_PARTITION_INTERNAL_TRUSTED_STORAGE
)

# # If either ITS or SST requires metadata to be validated, then compile the
# # validation code.
# if (ITS_VALIDATE_METADATA_FROM_FLASH OR SST_VALIDATE_METADATA_FROM_FLASH)
# 	target_compile_definitions(tfm_partition_its PRIVATE ITS_VALIDATE_METADATA_FROM_FLASH)
# endif()

# if (ITS_CREATE_FLASH_LAYOUT)
# 	target_compile_definitions(tfm_partition_its PRIVATE ITS_CREATE_FLASH_LAYOUT)
# endif()

# if (ITS_RAM_FS)
# 	target_compile_definitions(tfm_partition_its PRIVATE ITS_RAM_FS)
# endif()

# if (DEFINED ITS_BUF_SIZE)
# 	target_compile_definitions(tfm_partition_its PRIVATE ITS_BUF_SIZE=${ITS_BUF_SIZE})
# endif()

# # Also set SST definitions
# if (SST_ENCRYPTION)
# 	target_compile_definitions(tfm_partition_its PRIVATE SST_ENCRYPTION)
#     if (SST_ROLLBACK_PROTECTION)
# 		target_compile_definitions(tfm_partition_its PRIVATE SST_ROLLBACK_PROTECTION)
#     endif()
# endif()

# if (SST_CREATE_FLASH_LAYOUT)
#     target_compile_definitions(tfm_partition_its PRIVATE SST_CREATE_FLASH_LAYOUT)
# endif()

# if (SST_RAM_FS)
# 	target_compile_definitions(tfm_partition_its PRIVATE SST_RAM_FS)
# endif()
