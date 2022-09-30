#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Diverse modules share some external dependencies. For example
# - tf-m-tests. shared by TF-M SPE and NSPE
# - PSA Arch tests. shared by TF-M SPE and NSPE
# - Mbed TLS. shared by bootloader and TF-M SPE so far

# In theory, each individual module can independently download all the external dependencies.
# However, those shared external dependency repos can be downloaded multiple times and duplicated
# local source code folders can exist.

# There are several options to workaround the multiple shared repo downloads.
# A "centralized" workaround downloads all the shared dependency repos in the root CMakeLists.txt
# and then those repo paths are passed to each module via ExternalProject_Add().
# However, this approach requires
# - Build system developers shall explicitly specify all the shared repos
# - Platform developers shall maintain a platform specific list of repos required
# - SP developers may have to add their repo to root configs and build.
# It can be heavyweight for root configurations to handle all the downloads, including platform
# specific ones.

# A "distributed" approach is more preferred and implemented instead.
# The root build project creats a SHARED_REPO_PATH_FILE file to record those shared repo paths.
# If a repo is expected to be shared by multiple ExternalProject_Add() builds, this repo download
# can call add_shared_repo_path() to append the local repo path into SHARED_REPO_PATH_FILE.
# Each ExternalProject_Add() will receive this SHARED_REPO_PATH_FILE updated by all the previous
# module builds.

function(add_shared_repo_path repo_path)

    if(NOT IS_DIRECTORY "${${repo_path}}" OR NOT EXISTS "${${repo_path}}")
        message(FATAL_ERROR "${repo_path}:\"${${repo_path}}\" is invalid or doesn't exist")
        return()
    endif()

    if(NOT EXISTS ${SHARED_REPO_PATH_FILE})
        message(FATAL_ERROR "SHARED_REPO_PATH_FILE:\"${SHARED_REPO_PATH_FILE}\" doesn't exist")
        return()
    endif()

    get_property(path_docstring CACHE ${repo_path} PROPERTY HELPSTRING)
    set(set_string "set(${repo_path} \"${${repo_path}}\" CACHE FILEPATH \"${path_docstring}\" FORCE)\r\n")
    file(APPEND ${SHARED_REPO_PATH_FILE} "${set_string}")
endfunction()
