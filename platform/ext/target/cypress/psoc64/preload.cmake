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

# Set architecture and CPU. Cypress PSoC64 runs the S code on its Cortex-m0+
set(CMAKE_SYSTEM_PROCESSOR cortex-m0plus)
set(CMAKE_SYSTEM_ARCHITECTURE armv6-m)

add_definitions(-DCYB0644ABZI_S2D44)

# Reload compiler to generate options from the CPU and architecture
_compiler_reload()

# FPU support is currently disabled as a limitation of the SPE.
add_compile_options(
    $<$<C_COMPILER_ID:ARMClang>:-mfpu=none>
    $<$<C_COMPILER_ID:GNU>:-msoft-float>
    $<$<C_COMPILER_ID:IAR>:--fpu\;none>
)
add_link_options(
    $<$<C_COMPILER_ID:ARMClang>:--fpu=softvfp>
    $<$<C_COMPILER_ID:IAR>:--fpu\;none>
)
