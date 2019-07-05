#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT DEFINED BL2)
	set(BL2 True CACHE BOOL "Configure TF-M to use BL2 and enable building BL2")
endif()

if (BL2)
	add_definitions(-DBL2)

	if (NOT DEFINED MCUBOOT_UPGRADE_STRATEGY)
		set(MCUBOOT_UPGRADE_STRATEGY "OVERWRITE_ONLY" CACHE STRING "Configure BL2 which upgrade strategy to use")
		set_property(CACHE MCUBOOT_UPGRADE_STRATEGY PROPERTY STRINGS "OVERWRITE_ONLY;SWAP;NO_SWAP;RAM_LOADING")
		message(STATUS "MCUBOOT_UPGRADE_STRATEGY was not defined, using default value: ${MCUBOOT_UPGRADE_STRATEGY}.")
	else()
		if (NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "OVERWRITE_ONLY" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "SWAP" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "NO_SWAP" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "RAM_LOADING")
			message(FATAL_ERROR "ERROR: MCUBoot supports OVERWRITE_ONLY, SWAP, NO_SWAP and RAM_LOADING upgrade strategies only.")
		endif()
	endif()

	if (NOT DEFINED MCUBOOT_SIGNATURE_TYPE)
		set(MCUBOOT_SIGNATURE_TYPE "RSA-3072")
		message(STATUS "MCUBOOT_SIGNATURE_TYPE was not defined, using default value: ${MCUBOOT_SIGNATURE_TYPE}.")
	else()
		if (NOT ${MCUBOOT_SIGNATURE_TYPE} STREQUAL "RSA-2048" AND NOT ${MCUBOOT_SIGNATURE_TYPE} STREQUAL "RSA-3072")
			message(FATAL_ERROR "ERROR: MCUBoot only supports RSA-2048 and RSA-3072 signature.")
		endif()
	endif()
else() #BL2 is turned off
	if (DEFINED MCUBOOT_UPGRADE_STRATEGY OR
		DEFINED MCUBOOT_SIGNATURE_TYPE)
		message(WARNING "Ignoring value of MCUBOOT_* variables as BL2 option is set to False.")
		unset(MCUBOOT_UPGRADE_STRATEGY)
		unset(MCUBOOT_SIGNATURE_TYPE)
	endif()

	if (DEFINED SECURITY_COUNTER)
		message(WARNING "Ignoring value of SECURITY_COUNTER variable as BL2 option is set to False.")
		unset(SECURITY_COUNTER)
	endif()
endif()
