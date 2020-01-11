#-------------------------------------------------------------------------------
# Copyright (c) 2020, Cypress Semiconductor Corporation. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

#This file defines Cypress PSoC 6 post-build file processing.

function(platform_post_build TARGET)

# convert binary to intel hex format
  if (${COMPILER} STREQUAL "GNUARM")
    add_custom_command(TARGET ${TARGET}
                       POST_BUILD
                       COMMAND ${CMAKE_GNUARM_OBJCOPY}
                       ARGS -O ihex $<TARGET_FILE:${TARGET}>
                            $<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex)
  elseif(${COMPILER} STREQUAL "ARMCLANG")
    add_custom_command(TARGET ${TARGET}
                       POST_BUILD
                       COMMAND ${CMAKE_ARMCCLANG_FROMELF}
                       ARGS --i32 --output=$<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex
                            $<TARGET_FILE:${TARGET}>)
  else()
    message(FATAL_ERROR "Unsupported compiler ${COMPILER}")
  endif()
  # sign image
  find_program(CYPRESS_SIGNING_TOOL sign.py HINTS "${SECURITY_DIR_NAME}" )
  if (${TARGET} STREQUAL "tfm_s")
    add_custom_command(TARGET ${TARGET}
                       POST_BUILD
                       COMMAND ${CYPRESS_SIGNING_TOOL}
                       ARGS -s $<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex
                            -p ${SECURE_POLICY_FILE_NAME}
                            -d ${BOARD_NAME})
  elseif(${TARGET} STREQUAL "tfm_ns")
    add_custom_command(TARGET ${TARGET}
                       POST_BUILD
                       COMMAND ${CYPRESS_SIGNING_TOOL}
                       ARGS -n $<TARGET_FILE_DIR:${TARGET}>/${TARGET}.hex
                            -p ${SECURE_POLICY_FILE_NAME}
			    -d ${BOARD_NAME})
  else()
    message(FATAL_ERROR "Unsupported target: ${TARGET}")
  endif()
endfunction()

get_build_env_vars()

set( _OPTIONS_ARGS)                  #Option (on/off) arguments (e.g. IGNORE_CASE)
set( _ONE_VALUE_ARGS EXE_NAME)       #Single option arguments (e.g. PATH "./foo/bar")
set( _MULTI_VALUE_ARGS LINK_DEFINES) #List arguments (e.g. LANGUAGES C ASM CXX)
cmake_parse_arguments(_MY_PARAMS "${_OPTIONS_ARGS}" "${_ONE_VALUE_ARGS}" "${_MULTI_VALUE_ARGS}" ${BUILD_ENV_VARS})


if(DEFINED _MY_PARAMS_EXE_NAME AND COMMAND platform_post_build)
  if (${_MY_PARAMS_EXE_NAME} STREQUAL "tfm_s" OR ${_MY_PARAMS_EXE_NAME} STREQUAL "tfm_ns")
    platform_post_build(${_MY_PARAMS_EXE_NAME})
  endif()
endif()

