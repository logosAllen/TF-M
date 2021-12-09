#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Top-level configurations controls the structure of build.
# Those top-level configurations are required in the top-level TF-M virtual project.
#
# WARNING: Avoid adding any more configs unless it is mandatory in top-level configuration

set(TFM_TOOLCHAIN_FILE                  ${TFM_ROOT_SOURCE_DIR}/toolchain_GNUARM.cmake CACHE FILEPATH    "Path to TFM compiler toolchain file")
set(TFM_PLATFORM                        ""          CACHE STRING    "Platform to build TF-M for. Must be either a relative path from [TF-M]/platform/ext/target, or an absolute path.")
set(CROSS_COMPILE                       arm-none-eabi CACHE STRING  "Cross-compilation triplet")

set(NS                                  ON          CACHE BOOL      "Whether to build NS app")
set(NS_EVALUATION_APP_PATH              ""          CACHE PATH      "Path to TFM NS Evaluation Application")

# Set BL2 to ON by default, OFF if the platform specifically defines this property
set(BL2                                 ON          CACHE BOOL      "Whether to build BL2")
set(BL1                                 OFF         CACHE BOOL      "Whether to build BL1")

# tf-m-tests repo configuration
set(TFM_TEST_REPO_PATH                  "DOWNLOAD"  CACHE PATH      "Path to TFM-TEST repo (or DOWNLOAD to fetch automatically")
set(TFM_TEST_REPO_VERSION               "0c6ab341"  CACHE STRING    "The version of tf-m-tests to use")

set(TEST_S                              OFF         CACHE BOOL      "Whether to build S regression tests")
set(TEST_NS                             OFF         CACHE BOOL      "Whether to build NS regression tests")
set(TEST_BL2                            OFF         CACHE BOOL      "Whether to build bl2 tests")
set(TEST_BL1_1                          OFF         CACHE BOOL      "Whether to build BL1_1 tests")
set(TEST_BL1_2                          OFF         CACHE BOOL      "Whether to build BL1_2 tests")

# PSA arch tests repo configuration
set(TEST_PSA_API                        ""          CACHE STRING    "Which (if any) of the PSA API tests should be compiled")

set(TFM_INSTALL_PATH                    ${TFM_ROOT_BINARY_DIR}/tfm/install  CACHE PATH "Path to which to install TF-M files in SPE build")

set(SHARED_REPO_PATH_FILE               ${TFM_ROOT_BINARY_DIR}/shared_repo_path.cmake CACHE FILEPATH "A file to collect shared external repositories already downloaded")

set(TFM_CODE_SHARING                    OFF         CACHE BOOL      "Enable code sharing between MCUboot and secure firmware")
set(BUILD_BOOTLOADER_INDEPENDENT        ON          CACHE BOOL      "Build bootloaders (BL1/BL2) independently from TF-M build")
