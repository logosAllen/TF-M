#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# In the new split build this file defines a platform specific parameters
# like mcpu core, arch etc and to be included by NS toolchain file.
# A platform owner is free to configure toolchain here for building NS side.

set(CMAKE_SYSTEM_PROCESSOR cortex-m85)
set(TFM_SYSTEM_ARCHITECTURE armv8.1-m.main)

if (${CMAKE_C_COMPILER_ID} STREQUAL GNU)

    add_compile_options(-march=armv8.1-m.main)
    add_link_options(-march=armv8.1-m.main)

elseif (${CMAKE_C_COMPILER_ID} STREQUAL ARMClang)

    add_compile_options(-mcpu=cortex-m85+nodsp)
    add_link_options(--cpu=cortex-m85+nodsp)

elseif (${CMAKE_C_COMPILER_ID} STREQUAL IAR)

    add_compile_options(--cpu cortex-m85)
    add_link_options(--cpu=cortex-m85+nodsp)

endif()

