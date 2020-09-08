#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

#Definitions to compile the "secure_storage" module.
#This file assumes it will be included from a project specific cmakefile, and
#will not create a library or executable.
#Inputs:
#	TFM_ROOT_DIR		- root directory of the TF-M repository.
#Outputs:
#	Will modify include directories to make the source compile.
#	ALL_SRC_C: C source files to be compiled will be added to this list. This shall be added to your add_executable or add_library command.
#	ALL_SRC_CXX: C++ source files to be compiled will be added to this list. This shall be added to your add_executable or add_library command.
#	ALL_SRC_ASM: assembly source files to be compiled will be added to this list. This shall be added to your add_executable or add_library command.
#	Include directories will be modified by using the include_directories() commands as needed.

#Get the current directory where this file is located.
set(TFM_PSA_PROXY_DIR ${CMAKE_CURRENT_LIST_DIR})

#Check input variables
if (NOT DEFINED TFM_ROOT_DIR)
	message(FATAL_ERROR "Please set TFM_ROOT_DIR before including this file.")
endif()

set (PSA_PROXY_C_SRC
	"${TFM_PSA_PROXY_DIR}/psa_proxy.c"
	"${TFM_PSA_PROXY_DIR}/psa_proxy_shared_mem_mngr.c"
	"${TFM_ROOT_DIR}/secure_fw/partitions/crypto/tfm_crypto_secure_api.c"
	"${TFM_ROOT_DIR}/secure_fw/partitions/initial_attestation/tfm_attest_secure_api.c"
	"${TFM_ROOT_DIR}/secure_fw/partitions/internal_trusted_storage/tfm_its_secure_api.c"
	"${TFM_ROOT_DIR}/secure_fw/partitions/platform/tfm_platform_secure_api.c"
	"${TFM_ROOT_DIR}/secure_fw/partitions/protected_storage/tfm_ps_secure_api.c"
)

#Append all our source files to global lists.
list(APPEND ALL_SRC_C ${PSA_PROXY_C_SRC})
unset(PSA_PROXY_C_SRC)

#Setting include directories
embedded_include_directories(PATH ${TFM_ROOT_DIR} ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/interface/include ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/secure_fw/spm ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/secure_fw/core/include ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/platform/ext/common ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/platform/ext/driver ABSOLUTE)
embedded_include_directories(PATH ${TFM_ROOT_DIR}/interface/include/psa_manifest/ ABSOLUTE)
