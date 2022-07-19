#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

include(${CMAKE_SOURCE_DIR}/lib/ext/tf-m-extras/fetch_repo.cmake)

if (TFM_PARTITION_MEASURED_BOOT)
    set(MEASURED_BOOT_SOURCE_PATH ${TFM_EXTRAS_SOURCE_PATH}/partitions/measured_boot CACHE PATH "Path to TFM Extra Measured Boot partition" FORCE)
    set(MEASURED_BOOT_BUILD_PATH ${tfm_extras_repo_BINARY_DIR} CACHE PATH "Path to build directory of Measured Boot partition")

    set(TFM_EXTRA_MANIFEST_LIST_FILES ${MEASURED_BOOT_SOURCE_PATH}/measured_boot_manifest_list.yaml CACHE PATH "Measured Boot Secure Partition manifests list file" FORCE)
    set(TFM_EXTRA_PARTITION_PATHS ${MEASURED_BOOT_SOURCE_PATH} CACHE PATH "Measured Boot Secure Partition manifests list file" FORCE)
endif()
