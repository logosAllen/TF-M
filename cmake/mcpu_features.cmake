#-------------------------------------------------------------------------------
# SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# ===================== Set toolchain CPU and Arch =============================

# check if the MCPU support security extension (CMSE)
set(CMSE_SUPPORTED_MCUS "cortex-m23" "cortex-m33" "cortex-m35p" "cortex-m55" "cortex-m52" "cortex-m85")
list(FIND CMSE_SUPPORTED_MCUS ${TFM_SYSTEM_PROCESSOR} ITEM_INDEX)
if(NOT ITEM_INDEX EQUAL -1)
    string(APPEND TFM_CMSE "-mcmse")
endif()

set(FEATURE_SUPPORTED_MCUS "cortex-m7" "cortex-m4" "cortex-m33" "cortex-m35p" "cortex-m55" "cortex-m52" "cortex-m85")
list(FIND FEATURE_SUPPORTED_MCUS ${TFM_SYSTEM_PROCESSOR} ITEM_INDEX)
if(NOT ITEM_INDEX EQUAL -1)
    # Hardware DSP is currently not supported in TF-M
    string(APPEND TFM_SYSTEM_PROCESSOR "+nodsp")

    if(CONFIG_TFM_ENABLE_FP)
        string(APPEND TFM_SYSTEM_PROCESSOR "+fp")
    else()
        string(APPEND TFM_SYSTEM_PROCESSOR "+nofp")
    endif()

    if(TFM_SYSTEM_ARCHITECTURE STREQUAL "armv8.1-m.main")
        if(CONFIG_TFM_ENABLE_MVE)
            string(APPEND TFM_SYSTEM_PROCESSOR "+mve")
        else()
            string(APPEND TFM_SYSTEM_PROCESSOR "+nomve")
        endif()

        if(CONFIG_TFM_ENABLE_MVE_FP)
            string(APPEND TFM_SYSTEM_PROCESSOR "+mve.fp")
        else()
            string(APPEND TFM_SYSTEM_PROCESSOR "+nomve.fp")
        endif()
    endif()
endif()
