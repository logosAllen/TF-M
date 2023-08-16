#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

############################### Extra partitions ###############################
if (NOT TFM_EXTRA_MANIFEST_LIST_FILES)
    set(TFM_EXTRA_MANIFEST_LIST_FILES       ""    CACHE FILEPATH "Extra manifest list file(s), used to list extra Secure Partition manifests.")
endif()

if (NOT TFM_EXTRA_GENERATED_FILE_LIST_PATH)
    set(TFM_EXTRA_GENERATED_FILE_LIST_PATH  ""    CACHE PATH     "Path to extra generated file list. Appended to stardard TFM generated file list.")
endif()

if (NOT TFM_EXTRA_PARTITION_PATHS)
    set(TFM_EXTRA_PARTITION_PATHS           ""    CACHE PATH     "List of extra Secure Partitions directories. An extra Secure Parition folder contains source code, CMakeLists.txt and manifest files")
endif()

############################### Extra regression tests #########################
if (NOT EXTRA_NS_TEST_SUITE_PATH)
    set(EXTRA_NS_TEST_SUITE_PATH            ""    CACHE PATH     "List of extra non-secure test suites directories. An extra test suite folder contains source code, CMakeLists.txt and cmake configuration file")
endif()

if (NOT EXTRA_S_TEST_SUITE_PATH)
    set(EXTRA_S_TEST_SUITE_PATH             ""    CACHE PATH     "List of extra secure test suites directories. An extra test suite folder contains source code, CMakeLists.txt and cmake configuration file")
endif()
