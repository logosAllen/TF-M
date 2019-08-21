#-------------------------------------------------------------------------------
# Copyright (c) 2019, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# This file installs Cypress PSoC 6 specific files

include(psoc6_install.cmake.in)

# Install files only when they are not installed yet, to avoid repeatedly
# installing the same files.

if (NOT EXISTS ${PSOC6_EXPORT_SRC_PATH}/platform_multicore.c)
	EXECUTE_PROCESS(COMMAND ${CMAKE_COMMAND} -E
					copy ${PSOC6_PLATFORM_DIR}/mailbox/platform_multicore.c
					${PSOC6_EXPORT_SRC_PATH}/platform_multicore.c)
endif()

if (NOT EXISTS ${PSOC6_EXPORT_SRC_PATH}/platform_ns_mailbox.c)
	EXECUTE_PROCESS(COMMAND ${CMAKE_COMMAND} -E
					copy ${PSOC6_PLATFORM_DIR}/mailbox/platform_ns_mailbox.c
					${PSOC6_EXPORT_SRC_PATH}/platform_ns_mailbox.c)
endif()

if (NOT EXISTS ${PSOC6_EXPORT_INC_PATH}/ns_ipc_config.h)
	EXECUTE_PROCESS(COMMAND ${CMAKE_COMMAND} -E
					copy ${PSOC6_PLATFORM_DIR}/mailbox/ns_ipc_config.h
					${PSOC6_EXPORT_INC_PATH}/ns_ipc_config.h)
endif()

if (NOT EXISTS ${PSOC6_EXPORT_INC_PATH}/platform_multicore.h)
	EXECUTE_PROCESS(COMMAND ${CMAKE_COMMAND} -E
					copy ${PSOC6_PLATFORM_DIR}/mailbox/platform_multicore.h
					${PSOC6_EXPORT_INC_PATH}/platform_multicore.h)
endif()
