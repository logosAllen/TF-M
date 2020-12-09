#-------------------------------------------------------------------------------
# Copyright (c) 2019-2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED PYTHON_EXECUTABLE)
    message(FATAL_ERROR "FindPY_SPHINXCONTRIB.PLANTUML: mandatory parameter PYTHON_EXECUTABLE is missing.")
endif()

if (NOT PY_SPHINXCONTRIB.PLANTUML)
	#Execute python and try to include the module.
	execute_process(
		COMMAND ${PYTHON_EXECUTABLE} -c "import PY_SPHINXCONTRIB.PLANTUML; print(PY_SPHINXCONTRIB.PLANTUML.__file__);"
		RESULT_VARIABLE PY_SPHINXCONTRIB.PLANTUML_status
		OUTPUT_VARIABLE PY_SPHINXCONTRIB.PLANTUML_path
		ERROR_QUIET
		OUTPUT_STRIP_TRAILING_WHITESPACE)
	#If suceeded
	if(NOT PY_SPHINXCONTRIB.PLANTUML_status)
		set("PY_SPHINXCONTRIB.PLANTUML" "${PY_SPHINXCONTRIB.PLANTUML_path}" CACHE STRING
			"Location of Python module PY_SPHINXCONTRIB.PLANTUML")
	endif()
endif()

find_package_handle_standard_args(PY_SPHINXCONTRIB.PLANTUML
	FOUND_VAR PY_SPHINXCONTRIB.PLANTUML_FOUND
	REQUIRED_VARS PY_SPHINXCONTRIB.PLANTUML
	FAIL_MESSAGE "Can not find Python module PY_SPHINXCONTRIB.PLANTUML")
