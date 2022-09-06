#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(MBEDCRYPTO_BUILD_TYPE               minsizerel CACHE STRING    "Build type of Mbed Crypto library")
set(MCUBOOT_LOG_LEVEL                   "OFF"      CACHE STRING    "Level of logging to use for MCUboot [OFF, ERROR, WARNING, INFO, DEBUG]")
set(TFM_SPM_LOG_LEVEL                   TFM_SPM_LOG_LEVEL_SILENCE CACHE STRING "Set release SPM log level as Silence level")
set(TFM_PARTITION_LOG_LEVEL             TFM_PARTITION_LOG_LEVEL_SILENCE CACHE STRING "Set release SP log level as Silence level")
set(TFM_BL1_LOGGING                     OFF          CACHE BOOL      "Whether BL1 will log to uart")
set(ITS_STACK_SIZE                      "0x600"     CACHE STRING    "The stack size of the Internal Trusted Storage Secure Partition")
set(PS_STACK_SIZE                       "0x450"     CACHE STRING    "The stack size of the Protected Storage Secure Partition")
set(CRYPTO_STACK_SIZE                   "0x1680"    CACHE STRING    "The stack size of the Crypto Secure Partition")
set(ATTEST_STACK_SIZE                   "0x870"     CACHE STRING    "The stack size of the Initial Attestation Secure Partition")
set(FWU_STACK_SIZE                      "0x500"     CACHE STRING    "The stack size of the Firmware Update Secure Partition")
