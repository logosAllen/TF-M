#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)

if (USE_KCONFIG_TOOL)
    set(DOTCONFIG_FILE              ${CMAKE_BINARY_DIR}/.config)
    set(ROOT_KCONFIG                ${CMAKE_SOURCE_DIR}/Kconfig)

    # Call the tfm_kconfig.py
    find_package(Python3)

    execute_process(
        COMMAND
        ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/kconfig/tfm_kconfig.py
        -k ${ROOT_KCONFIG} -c ${DOTCONFIG_FILE} -d ${CMAKE_BINARY_DIR} -u gui
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        RESULT_VARIABLE ret
    )

    if(NOT ret EQUAL 0)
        message(FATAL_ERROR "Merging configurations failed!")
    endif()

    include(${CMAKE_BINARY_DIR}/tfm_config.cmake)
    set(TFM_CONFIG_FILE "${CMAKE_BINARY_DIR}/config_tfm.h" CACHE STRING "User defined header file for TF-M config")
endif()
