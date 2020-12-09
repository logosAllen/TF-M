#-------------------------------------------------------------------------------
# Copyright (c) 2019-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "Findpython_m2r: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PYTHON_M2R)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import m2r; print(m2r.__file__);"
		RESULT_VARIABLE PYTHON_M2R_STATUS
		OUTPUT_VARIABLE PYTHON_M2R_PATH
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PYTHON_M2R_STATUS)
		set(PYTHON_M2R "${PYTHON_M2R_PATH}" CACHE STRING "Location of Python module m2r")
	endif()
endif()

find_package_handle_standard_args(python_m2r
	REQUIRED_VARS PYTHON_M2R
	FAIL_MESSAGE "Can not find Python module m2r")
