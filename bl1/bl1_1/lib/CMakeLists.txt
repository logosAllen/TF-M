#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_library(bl1_1_lib INTERFACE)

target_sources(bl1_1_lib
    INTERFACE
        $<$<BOOL:${TFM_BL1_DEFAULT_PROVISIONING}>:${CMAKE_CURRENT_SOURCE_DIR}/provisioning.c>
)

target_link_libraries(bl1_1_lib
    INTERFACE
        bl1_1_shared_lib
        platform_bl1
)
