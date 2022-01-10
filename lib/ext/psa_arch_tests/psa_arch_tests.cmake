#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT PSA_INCLUDE_PATHS)
    message(FATAL_ERROR "PSA_INCLUDE_PATHS shall be set before starting this build")
endif()

if(NOT SUITE)
    set(SUITE ${TEST_PSA_API})
endif()

if (NOT DEFINED PSA_API_TEST_TARGET)
    string(REGEX REPLACE ".*/" "" PSA_API_TEST_TARGET ${TFM_PLATFORM})
endif()

if(NOT TARGET)
    if (NOT "${TEST_PSA_API}" STREQUAL "IPC")
        set(TARGET tgt_dev_apis_tfm_${PSA_API_TEST_TARGET})
    else()
        set(TARGET tgt_ff_tfm_${PSA_API_TEST_TARGET})
    endif()
endif()

if(NOT SP_HEAP_MEM_SUPP)
    set(SP_HEAP_MEM_SUPP 0)
endif()

if(NOT PLATFORM_PSA_ISOLATION_LEVEL)
    set(PLATFORM_PSA_ISOLATION_LEVEL ${TFM_ISOLATION_LEVEL})
endif()

if (NOT TOOLCHAIN)
    if (${CMAKE_C_COMPILER_ID} STREQUAL GNU)
        set(TOOLCHAIN GNUARM)
    elseif (${CMAKE_C_COMPILER_ID} STREQUAL ARMClang)
        set(TOOLCHAIN ARMCLANG)
    endif()
endif()

if (NOT CPU_ARCH)
    if (${TFM_SYSTEM_ARCHITECTURE} STREQUAL armv8-m.main)
        set(CPU_ARCH armv8m_ml)
    elseif (${TFM_SYSTEM_ARCHITECTURE} STREQUAL armv8-m.base)
        set(CPU_ARCH armv8m_bl)
    elseif (${TFM_SYSTEM_ARCHITECTURE} STREQUAL armv7-m)
        set(CPU_ARCH armv7m)
    endif()
endif()

add_subdirectory(${PSA_ARCH_TESTS_PATH}/api-tests ${CMAKE_CURRENT_BINARY_DIR}/psa_api_tests)
