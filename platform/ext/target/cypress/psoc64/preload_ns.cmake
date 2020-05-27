#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
# Copyright (c) 2021 Cypress Semiconductor Corp. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# preload.cmake is used to set things that related to the platform that are both
# immutable and global, which is to say they should apply to any kind of project
# that uses this plaform. In practise this is normally compiler definitions and
# variables related to hardware.

# Set architecture and CPU. Cypress PSoC64 runs the NS code on its Cortex-M4
set(TFM_SYSTEM_PROCESSOR cortex-m4)
set(TFM_SYSTEM_ARCHITECTURE armv7-m)

add_definitions(-DCYB0644ABZI_S2D44)

# Note: definition for linker script is defined in tfm_ns_scatter
if(TEST_PSA_API)
    add_definitions(-DPSA_API_TEST_ENABLED)
endif()

