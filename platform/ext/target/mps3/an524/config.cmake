#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(REMAP_QSPI                          ON          CACHE BOOL      "Remap the QSPI addresses, used for platforms where the flash address varies depending on whether it is running on an FPGA or not" FORCE)

set(MCUBOOT_IMAGE_NUMBER                1           CACHE STRING "Whether to combine S and NS into either 1 image, or sign each separately" FORCE)
set(MCUBOOT_UPGRADE_STRATEGY            "DIRECT_XIP" CACHE STRING "Upgrade strategy for images [OVERWRITE_ONLY, SWAP, DIRECT_XIP, RAM_LOAD]" FORCE)

################################## Dependencies ################################

set(MBEDCRYPTO_BUILD_TYPE               minsizerel  CACHE STRING "Build type of Mbed Crypto library" FORCE)
