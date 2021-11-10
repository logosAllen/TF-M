#-------------------------------------------------------------------------------
# Copyright (c) 2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################### FP ########################################

if (NOT DEFINED CONFIG_TFM_FP_ARCH)
    set(CONFIG_TFM_FP_ARCH "")
    return()
endif()



set(CONFIG_TFM_FLOAT_ABI                "soft"      CACHE STRING    "FP ABI type in SPE and NSPE: soft-Software ABI, hard-Hardware ABI This configuration applies to both SPE and TF-M tests NSPE, and needs to be hard when enabling TF-M S/NS FPU tests.")
set(CONFIG_TFM_ENABLE_FP                OFF         CACHE BOOL      "Enable/disable FP usage")
set(CONFIG_TFM_ENABLE_MVE               OFF         CACHE BOOL      "Enable/disable integer MVE usage")
set(CONFIG_TFM_ENABLE_MVE_FP            OFF         CACHE BOOL      "Enable/disable floating-point MVE usage")
set(CONFIG_TFM_LAZY_STACKING            ON          CACHE BOOL      "Enable/disable lazy stacking")
set(CONFIG_TFM_ENABLE_CP10CP11          OFF         CACHE BOOL      "Make FPU and MVE operational when SPE and/or NSPE require FPU or MVE usage. This alone only enables the coprocessors CP10-CP11, whereas CONFIG_TFM_FLOAT_ABI=hard along with  CONFIG_TFM_ENABLE_FP, CONFIG_TFM_ENABLE_MVE or CONFIG_TFM_ENABLE_MVE_FP compiles the code with hardware FP or MVE instructions and ABI.")

if (CONFIG_TFM_FLOAT_ABI STREQUAL "hard")
    set(CONFIG_TFM_ENABLE_CP10CP11      ON          CACHE BOOL            "Make FPU and MVE operational when SPE and/or NSPE require FPU or MVE usage. This alone only enables the coprocessors CP10-CP11, whereas CONFIG_TFM_FLOAT_ABI=hard along with  CONFIG_TFM_ENABLE_FP, CONFIG_TFM_ENABLE_MVE or CONFIG_TFM_ENABLE_MVE_FP compiles the code with hardware FP or MVE instructions and ABI." FORCE)
endif()
if (CONFIG_TFM_FLOAT_ABI STREQUAL "soft")
    set(CONFIG_TFM_LAZY_STACKING        OFF         CACHE BOOL            "Enable/disable lazy stacking" FORCE)
endif()

set_property(CACHE CONFIG_TFM_FLOAT_ABI PROPERTY STRINGS "soft;hard")
