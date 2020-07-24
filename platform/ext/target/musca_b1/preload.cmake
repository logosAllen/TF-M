#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# preload.cmake is used to set things that related to the platform that are both
# immutable and global, which is to say they should apply to any kind of project
# that uses this plaform. In practise this is normally compiler definitions and
# variables related to hardware.

# Set architecture and CPU
set(CMAKE_SYSTEM_PROCESSOR cortex-m33)
set(CMAKE_SYSTEM_ARCHITECTURE armv8-m.main)

# Reload compiler to generate options from the CPU and architecture
_compiler_reload()

# FPU support is currently disabled as a limitation of the SPE.
add_compile_options(
    $<$<C_COMPILER_ID:ARMClang>:-mfpu=none>
    $<$<C_COMPILER_ID:GNU>:-msoft-float>
)
add_link_options(
    $<$<C_COMPILER_ID:ARMClang>:--fpu=softvfp>
)

# The MUSCA_S1 has a CryptoCell-312 as an accelerator.
set(CRYPTO_HW_ACCELERATOR_TYPE cc312)
