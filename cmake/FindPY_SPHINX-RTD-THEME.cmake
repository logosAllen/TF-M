#-------------------------------------------------------------------------------
# Copyright (c) 2019-2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "FindPY_SPHINX-RTD-THEME: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PY_SPHINX-RTD-THEME)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import PY_SPHINX-RTD-THEME; print(PY_SPHINX-RTD-THEME.__file__);"
		RESULT_VARIABLE PY_SPHINX-RTD-THEME_status
		OUTPUT_VARIABLE PY_SPHINX-RTD-THEME_path
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PY_SPHINX-RTD-THEME_status)
		set("PY_SPHINX-RTD-THEME" "${PY_SPHINX-RTD-THEME_path}" CACHE STRING
			"Location of Python module PY_SPHINX-RTD-THEME")
	endif()
endif()

find_package_handle_standard_args(PY_SPHINX-RTD-THEME
	FOUND_VAR PY_SPHINX-RTD-THEME_FOUND
	REQUIRED_VARS PY_SPHINX-RTD-THEME
	FAIL_MESSAGE "Can not find Python module PY_SPHINX-RTD-THEME")
