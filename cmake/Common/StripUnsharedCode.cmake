#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# A CMake script to strip that part of an executable which is not meant to be
# shared among distinct binaries (code reuse). Only used by GNUARM tool chain.
#
#INPUT parameters:
#  TOOL                 - Tool to use from the compiler tool chain to remove the unshared code.
#  FLAG                 - Flag to provide the stripping tool to mark code to be preserved.
#  EXECUTABLE_TO_STRIP  - A copy of the original executable, which contains the sharable code.
#                         From this copy of the executable the unshared code and symbols
#                         are removed.
#
#OUTPUTS produced by this script:
#  - EXECUTABLE_TO_STRIP  - Output file (stripped) has the same name as input file.

#Want to strip all unwanted symbols in one go, so concatenate those which must be kept
file(STRINGS ${CMAKE_CURRENT_BINARY_DIR}/shared_symbols_name.txt SHARED_SYMBOL_NAME)
foreach(_SYMBOL IN LISTS SHARED_SYMBOL_NAME)
	list(APPEND ARGUMENT "${FLAG}${_SYMBOL}")
endforeach()

execute_process(COMMAND ${TOOL} ${ARGUMENT} ${EXECUTABLE_TO_STRIP}
				TIMEOUT 120
				OUTPUT_VARIABLE _RES
				ERROR_VARIABLE  _RES
				RESULT_VARIABLE _STATUS_CODE
				OUTPUT_STRIP_TRAILING_WHITESPACE)

if (_STATUS_CODE GREATER 0)
	message(FATAL_ERROR "ERROR: Failed to execute ${TOOL} ${_RES}")
endif()
