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

# Set architecture and CPU. Cypress PSoC64 runs the NS code on its Cortex-M4
set(CMAKE_SYSTEM_PROCESSOR cortex-m4)
set(CMAKE_SYSTEM_ARCHITECTURE armv7-m)

add_definitions(-DCYB0644ABZI_S2D44)

# Reload compiler to generate options from the CPU and architecture
_compiler_reload()

# The NSPE _can_ use it's FPU since they are seperated under the multicore
# topology. The compiler is left to set it automatically from the cpu. Note that
# _compiler_reload resets the compile and link options to default so the
# previous definitions are removed.
add_compile_options(
    # $<$<C_COMPILER_ID:ARMClang>:-mfpu=VFPv4_D16>
    # $<$<C_COMPILER_ID:GNU>:-msoft-float>
)
add_link_options(
    # $<$<C_COMPILER_ID:ARMClang>:--fpu=VFPv4_D16>
)

