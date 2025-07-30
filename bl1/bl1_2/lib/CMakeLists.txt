#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_library(bl1_2_lib STATIC)

target_include_directories(bl1_2_lib
    PUBLIC
        ./interface
)

target_sources(bl1_2_lib
    PRIVATE
        ./image.c
        $<$<BOOL:${RUNTIME_FLASH_ENCRYPTION}>:${CMAKE_CURRENT_SOURCE_DIR}/runtime_flash_encryption.c>
)

target_link_libraries(bl1_2_lib
    PUBLIC
        platform_common_interface
    PRIVATE
        platform_bl1_2
        bl1_1_shared_lib_interface
)
