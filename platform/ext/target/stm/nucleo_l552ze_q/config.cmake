#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(PS_ROLLBACK_PROTECTION              OFF          CACHE BOOL     "Enable rollback protection for Protected Storage partition" FORCE)

if (TEST_S OR TEST_NS)
    set(MBEDCRYPTO_DEBUG_BUILD_TYPE     "MINSIZEREL" CACHE STRING "When CMAKE_BUILD_TYPE is DEBUG, mbedcrypto will instead be build with this build type. If builds overflow on DEBUG mode, set this to MINSIZEREL (you will lose mbedcrypto debug symbols)" FORCE)
endif()
