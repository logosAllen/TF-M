#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################### FP ########################################

set(TFM_FP_ARCH_DEFAULT                 "fpv5-sp-d16" CACHE STRING "FP architecture")

if (NOT DEFINED CONFIG_TFM_FP_ARCH)
    set(CONFIG_TFM_FP_ARCH ${TFM_FP_ARCH_DEFAULT})
endif()

set(BL2_COMPILER_FLAG -mfloat-abi=soft)

if (CONFIG_TFM_SPE_FP STREQUAL "1" OR CONFIG_TFM_SPE_FP STREQUAL "2")
    if (CONFIG_TFM_SPE_FP STREQUAL "2")
        if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
            set(COMPILER_CP_FLAG -mfloat-abi=hard -mfpu=${CONFIG_TFM_FP_ARCH})
            set(LINKER_CP_OPTION -mfloat-abi=hard -mfpu=${CONFIG_TFM_FP_ARCH})
        endif()
    elseif (CONFIG_TFM_SPE_FP STREQUAL "1")
        if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
            set(COMPILER_CP_FLAG -mfloat-abi=softfp -mfpu=${CONFIG_TFM_FP_ARCH})
            set(LINKER_CP_OPTION -mfloat-abi=softfp -mfpu=${CONFIG_TFM_FP_ARCH})
        endif()
    endif()

    set(CONFIG_TFM_LAZY_STACKING_SPE     ON          CACHE BOOL      "Enable lazy stacking from SPE")
else()
    if (CMAKE_C_COMPILER MATCHES ".-gcc$" OR CMAKE_C_COMPILER MATCHES ".-gcc.exe$")
        set(COMPILER_CP_FLAG -mfloat-abi=soft)
        set(LINKER_CP_OPTION -mfloat-abi=soft)
    endif()

    set(CONFIG_TFM_LAZY_STACKING_SPE     OFF         CACHE BOOL      "Disable lazy stacking from SPE")
endif()
