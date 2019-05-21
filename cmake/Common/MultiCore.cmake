#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file provides functions to support multi-core building.
cmake_minimum_required(VERSION 3.7)

# Platform specific cmake script calls this function to select and enable
# building configuration in mulit-core scenario
function(enable_multi_core_topology_config)
    set(TFM_MULTI_CORE_TOPOLOGY ON PARENT_SCOPE)
endfunction(enable_multi_core_topology_config)

# Platform specific cmake script calls this function to set secure core cpu type
function(set_secure_cpu_type CPU_TYPE_CMAKE)
    include("Common/${CPU_TYPE_CMAKE}")

    if (NOT DEFINED ARM_CPU_TYPE)
        message(FATAL_ERROR "Error: Fail to set secure cpu type.")
    else ()
        set(SECURE_ARM_CPU_TYPE ${ARM_CPU_TYPE} PARENT_SCOPE)
    endif ()

    # Clean ARM_CPU_TYPE value to avoid being re-used.
    unset(ARM_CPU_TYPE)
endfunction(set_secure_cpu_type)

# Platform specific cmake script calls this function to set non-secure core cpu
# type
function(set_ns_cpu_type CPU_TYPE_CMAKE)
    include("Common/${CPU_TYPE_CMAKE}")

    if (NOT DEFINED ARM_CPU_TYPE)
        message(FATAL_ERROR "Error: Fail to set non-secure cpu type.")
    else ()
        set(NS_ARM_CPU_TYPE ${ARM_CPU_TYPE} PARENT_SCOPE)
    endif ()

    # Clean ARM_CPU_TYPE value to avoid being re-used.
    unset(ARM_CPU_TYPE)
endfunction(set_ns_cpu_type)

# Platform specific cmake script calls this function to add platform specific
# secure definitions.
function(add_platform_secure_definitions PLATFORM_DEFS)
    # Check if the same definition is already set
    string(FIND TFM_PLATFORM_SECURE_DEFS PLATFORM_DEFS find_output)

    if (find_output EQUAL -1)
        # Not set yet. Add it into secure definition list.
        set(TFM_PLATFORM_SECURE_DEFS ${TFM_PLATFORM_SECURE_DEFS}
            ${PLATFORM_DEFS}
            PARENT_SCOPE)
    endif ()
endfunction(add_platform_secure_definitions)

function(select_arm_cpu_type BUILD_IN_SPE_FLAG)
    if (BUILD_IN_SPE_FLAG)
        if (NOT DEFINED SECURE_ARM_CPU_TYPE)
            message(FATAL_ERROR "Error: cannot find definition of SECURE_ARM_CPU_TYPE")
        else ()
            set(ARM_CPU_TYPE ${SECURE_ARM_CPU_TYPE} PARENT_SCOPE)
        endif ()
    else ()
        if (NOT DEFINED NS_ARM_CPU_TYPE)
            message(FATAL_ERROR "Error: cannot find definition of NS_ARM_CPU_TYPE")
        else ()
            set(ARM_CPU_TYPE ${NS_ARM_CPU_TYPE} PARENT_SCOPE)
        endif ()
    endif ()
endfunction(select_arm_cpu_type)
