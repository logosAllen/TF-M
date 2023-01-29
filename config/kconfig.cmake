#-------------------------------------------------------------------------------
# Copyright (c) 2022-2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Load multiple config files and merge into one, generates CMake config file and config header file.
# The first loaded configs would be overridden by later ones. That's how the "merge" works.
# Check CONFIG_FILE_LIST for the loading order.
# Configurations not set by any of the config files would be set to the default values in Kconfig
# files with dependencies respected.
# If a ".config" already exists in the output folder, then the CONFIG_FILE_LIST is ignored.
# For more details, check the kconfig_system.rst.

set(KCONFIG_OUTPUT_DIR  ${CMAKE_BINARY_DIR}/kconfig)

set(DOTCONFIG_FILE      ${KCONFIG_OUTPUT_DIR}/.config)
set(ROOT_KCONFIG        ${CMAKE_SOURCE_DIR}/Kconfig)
set(PLATFORM_KCONFIG    ${TARGET_PLATFORM_PATH}/Kconfig)
set(PLATFORM_DEFCONFIG  ${TARGET_PLATFORM_PATH}/defconfig)

# This function parses the input ${cmake_file} to get normal CMake variables and their values in the
# format of set(_VAR_ _VALUE_).
# And append the variable-value pair in Kconfig file format into the ${out_var}
function(convert_normal_cmake_config_to_kconfig cmake_file out_var)
    # Operate on a local var and write back to the out_var later
    set(local_var ${${out_var}})

    file(STRINGS ${cmake_file} LINES)
    foreach(LINE ${LINES})
        # Search for strings match set(_VAR_ _VALUE_)
        string(REGEX MATCH "^set[ \t\r\n]*\\(([A-Za-z0-9_]*)[ \t\r\n]*([^ \t\r\n]*)\\)"
               OUT_STRING ${LINE})
        if(NOT OUT_STRING OR NOT CMAKE_MATCH_COUNT EQUAL 2)
            continue()
        endif()

        set(CONFIG_OPTION ${CMAKE_MATCH_1})
        set(CONFIG_VAL    ${CMAKE_MATCH_2})

        # Translater CMake bool to Kconfig one
        string(REGEX REPLACE "^(TRUE|ON|1)$"   "y" CONFIG_VAL ${CONFIG_VAL})
        string(REGEX REPLACE "^(FALSE|OFF|0)$" "n" CONFIG_VAL ${CONFIG_VAL})

        # Add double quotation marks for strings that do not have
        if(NOT CONFIG_VAL MATCHES "^(y|n)$" AND # Not bool
           NOT CONFIG_VAL MATCHES "^0x[0-9a-fA-F]+$" AND # Not Hex int
           NOT CONFIG_VAL MATCHES "^[0-9]+$" AND # Not Decimal int
           NOT CONFIG_VAL MATCHES "^\".*\"$") # Not quoted string
            # Must be a string without double quotation marks
            set(CONFIG_VAL \"${CONFIG_VAL}\")
        endif()
        string(APPEND local_var "config ${CONFIG_OPTION}\n    default ${CONFIG_VAL}\n")
    endforeach()

    set(${out_var} ${local_var} PARENT_SCOPE)
endfunction()

# This function goes through the CMake cache variables and convert them to .config format.
# The function distinguishes command-line variables and other ones and it can only handle one of
# them in the same time.
function(convert_cache_config_to_dotconfig convert_cl_var out_var)
    # Operate on a local var and write back to the out_var later
    set(local_var ${${out_var}})

    get_cmake_property(CACHE_VARS CACHE_VARIABLES)
    foreach(CACHE_VAR ${CACHE_VARS})
        get_property(CACHE_TYPE CACHE ${CACHE_VAR} PROPERTY TYPE)

        if(CACHE_TYPE STREQUAL "UNINITIALIZED")
            # Only command-line variables are uninitialised
            set(IS_CL_VAR TRUE)
        else()
            set(IS_CL_VAR FALSE)
        endif()

        if((IS_CL_VAR AND NOT ${convert_cl_var}) OR (NOT IS_CL_VAR AND ${convert_cl_var}))
            continue()
        endif()

        set(CACHE_VAR_VAL ${${CACHE_VAR}})
        STRING(TOUPPER "${CACHE_VAR_VAL}" CACHE_VAR_VAL_UPPER)

        if(NOT CACHE_VAR MATCHES "^CONFIG_.+")
            set(CACHE_VAR "CONFIG_${CACHE_VAR}")
        endif()

        set(KCONFIG_OPTION_ITEM "")

        # False CMAKE values
        if(NOT CACHE_VAR_VAL)
            set(KCONFIG_OPTION_ITEM "${CACHE_VAR}=n\r\n")
        # True CMAKE Values
        elseif(CACHE_VAR_VAL_UPPER STREQUAL "1" OR CACHE_VAR_VAL_UPPER STREQUAL "ON" OR
                CACHE_VAR_VAL_UPPER STREQUAL "YES" OR CACHE_VAR_VAL_UPPER STREQUAL TRUE OR
                CACHE_VAR_VAL_UPPER STREQUAL "Y")
            set(KCONFIG_OPTION_ITEM "${CACHE_VAR}=y\r\n")
        # Non-quoted values (hex and decimal numbers)
        elseif(CACHE_VAR_VAL MATCHES "^0x[a-fA-F0-9]*$" OR CACHE_VAR_VAL MATCHES "^[0-9]*$" )
            set(KCONFIG_OPTION_ITEM "${CACHE_VAR}=${CACHE_VAR_VAL}\r\n")
        # Everything else is a quoted string
        else()
            set(KCONFIG_OPTION_ITEM "${CACHE_VAR}=\"${CACHE_VAR_VAL}\"\r\n")
        endif()

        string(APPEND local_var ${KCONFIG_OPTION_ITEM})
    endforeach()

    set(${out_var} ${local_var} PARENT_SCOPE)
endfunction()

# Initialize the .cl_config
set(COMMAND_LINE_CONFIG_TO_FILE ${KCONFIG_OUTPUT_DIR}/.cl_config)
file(REMOVE ${COMMAND_LINE_CONFIG_TO_FILE})

# Initialize the .cache_var_config
set(CACHE_VAR_CONFIG_FILE ${KCONFIG_OUTPUT_DIR}/.cache_var_config)
file(REMOVE ${CACHE_VAR_CONFIG_FILE})

if(EXISTS ${PLATFORM_KCONFIG})
    set(PLATFORM_KCONFIG_PATH   ${TARGET_PLATFORM_PATH})
else()
    message(WARNING "The platform does not have Kconfig file! \
                     It is not guarenteed that the Kconfig system works as expected.")

    set(PLATFORM_KCONFIG_OPTIONS "")
    convert_normal_cmake_config_to_kconfig(${TARGET_PLATFORM_PATH}/preload.cmake PLATFORM_KCONFIG_OPTIONS)

    if (EXISTS ${TARGET_PLATFORM_PATH}/config.cmake)
        include(${TARGET_PLATFORM_PATH}/config.cmake)
        convert_normal_cmake_config_to_kconfig(${TARGET_PLATFORM_PATH}/config.cmake PLATFORM_KCONFIG_OPTIONS)

        set(PLATFORM_CMAKE_CONFIGS "")
        set(CONVERT_CL_VAR FALSE)
        convert_cache_config_to_dotconfig(CONVERT_CL_VAR PLATFORM_CMAKE_CONFIGS)
        file(APPEND ${CACHE_VAR_CONFIG_FILE} ${PLATFORM_CMAKE_CONFIGS})
    endif()

    file(WRITE ${CMAKE_BINARY_DIR}/platform/Kconfig ${PLATFORM_KCONFIG_OPTIONS})

    set(PLATFORM_KCONFIG_PATH   ${CMAKE_BINARY_DIR}/platform)
endif()

if (TFM_PROFILE)
    # Selecting TF-M profiles is not supported yet.
    message(FATAL_ERROR "Selecting TF-M profiles is not supported yet in Kconfig system!")
endif()

# Platform defconfig file
if (NOT EXISTS ${PLATFORM_DEFCONFIG})
    set(PLATFORM_DEFCONFIG "")
endif()

# Parse command-line variables
set(CL_CONFIGS "")
set(CONVERT_CL_VAR TRUE)
convert_cache_config_to_dotconfig(CONVERT_CL_VAR CL_CONFIGS)
file(APPEND ${COMMAND_LINE_CONFIG_TO_FILE} ${CL_CONFIGS})

if(NOT EXISTS ${COMMAND_LINE_CONFIG_TO_FILE})
    set(COMMAND_LINE_CONFIG_TO_FILE "")
endif()

if(NOT EXISTS ${CACHE_VAR_CONFIG_FILE})
    set(CACHE_VAR_CONFIG_FILE "")
endif()

# User customized config file
if(DEFINED KCONFIG_CONFIG_FILE AND NOT EXISTS ${KCONFIG_CONFIG_FILE})
    message(FATAL_ERROR "No such file: ${KCONFIG_CONFIG_FILE}")
endif()

# Note the order of CONFIG_FILE_LIST, as the first loaded configs would be
# overridden by later ones.
list(APPEND CONFIG_FILE_LIST
            ${PLATFORM_DEFCONFIG}
            ${CACHE_VAR_CONFIG_FILE}
            ${KCONFIG_CONFIG_FILE}
            ${COMMAND_LINE_CONFIG_TO_FILE})

# Set up ENV variables for the tfm_kconfig.py which are then consumed by Kconfig files.
set(KCONFIG_ENV_VARS "TFM_BASE=${CMAKE_SOURCE_DIR} \
                      TFM_VERSION=${TFM_VERSION} \
                      PLATFORM_PATH=${PLATFORM_KCONFIG_PATH} \
                      CMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}")

if(MENUCONFIG)
    # Note: Currently, only GUI menuconfig can be supported with CMake integration
    set(MENUCONFIG_ARG "-u=gui")
else()
    set(MENUCONFIG_ARG "")
endif()

find_package(Python3)

execute_process(
    COMMAND
    ${Python3_EXECUTABLE} ${CMAKE_SOURCE_DIR}/tools/kconfig/tfm_kconfig.py
    -k ${ROOT_KCONFIG} -o ${KCONFIG_OUTPUT_DIR}
    --envs ${KCONFIG_ENV_VARS}
    --config-files ${CONFIG_FILE_LIST}
    ${MENUCONFIG_ARG}
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    RESULT_VARIABLE ret
)

if(NOT ret EQUAL 0)
    message(FATAL_ERROR "Kconfig tool failed!")
endif()

# Component configs generated by tfm_kconfig.py
if (EXISTS ${KCONFIG_OUTPUT_DIR}/project_config.h)
    set(PROJECT_CONFIG_HEADER_FILE ${KCONFIG_OUTPUT_DIR}/project_config.h     CACHE FILEPATH "User defined header file for TF-M config")
endif()

# Load project cmake configs generated by tfm_kconfig.py
if (EXISTS ${KCONFIG_OUTPUT_DIR}/project_config.cmake)
    include(${KCONFIG_OUTPUT_DIR}/project_config.cmake)
endif()

####################################################################################################

# The Kconfig system does not cover all the config options for the time being.
# So part of them still use the CMake config system.

# Load regression configs overrided by platform
if (EXISTS ${TARGET_PLATFORM_PATH}/reg_config_override.cmake)
    include(${TARGET_PLATFORM_PATH}/reg_config_override.cmake)
endif()

# Load build type config, setting options not already set
if (EXISTS ${CMAKE_SOURCE_DIR}/config/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
    include(${CMAKE_SOURCE_DIR}/config/build_type/${CMAKE_BUILD_TYPE_LOWERCASE}.cmake)
endif()

# Load TF-M model specific default config
# Load IPC backend config if isolation level is explicitly specified to 2/3 or IPC backend is
# selected via build command line. Otherwise, load SFN backend config by default.
# If a pair of invalid settings are passed via command line, it will be captured later via config
# check.
# Also select IPC model by default for multi-core platform unless it has already selected SFN model
if ((DEFINED TFM_ISOLATION_LEVEL AND TFM_ISOLATION_LEVEL GREATER 1) OR
    CONFIG_TFM_SPM_BACKEND STREQUAL "IPC" OR
    TFM_MULTI_CORE_TOPOLOGY)
    include(config/tfm_ipc_config_default.cmake)
else()
    #The default backend is SFN
    include(config/tfm_sfn_config_default.cmake)
endif()

# Load bl1 config
if (BL1 AND PLATFORM_DEFAULT_BL1)
    include(${CMAKE_SOURCE_DIR}/bl1/config/bl1_config_default.cmake)
endif()

# Load MCUboot specific default.cmake
if (NOT DEFINED BL2 OR BL2)
    include(${CMAKE_SOURCE_DIR}/bl2/ext/mcuboot/mcuboot_default_config.cmake)
endif()

# Include FWU partition configs.
include(config/tfm_fwu_config.cmake)

# Include coprocessor configs
include(config/cp_config_default.cmake)

# Load defaults, setting options not already set
include(config/config_base.cmake)

# Set secure log configs
# It also depends on regression test config.
include(config/tfm_secure_log.cmake)
