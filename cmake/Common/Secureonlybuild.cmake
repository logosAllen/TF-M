#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file provides functions to support a secure-only build of TF-M
cmake_minimum_required(VERSION 3.7)

# Platform specific cmake script calls this function to select and enable
# building configuration in secure-only scenario
macro(enable_secure_only_build_config)
	add_definitions(-DSECURE_ONLY)
	set(SECURE_ONLY ON)
	set(SECURE_ONLY ON PARENT_SCOPE)
endmacro(enable_secure_only_build_config)
