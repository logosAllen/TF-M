#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(MCUBOOT_UPGRADE_STRATEGY            "RAM_LOADING" CACHE STRING   "" FORCE)

set(PLATFORM_DUMMY_BOOT_HAL             FALSE        CACHE BOOL      "Use dummy boot hal implementation. Should not be used in production." FORCE)
