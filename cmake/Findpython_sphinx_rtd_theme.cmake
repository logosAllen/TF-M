#-------------------------------------------------------------------------------
# Copyright (c) 2019-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "Findpython_sphinx_rtd_theme: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PYTHON_SPHINX_RTD_THEME)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import sphinx_rtd_theme; print(sphinx_rtd_theme.__file__);"
        RESULT_VARIABLE PYTHON_SPHINX_RTD_THEME_STATUS
		OUTPUT_VARIABLE PYTHON_SPHINX_RTD_THEME_PATH
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PYTHON_SPHINX_RTD_THEME_STATUS)
        set(PYTHON_SPHINX_RTD_THEME "${PYTHON_SPHINX_RTD_THEME_PATH}" CACHE STRING "Location of Python module sphinx_rtd_theme")
	endif()
endif()

find_package_handle_standard_args(python_sphinx_rtd_theme
	REQUIRED_VARS PYTHON_SPHINX_RTD_THEME
	FAIL_MESSAGE "Can not find Python module sphinx_rtd_theme")
