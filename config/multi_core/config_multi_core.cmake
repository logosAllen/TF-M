#------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#------------------------------------------------------------------------------

################## Override defaults for multiple core #########################

# Enable multiple outstanding PSA client calls feature by default
set(TFM_MULTI_CORE_MULTI_CLIENT_CALL    ON    CACHE BOOL    "Enable multiple PSA client calls feature" FORCE)
