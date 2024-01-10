#-------------------------------------------------------------------------------
# Copyright (c) 2022-2024, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Once all options are set, set common options as fallback
set(TFM_PARTITION_DPE                   ON          CACHE BOOL     "Enable Dice Protection Environment partition")
set(TFM_EXTRAS_REPO_EXTRA_PARTITIONS    "measured_boot;delegated_attestation;dice_protection_environment" CACHE STRING "List of extra secure partition directory name(s)")
# Below TFM_EXTRAS_REPO_EXTRA_MANIFEST_LIST path is relative to tf-m-extras repo
set(TFM_EXTRAS_REPO_EXTRA_MANIFEST_LIST "partitions/measured_boot/measured_boot_manifest_list.yaml;partitions/delegated_attestation/delegated_attestation_manifest_list.yaml;partitions/dice_protection_environment/dpe_manifest_list.yaml" CACHE STRING "List of extra secure partition manifests")

if (TFM_PARTITION_DPE)
    set(RSS_USE_SDS_LIB         ON      CACHE BOOL      "Whether RSS should include SDS library or not")
    # Temporarily only 256-bit IAK is allowed when DPE is enabled
    set(ATTEST_KEY_BITS         256     CACHE STRING    "The size of the initial attestation key in bits")
endif()

include(${CMAKE_CURRENT_LIST_DIR}/../common/config.cmake)
