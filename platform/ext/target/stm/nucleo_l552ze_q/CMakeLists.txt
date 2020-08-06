#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_policy(SET CMP0076 NEW)

set(NUCLEO_L552ZE_Q_DIR ${CMAKE_CURRENT_LIST_DIR})
set(STM_COMMON_DIR ${NUCLEO_L552ZE_Q_DIR}/../common)

#def for stm32l5xx
include(${STM_COMMON_DIR}/stm32l5xx/CMakeLists.txt) 
#========================= Platform defs ===============================#

# Specify the location of platform specific build dependencies.
target_sources(tfm_s
    PRIVATE
    $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_s.S>
)

if(NS)
    target_sources(tfm_ns
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_ns.S>
    )
endif()

if(BL2)
    target_sources(bl2
        PRIVATE
            $<$<C_COMPILER_ID:GNU>:${STM_COMMON_DIR}/stm32l5xx/Device/Source/gcc/startup_stm32l552xx_bl2.S>
    )
endif()
install(FILES ${NUCLEO_L552ZE_Q_DIR}/include/flash_layout.h
              ${NUCLEO_L552ZE_Q_DIR}/include/region_defs.h
        DESTINATION ./ )
set (BL2_FILE_TO_PREPROCESS ./image_macros_to_preprocess_bl2.c)
file(WRITE ${BL2_FILE_TO_PREPROCESS} ${BL2_PREPROCESSING})
install(FILES ${BL2_FILE_TO_PREPROCESS}
        DESTINATION ./ )
