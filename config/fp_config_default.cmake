#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################### FP ########################################

set(TFM_FP_ARCH_DEFAULT                 "fpv5-sp-d16" CACHE STRING "FP architecture")

if (NOT DEFINED TFM_FP_ARCH)
    set (TFM_FP_ARCH ${TFM_FP_ARCH_DEFAULT})
endif()

if (TFM_SYSTEM_FP STREQUAL "1" OR TFM_SYSTEM_FP STREQUAL "2")
    set(TFM_LAZY_FP                     ON          CACHE BOOL      "Lazy stacking")
else()
    set(TFM_LAZY_FP                     OFF         CACHE BOOL      "Lazy stacking")
endif()

if (TFM_SYSTEM_FP_NS STREQUAL "1" OR TFM_SYSTEM_FP_NS STREQUAL "2")
    set(TFM_LAZY_FP_NS                  ON          CACHE BOOL      "Lazy stacking in Non-secure")
else()
    if (TFM_LAZY_FP)
        set(TFM_LAZY_FP_NS              ON          CACHE BOOL      "Lazy stacking in Non-secure")
    else()
        set(TFM_LAZY_FP_NS              OFF         CACHE BOOL      "Lazy stacking in Non-secure")
    endif()
endif()
