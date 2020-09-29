#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (CPPCHECK)
    find_program(CMAKE_CPPCHECK "cppcheck")
    set(CMAKE_C_CPPCHECK ${CMAKE_CPPCHECK}
                         "--quiet"
                         "--enable=warning,style,performance,portability,unusedFunction,missingInclude"
                         "--suppressions-list=${CMAKE_SOURCE_DIR}/tools/cppcheck/tfm-suppress-list.txt"
                         "--library=${CMAKE_SOURCE_DIR}/tools/cppcheck/arm-cortex-m.cfg"
    )
endif()
