#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (CPPCHECK)
    find_program(CMAKE_CPPCHECK "cppcheck")
    set(CMAKE_C_CPPCHECK ${CMAKE_CPPCHECK}
                         "--library=${CMAKE_SOURCE_DIR}/cmake/cppcheck/arm-cortex-m.cfg"
                         "--suppressions-list=${CMAKE_SOURCE_DIR}/cmake/cppcheck/tfm-suppress-list.txt"
                         "--quiet"
                         "--enable=warning,style,performance,portability,unusedFunction,missingInclude"
    )
endif()
