#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(TFM_PSA_API)
    if (NOT TFM_ENABLE_SLIH_TEST)
        # FLIH and SLIH testing can not be enabled at the same time
        set(TFM_ENABLE_FLIH_TEST      TRUE         CACHE BOOL      "Enable FLIH testing")
    endif()
endif()