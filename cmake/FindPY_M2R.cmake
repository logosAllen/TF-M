#-------------------------------------------------------------------------------
# Copyright (c) 2019-2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "FindPY_M2R: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PY_M2R)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import PY_M2R; print(PY_M2R.__file__);"
		RESULT_VARIABLE PY_M2R_status
		OUTPUT_VARIABLE PY_M2R_path
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PY_M2R_status)
		set("PY_M2R" "${PY_M2R_path}" CACHE STRING
			"Location of Python module PY_M2R")
	endif()
endif()

find_package_handle_standard_args(PY_M2R
	FOUND_VAR PY_M2R_FOUND
	REQUIRED_VARS PY_M2R
	FAIL_MESSAGE "Can not find Python module PY_M2R")
