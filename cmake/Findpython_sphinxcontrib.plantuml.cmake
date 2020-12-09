#-------------------------------------------------------------------------------
# Copyright (c) 2019-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "Findpython_sphinxcontrib.plantuml: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PYTHON_SPHINXCONTRIB.PLANTUML)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import sphinxcontrib.plantuml; print(sphinxcontrib.plantuml.__file__);"
		RESULT_VARIABLE PYTHON_SPHINXCONTRIB.PLANTUML_STATUS
		OUTPUT_VARIABLE PYTHON_SPHINXCONTRIB.PLANTUML_PATH
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PYTHON_SPHINXCONTRIB.PLANTUML_STATUS)
		set(PYTHON_SPHINXCONTRIB.PLANTUML "${PYTHON_SPHINXCONTRIB.PLANTUML_PATH}" CACHE STRING "Location of Python module sphinxcontrib.plantuml")
	endif()
endif()

find_package_handle_standard_args(python_sphinxcontrib.plantuml
	REQUIRED_VARS PYTHON_SPHINXCONTRIB.PLANTUML
	FAIL_MESSAGE "Can not find Python module sphinxcontrib.plantuml")
