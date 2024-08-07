#-------------------------------------------------------------------------------
# Copyright (c) 2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(CC3XX_TARGET_NAME ${CC3XX_TARGET_PREFIX}cc3xx)
# The mutex type can be NONE and ZEPHYR now, but in the future it can be extended
set(CC3XX_MUTEX_TYPE "NONE" CACHE STRING "Enable mutex support for CC3XX driver")


add_subdirectory(low_level_driver)
add_subdirectory(psa_driver_api)
add_subdirectory(tests)
