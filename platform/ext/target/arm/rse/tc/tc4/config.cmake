#-------------------------------------------------------------------------------
# Copyright (c) 2022-2025, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

<<<<<<< PATCH SET (b5c565 RSE: TC: Enable relocatable ROM by default on TC4)
set(RSE_XIP                        ON    CACHE BOOL   "Whether to run runtime firmware XIP via the SIC")
set(PLAT_MHU_VERSION               3     CACHE STRING "Supported MHU version by platform"
set(RSE_USE_HOST_UART              OFF   CACHE BOOL   "Whether RSE should setup to use the UART from the host system")
set(RSE_USE_LOCAL_UART             ON    CACHE BOOL   "Whether RSE should setup to use the UART local to the RSE subsystem")
set(TFM_ATTESTATION_SCHEME         "DPE" CACHE STRING "Attestation scheme to use [OFF, PSA, CCA, DPE]")
set(RSE_SUPPORT_ROM_LIB_RELOCATION ON    CACHE BOOL   "Whether shared ROM code supports being copied to SRAM and then executed")
set(RSE_USE_ROM_LIB_FROM_SRAM      ON    CACHE BOOL   "Whether shared ROM code will be used XIP from ROM or copied to SRAM and then executed")

set(TC_RELEASE_RESET_USE_SCP_CPUWAIT    ON         CACHE BOOL "Whether to release the SCP from reset using SCP CPUWAIT register")
=======
set(RSE_XIP                     ON      CACHE BOOL    "Whether to run runtime firmware XIP via the SIC")

set(PLAT_MHU_VERSION            3       CACHE STRING  "Supported MHU version by platform")

set(RSE_USE_HOST_UART           OFF     CACHE BOOL    "Whether RSE should setup to use the UART from the host system")
set(RSE_USE_LOCAL_UART          ON      CACHE BOOL    "Whether RSE should setup to use the UART local to the RSE subsystem")

set(TFM_ATTESTATION_SCHEME      "DPE"   CACHE STRING  "Attestation scheme to use [OFF, PSA, CCA, DPE]")
>>>>>>> BASE      (e2cda4 dual-cpu: Add an option to support NS client ID == 0)

# Once all options are set, set common options as fallback
include(${CMAKE_CURRENT_LIST_DIR}/../../common/config.cmake)
