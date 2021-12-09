#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Top-level configurations controls the structure of build and 3rd-party repos
# shared between mulitple module builds

set(TFM_TOOLCHAIN_FILE                  ${TFM_ROOT_SOURCE_DIR}/toolchain_GNUARM.cmake CACHE FILEPATH    "Path to TFM compiler toolchain file")
set(TFM_PLATFORM                        ""          CACHE STRING    "Platform to build TF-M for. Must be either a relative path from [TF-M]/platform/ext/target, or an absolute path.")
set(CROSS_COMPILE                       arm-none-eabi CACHE STRING  "Cross-compilation triplet")

set(NS                                  ON          CACHE BOOL      "Whether to build NS app")
set(NS_EVALUATION_APP_PATH              ""          CACHE PATH      "Path to TFM NS Evaluation Application")

# Set BL2 to ON by default, OFF if the platform specifically defines this property
set(BL2                                 ON          CACHE BOOL      "Whether to build BL2")
set(BL1                                 OFF         CACHE BOOL      "Whether to build BL1")

set(TFM_BINARY_DIR                      ${CMAKE_BINARY_DIR}/tfm   CACHE PATH "Build directory of TF-M SPE build")
set(TFM_INSTALL_PATH                    ${TFM_BINARY_DIR}/install CACHE PATH "Path to which to install TF-M files in SPE build")

# tf-m-tests repo configuration
set(TFM_TEST_REPO_PATH                  "DOWNLOAD"  CACHE PATH      "Path to TFM-TEST repo (or DOWNLOAD to fetch automatically")
set(TFM_TEST_REPO_VERSION               "3e6c52b"   CACHE STRING    "The version of tf-m-tests to use")
set(CMSIS_5_PATH                        "DOWNLOAD"  CACHE PATH      "Path to CMSIS_5 (or DOWNLOAD to fetch automatically")

set(TEST_S                              OFF         CACHE BOOL      "Whether to build S regression tests")
set(TEST_NS                             OFF         CACHE BOOL      "Whether to build NS regression tests")
set(TEST_BL2                            OFF         CACHE BOOL      "Whether to build bl2 tests")
set(TEST_BL1_1                          OFF         CACHE BOOL      "Whether to build BL1_1 tests")
set(TEST_BL1_2                          OFF         CACHE BOOL      "Whether to build BL1_2 tests")
# PSA arch tests repo configuration
set(TEST_PSA_API                        ""          CACHE STRING    "Which (if any) of the PSA API tests should be compiled")

set(PSA_ARCH_TESTS_PATH                 "DOWNLOAD"  CACHE PATH      "Path to PSA arch tests (or DOWNLOAD to fetch automatically")
set(PSA_ARCH_TESTS_VERSION              "f7e8495"   CACHE STRING    "The version of PSA arch tests to use")

# Put Mbed TLS repo configration at the top-level.
# Both bootloader and TF-M rely on Mbed TLS and then can share the same Mbed TLS library fetch
set(MBEDCRYPTO_PATH                     "DOWNLOAD"  CACHE PATH      "Path to Mbed Crypto (or DOWNLOAD to fetch automatically")
set(MBEDCRYPTO_VERSION                  "mbedtls-3.2.1" CACHE STRING "The version of Mbed Crypto to use")
set(MBEDCRYPTO_GIT_REMOTE               "https://github.com/Mbed-TLS/mbedtls.git" CACHE STRING "The URL (or path) to retrieve MbedTLS from.")

set(TFM_CODE_SHARING                    OFF         CACHE BOOL      "Enable code sharing between MCUboot and secure firmware")
