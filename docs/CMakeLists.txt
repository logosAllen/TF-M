#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)
find_package(Python3)

#This function will find the location of tools needed to build the
#documentation. These are:
#    - Mandatory:
#        - Sphinx 1.9.0 or higher
#        - PlantUML and it's dependencies
#        - Doxygen v1.8.0 or higher
#        - dot
#        - PlantUML and it's dependencies
#   - Optional
#        - LateX/PDFLateX
#
#Inputs:
#    none (some global variables might be used by FindXXX modules used. For
#         details please check the used modules.)
#
#Outputs:
#   SPHINX_NODOC           - Will disable sphinx targets if any of the
#                            required tools is missing.
#   DOXYGEN_NODOC          - Will disable sphinx targets if any of the
#                            required tools is missing.
#   LATEX_PDFLATEX_FOUND   - true if pdflatex executable found
#   SPHINX_EXECUTABLE      - path to sphinx-build
#   PLANTUML_JAR_PATH      - path to PlantUML
#   DOXYGEN_EXECUTABLE     - path to doxygen executable
#   DOXYGEN_DOT_EXECUTABLE - path to dot
#   PLANTUML_JAR_PATH      - path to PlantUML

#Examples
#   DocsFindTools()
#
function(DocsFindTools)
	#Find Sphinx
	find_package(Sphinx)

	#Find additional needed Sphinx dependencies.
	find_package(PythonModules COMPONENTS m2r sphinx-rtd-theme sphinxcontrib.plantuml)

	#Find plantUML
	find_package(PlantUML)

	#Find doxygen and dot.
	find_package(Doxygen 1.8.0)

	#Find plantUML
	find_package(PlantUML)

	#Find tools needed for PDF generation.
	find_package(LATEX COMPONENTS PDFLATEX)
	set (LATEX_PDFLATEX_FOUND "${LATEX_PDFLATEX_FOUND}" PARENT_SCOPE)

	if (SPHINX_FOUND AND PLANTUML_FOUND AND PY_M2R_FOUND
			AND PY_SPHINX-RTD-THEME_FOUND AND PY_SPHINXCONTRIB.PLANTUML)
		#Export executable locations to global scope.
		set(SPHINX_EXECUTABLE "${SPHINX_EXECUTABLE}" PARENT_SCOPE)
		set(PLANTUML_JAR_PATH "${PLANTUML_JAR_PATH}" PARENT_SCOPE)
		set(Java_JAVA_EXECUTABLE "${Java_JAVA_EXECUTABLE}" PARENT_SCOPE)
		set(SPHINX_NODOC False PARENT_SCOPE)
	else()
		message(WARNING "Some tools are missing for Sphinx document generation. Document generation target is not created.")
		set(SPHINX_NODOC True PARENT_SCOPE)
		return()
	endif()

	if (NOT DOXYGEN_DOT_FOUND)
		message(STATUS "Could NOT find Graphviz (missing:  DOXYGEN_DOT_EXECUTABLE).")
	elseif (DOXYGEN_FOUND AND DOXYGEN_DOT_FOUND AND PLANTUML_FOUND)
		#Export executable locations to global scope.
		set(DOXYGEN_EXECUTABLE "${DOXYGEN_EXECUTABLE}" PARENT_SCOPE)
		set(DOXYGEN_DOT_EXECUTABLE "${DOXYGEN_DOT_EXECUTABLE}" PARENT_SCOPE)
		set(PLANTUML_JAR_PATH "${PLANTUML_JAR_PATH}" PARENT_SCOPE)
		set(DOXYGEN_NODOC False PARENT_SCOPE)
	else()
		message(WARNING "Some tools are missing for document generation. Document generation target is not created.")
		set(DOXYGEN_NODOC True PARENT_SCOPE)
	endif()
endfunction()

#This function set's different hard-coded default or calculated, project specific
#parameters needed to build the documentation
#
#Inputs:
#    none (TF-M version and other defaults may be in the future be provided
#          as cmake variables)
#
#Outputs:
#   #TFM_VERSION:              - Short hard-coded TF-M Version
#   TFM_VERSION_FULL           - Verbose hard-coded TF-M Version
#   SPHINXCFG_OUTPUT_PATH      - Path for the output of sphinx-build
#   SPHINX_TMP_DOC_DIR         - Intermediate copy files path for sphinx
#   SPHINXCFG_CONFIGURED_FILE  - Configuration file fed into spinx-build
#   SPHINXCFG_TEMPLATE_FILE    - Location of template file which will be
#                                used to capture cmake variables.
#   SPHINXCFG_ENVIRONMENT_FILE - Output file to be configured by cmake using the
#                                SPHINXCFG_TEMPLATE_FILE template
#   _PDF_FILE                  - Temporary PDF file name
#   SPHINXCFG_PDF_FILE         - Output PDF file name for user guide
#   SPHINXCFG_COPY_FILES       - If set, enables file-copy operation in the
#                                by the documentation builder.
#   SPHINXCFG_RENDER_CONF      - If set the sphynx-build interface will
#                                render the doxygen/sphync configurations
#                                using the provided variables. If disabled
#                                cmake can generate those files by configure_file
#   DOXYCFG_DOXYGEN_CFG_DIR    - Location for Dogyxen configuration input file
#   DOXYCFG_OUTPUT_PATH        - Output path for reference manual
#   DOXYCFG_ECLIPSE_DOCID      - Document id for eclipse
#   DOXYCFG_PDF_FILE           - Output PDF file name for reference manual
#   DOXYCFG_DOXYGEN_BUILD      - If set doxygen build will be called by the
#                                sphynx building interface instead of cmake

#Examples
#   SetTfmDefaults()
#
function(SetTfmDefaults)
	#The Sphinx configuration file needs some project specific configuration.
	#Variables with SPHINXCFG_ prefix are setting values related to that.
	#This is where Sphinx output will be written

	#Version ID of TF-M.
	#TODO: this shall not be hard-coded here. We need a process to define the
	#version number of the document (and TF-M).
    set(TFM_VERSION "v1.0" PARENT_SCOPE)
    set(TFM_VERSION_FULL "Version 1.0" PARENT_SCOPE)

	set(SPHINXCFG_OUTPUT_PATH "${CMAKE_CURRENT_BINARY_DIR}/doc_sphinx")
	set(SPHINXCFG_OUTPUT_PATH "${SPHINXCFG_OUTPUT_PATH}" PARENT_SCOPE)

	set(SPHINX_TMP_DOC_DIR "${CMAKE_CURRENT_BINARY_DIR}/doc_sphinx_in" PARENT_SCOPE)
	set(SPHINXCFG_CONFIGURED_FILE "${CMAKE_SOURCE_DIR}/build_docs/conf.py" PARENT_SCOPE)
	set(SPHINXCFG_TEMPLATE_FILE "${CMAKE_SOURCE_DIR}/docs/conf.py.in" PARENT_SCOPE)
	set(SPHINXCFG_ENVIRONMENT_FILE "${CMAKE_SOURCE_DIR}/docs/tfm_env.py.in" PARENT_SCOPE)
	set(_PDF_FILE "${SPHINXCFG_OUTPUT_PATH}/latex/TF-M.pdf" PARENT_SCOPE)
	set(SPHINXCFG_PDF_FILE "tf-m_user_guide.pdf" PARENT_SCOPE)

	# Set the build-tool to copy over the files to ${SPHINX_TMP_DOC_DIR~
	set(SPHINXCFG_COPY_FILES True PARENT_SCOPE)
	# Set the config to render the conf.py. If needed to build it by cmake
	# set it to False
	set(SPHINXCFG_RENDER_CONF True PARENT_SCOPE)

	set(DOXYCFG_DOXYGEN_CFG_DIR ${CMAKE_SOURCE_DIR}/doxygen PARENT_SCOPE)
	set(DOXYCFG_OUTPUT_PATH ${SPHINXCFG_OUTPUT_PATH}/user_manual PARENT_SCOPE)
	set(DOXYCFG_ECLIPSE_DOCID "org.arm.tf-m-refman" PARENT_SCOPE)

	set(DOXYCFG_PDF_FILE "tf-m_reference_manual.pdf" PARENT_SCOPE)

	# TODO Reference example on how a doxygen build can be requested.
	# Currently the logic of BuildDoxygenDoc.cmake is still used for
	# compatibility purposes.
	set(DOXYCFG_DOXYGEN_BUILD False PARENT_SCOPE)
endfunction()

#Find the needed tools.
DocsFindTools()
SetTfmDefaults()

#If mandatory tools are missing, skip creating document generation targets.
#This means missing documentation tools is not a critical error, and building
#TF-M is still possible.
if (NOT SPHINX_NODOC)

	if (SPHINXCFG_RENDER_CONF)
		set(DOXYCFG_DOXYGEN_CFG_DIR ${CMAKE_SOURCE_DIR}/doxygen)
		set(DOXYCFG_OUTPUT_PATH ${SPHINXCFG_OUTPUT_PATH}/user_manual)
		set(DOXYCFG_ECLIPSE_DOCID "org.arm.tf-m-refman")
		file(MAKE_DIRECTORY ${SPHINXCFG_OUTPUT_PATH}/user_manual)
	endif()

    set(SPHINXCFG_TFM_VERSION "${TFM_VERSION}")
    set(SPHINXCFG_TFM_VERSION_FULL "${TFM_VERSION_FULL}")

	#This command does not generates the specified output file and thus it will
	#always be run. Any other command or target depending on the "run-allways"
	#output will be always executed too.
	add_custom_command(OUTPUT run-allways
		COMMAND "${CMAKE_COMMAND}" -E echo)

	file(REMOVE_RECURSE ${SPHINX_TMP_DOC_DIR})
	file(MAKE_DIRECTORY ${SPHINX_TMP_DOC_DIR})

	#Call configure file to fill out the message template.
	configure_file("${SPHINXCFG_ENVIRONMENT_FILE}" "${SPHINX_TMP_DOC_DIR}/tfm_env.py" @ONLY)

	file(COPY "${SPHINXCFG_CONFIGURED_FILE}" DESTINATION ${SPHINX_TMP_DOC_DIR})

	add_custom_target(create_sphinx_input
		SOURCES "${SPHINX_TMP_DOC_DIR}"
	)

	add_custom_command(OUTPUT "${SPHINXCFG_OUTPUT_PATH}/html"
		COMMAND "${SPHINX_EXECUTABLE}" -b html "${SPHINX_TMP_DOC_DIR}" "${SPHINXCFG_OUTPUT_PATH}/html"
		WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
		DEPENDS create_sphinx_input run-allways
		COMMENT "Running Sphinx to generate user guide (HTML)."
		VERBATIM
		)

	#Create build target to generate HTML documentation.
	add_custom_target(doc_userguide
		COMMENT "Generating User Guide with Sphinx..."
		#Copy document files from the top level dir to docs
		SOURCES "${SPHINXCFG_OUTPUT_PATH}/html"
		)

	#Add the HTML documentation to install content
	install(DIRECTORY ${SPHINXCFG_OUTPUT_PATH}/html DESTINATION ${CMAKE_BINARY_DIR}/doc/user_guide
		COMPONENT user_guide
		PATTERN .buildinfo EXCLUDE
		)

	if (DOXYCFG_DOXYGEN_BUILD)
		#If the build interface has built the reference manual, copy it over.
		install(DIRECTORY ${SPHINXCFG_OUTPUT_PATH}/user_manual DESTINATION "${CMAKE_BINARY_DIR}/doc/reference_manual"
		COMPONENT user_guide
		PATTERN .buildinfo EXCLUDE
		)
	endif()

	#If PDF documentation is being made.
	if (LATEX_PDFLATEX_FOUND)
		if (NOT CMAKE_GENERATOR MATCHES "Makefiles")
			message(WARNING "Generator is not make based. PDF document generation target is not created.")
		else()
			#This file shall not be included before cmake did finish finding the make tool and thus
			#setting CMAKE_MAKE_PROGRAM. Currently the search is triggered by the project() command.
			if(NOT CMAKE_MAKE_PROGRAM)
				message(FATAL_ERROR "CMAKE_MAKE_PROGRAM is not set. This file must be included after the project command is run.")
			endif()

			add_custom_command(OUTPUT "${SPHINXCFG_OUTPUT_PATH}/latex"
				COMMAND "${SPHINX_EXECUTABLE}" -b latex "${SPHINX_TMP_DOC_DIR}" "${SPHINXCFG_OUTPUT_PATH}/latex"
				WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
				DEPENDS create_sphinx_input
				COMMENT "Running Sphinx to generate user guide (LaTeX)."
				VERBATIM
				)

			add_custom_command(OUTPUT "${_PDF_FILE}"
				COMMAND "${CMAKE_MAKE_PROGRAM}" all-pdf
				WORKING_DIRECTORY ${SPHINXCFG_OUTPUT_PATH}/latex
				DEPENDS "${SPHINXCFG_OUTPUT_PATH}/latex"
				COMMENT "Generating PDF version of User Guide..."
				VERBATIM
				)

			#We do not use the add_custom_command trick here to get proper clean
			#command since the clean rules "added" above will remove the entire
			#doc directory, and thus clean the PDF output too.
			add_custom_target(doc_userguide_pdf
				COMMENT "Generating PDF version of TF-M User Guide..."
				SOURCES "${_PDF_FILE}"
				VERBATIM)

			#Add the pdf documentation to install content
			install(FILES "${_PDF_FILE}" DESTINATION "${CMAKE_BINARY_DIR}/doc/user_guide"
				RENAME "${SPHINXCFG_PDF_FILE}"
				COMPONENT user_guide)
		endif()
	else()
		message(WARNING "PDF generation tools are missing. PDF document generation target is not created.")
	endif()

	#Generate build target which installs the documentation.
	if (TARGET doc_userguide_pdf)
		add_custom_target(tfm_userguide
			DEPENDS doc_userguide doc_userguide_pdf
			COMMAND "${CMAKE_COMMAND}" -DCMAKE_INSTALL_COMPONENT=user_guide
			-P "${CMAKE_BINARY_DIR}/cmake_install.cmake")
	else()
		add_custom_target(tfm_userguide
			DEPENDS doc_userguide
			COMMAND "${CMAKE_COMMAND}" -DCMAKE_INSTALL_COMPONENT=user_guide
			-P "${CMAKE_BINARY_DIR}/cmake_install.cmake")
	endif()

endif()

#Only generate target if tools are present. Graciously exit if not
if (NOT DOXYGEN_NODOC)
	#The doxygen configuration file needs some project specific configuration.
	#Variables with DOXYCFG_ prefix are settings related to that.
	set(DOXYCFG_TEMPLATE_FILE ${CMAKE_SOURCE_DIR}/doxygen/Doxyfile.in)
	set(DOXYCFG_CONFIGURED_FILE ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)

	#This is where doxygen output will be written
	set(DOXYCFG_OUTPUT_PATH "${CMAKE_CURRENT_BINARY_DIR}/doc")

	#Eclipse help ID. The help files shall be installed under the plugin
	#directory into a directory with a name matching this ID.
	set(DOXYCFG_ECLIPSE_DOCID "org.arm.tf-m-refman")

	#Version ID of TF-M.
	set(DOXYCFG_TFM_VERSION "${TFM_VERSION}")

	#Using add_custom_command allows CMake to generate proper clean commands
	#for document generation.
	add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/doc"
			COMMAND "${DOXYGEN_EXECUTABLE}" "${DOXYCFG_CONFIGURED_FILE}"
			WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
			COMMENT "Running doxygen.")

	#Create build target to generate HTML documentation.
	add_custom_target(doc_refman
		WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
		COMMENT "Generating TF-M Reference Manual..."
		DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/doc"
		VERBATIM)

	#Add the HTML documentation to install content
	install(DIRECTORY ${DOXYCFG_OUTPUT_PATH}/html DESTINATION "${CMAKE_BINARY_DIR}/doc/reference_manual"
		COMPONENT refman EXCLUDE_FROM_ALL)

	#If PDF documentation is being made.
	if (LATEX_PDFLATEX_FOUND)
		if (NOT CMAKE_GENERATOR MATCHES "Makefiles")
			message(WARNING "Generator is not make based. PDF document generation target is not created.")
		else()
			#This file shall not be included before cmake did finish finding the make tool and thus
			#setting CMAKE_MAKE_PROGRAM. Currently the search is triggered by the project() command.
			if(NOT CMAKE_MAKE_PROGRAM)
				message(FATAL_ERROR "CMAKE_MAKE_PROGRAM is not set. This file must be included after the project command is run.")
			endif()

			#The add_custom_command is not used here to get proper clean
			#command since the clean rules "added" above will remove the entire
			#doc directory, and thus clean the PDF output too.
			add_custom_target(doc_refman_pdf
				COMMAND "${CMAKE_MAKE_PROGRAM}" pdf
				WORKING_DIRECTORY ${DOXYCFG_OUTPUT_PATH}/latex
				COMMENT "Generating PDF version of TF-M reference manual..."
				DEPENDS doc_refman
				VERBATIM)

			#Add the pdf documentation to install content
			install(FILES "${DOXYCFG_OUTPUT_PATH}/latex/refman.pdf" DESTINATION "${CMAKE_BINARY_DIR}/doc/reference_manual"
				RENAME "${DOXYCFG_PDF_FILE}"
				COMPONENT refman EXCLUDE_FROM_ALL)

			set(DOXYCFG_TFM_GENERATE_PDF $(DOXYCFG_TFM_VERSION))
		endif()
	else()
		message(WARNING "PDF generation tools are missing. PDF document generation target is not created.")
	endif()

	#Generate build target which installs the documentation.
	if (TARGET doc_refman_pdf)
		add_custom_target(tfm_ref_manual
			DEPENDS doc_refman doc_refman_pdf
			COMMAND "${CMAKE_COMMAND}" -DCMAKE_INSTALL_COMPONENT=refman
			-P "${CMAKE_BINARY_DIR}/cmake_install.cmake")
	else()
		add_custom_target(tfm_ref_manual
			DEPENDS doc_refman
			COMMAND "${CMAKE_COMMAND}" -DCMAKE_INSTALL_COMPONENT=refman
			-P "${CMAKE_BINARY_DIR}/cmake_install.cmake")
	endif()

	#Now instantiate a doxygen configuration file from the template.
	message(STATUS "Writing doxygen configuration...")
	configure_file(${DOXYCFG_TEMPLATE_FILE} ${DOXYCFG_CONFIGURED_FILE} @ONLY)
endif()
