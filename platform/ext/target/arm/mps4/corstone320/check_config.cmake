#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(${MPS4_COMMON_DIR}/check_config.cmake)
tfm_invalid_config(NOT ETHOSU_ARCH MATCHES "U85")
