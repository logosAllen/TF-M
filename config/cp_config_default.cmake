#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################### FP ########################################

if (NOT DEFINED CONFIG_TFM_FP_ARCH)
    set(CONFIG_TFM_FP_ARCH "")
    return()
endif()

if (CONFIG_TFM_FLOAT_ABI STREQUAL "hard")
    set(CONFIG_TFM_LAZY_STACKING         ON          CACHE BOOL      "Enable lazy stacking")
    set(CONFIG_TFM_ENABLE_CP10CP11       ON          CACHE BOOL      "Permit TrustZone NSPE access to coprocessors CP10-CP11")
endif()
