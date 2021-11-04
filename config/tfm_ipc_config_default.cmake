#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

############################ Partitions ########################################

set(TFM_PSA_API          ON          CACHE BOOL      "Use PSA API instead of secure library model")
if (CONFIG_TFM_ENABLE_MM_IOVEC)
    set(TFM_ENABLE_MM_IOVEC     "1")
else()
    set(TFM_ENABLE_MM_IOVEC     "0")
endif()