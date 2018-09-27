#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

#This script is used to copy .md files outside of the docs directory into
#docs. This is needed to make these files visibe to Sphinx.
#
#Usage:
#   cmake -DTFM_ROOT_DIR=<path to tf-m root> -P CopyDoc.cmake

#Check input parameter
if (NOT DEFINED TFM_ROOT_DIR)
	message(FATAL_ERROR "Variable TFM_ROOT_DIR is undefined. Please add -DTFM_ROOT_DIR= when calling this script.")
endif()

#List all *.md files.
file(GLOB_RECURSE _COPY_FILES
		LIST_DIRECTORIES false
		RELATIVE "${TFM_ROOT_DIR}"
		"${TFM_ROOT_DIR}/*.md")

#List all *.md files under docs
file(GLOB_RECURSE _EXCLUDE_FILES
		LIST_DIRECTORIES false
		RELATIVE "${TFM_ROOT_DIR}"
		"${TFM_ROOT_DIR}/docs/*.md")

#Subtract exluded files from copy files
list(REMOVE_ITEM _COPY_FILES ${_EXCLUDE_FILES})

#Copy files with directory tree.
foreach(_FILE ${_COPY_FILES})
	get_filename_component(_DIR ${_FILE} DIRECTORY)
	file(INSTALL ${_FILE} DESTINATION "${TFM_ROOT_DIR}/docs/tmp/${_DIR}")
endforeach()
