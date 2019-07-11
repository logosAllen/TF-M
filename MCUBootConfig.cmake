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
	else()
		if (NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "OVERWRITE_ONLY" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "SWAP" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "NO_SWAP" AND
			NOT ${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "RAM_LOADING")
			message(FATAL_ERROR "ERROR: MCUBoot supports OVERWRITE_ONLY, SWAP, NO_SWAP and RAM_LOADING upgrade strategies only.")
		endif()
	endif()

	if (NOT DEFINED MCUBOOT_IMAGE_NUMBER)
		set(MCUBOOT_IMAGE_NUMBER 2 CACHE STRING "Configure the number of separately updateable firmware images")
	else()
		if (NOT (MCUBOOT_IMAGE_NUMBER EQUAL 1) AND
			NOT (MCUBOOT_IMAGE_NUMBER EQUAL 2))
			message(FATAL_ERROR "ERROR: MCUBoot currently supports the update of 1 or 2 separate images only.")
		endif()
	endif()

	if (NOT DEFINED MCUBOOT_HW_KEY)
		set(MCUBOOT_HW_KEY Off CACHE STRING "Configure to use HW key for image verification. Otherwise key is embedded in MCUBoot image.")
	endif()

	if ((${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "NO_SWAP" ||
		${MCUBOOT_UPGRADE_STRATEGY} STREQUAL "RAM_LOADING") AND
		NOT (MCUBOOT_IMAGE_NUMBER EQUAL 1))
		message(WARNING "The number of separately updateable images with the NO_SWAP or the RAM_LOADING"
			" upgrade strategy can be only 1. Your choice was overriden.")
		set(MCUBOOT_IMAGE_NUMBER 1)
	endif()

	if (NOT DEFINED MCUBOOT_SIGNATURE_TYPE)
		set(MCUBOOT_SIGNATURE_TYPE "RSA-3072")
	else()
		if (NOT ${MCUBOOT_SIGNATURE_TYPE} STREQUAL "RSA-2048" AND NOT ${MCUBOOT_SIGNATURE_TYPE} STREQUAL "RSA-3072")
			message(FATAL_ERROR "ERROR: MCUBoot only supports RSA-2048 and RSA-3072 signature.")
		endif()
	endif()
else() #BL2 is turned off
	set(MCUBOOT_IMAGE_NUMBER 1)

	if (DEFINED MCUBOOT_UPGRADE_STRATEGY OR
		DEFINED MCUBOOT_SIGNATURE_TYPE OR
		DEFINED MCUBOOT_HW_KEY)
		message(WARNING "Ignoring value of MCUBOOT_* variables as BL2 option is set to False.")
		unset(MCUBOOT_UPGRADE_STRATEGY)
		unset(MCUBOOT_SIGNATURE_TYPE)
		unset(MCUBOOT_HW_KEY)
	endif()
	if (DEFINED SECURITY_COUNTER OR
		DEFINED SECURITY_COUNTER_S OR
		DEFINED SECURITY_COUNTER_NS)
		message(WARNING "Ignoring value of SECURITY_COUNTER and/or SECURITY_COUNTER_* variables as BL2 option is set to False.")
		unset(SECURITY_COUNTER)
		unset(SECURITY_COUNTER_S)
		unset(SECURITY_COUNTER_NS)
	endif()
	if (DEFINED IMAGE_VERSION OR
		DEFINED IMAGE_VERSION_S OR
		DEFINED IMAGE_VERSION_NS)
		message(WARNING "Ignoring value of IMAGE_VERSION and/or IMAGE_VERSION_* variables as BL2 option is set to False.")
		unset(IMAGE_VERSION)
		unset(IMAGE_VERSION_S)
		unset(IMAGE_VERSION_NS)
	endif()
	if (DEFINED S_IMAGE_MIN_VER OR
		DEFINED NS_IMAGE_MIN_VER)
		message(WARNING "Ignoring value of *_IMAGE_MIN_VER variables as BL2 option is set to False.")
		unset(S_IMAGE_MIN_VER)
		unset(NS_IMAGE_MIN_VER)
	endif()
endif()
