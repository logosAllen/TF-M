#------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

########################### Secure IMAGE SIGNING ###############################

set(TFM_MCUBOOT_SOURCE_DIR ${TFM_ROOT_SOURCE_DIR}/bl2/ext/mcuboot)
if(NOT TFM_CODE_SHARING)
    include(${BL2_INSTALL_PATH}/mcuboot_secure_config.cmake)
    if (MCUBOOT_IMAGE_NUMBER GREATER 1)
        set(TFM_S_LAYOUT ${BL2_INSTALL_PATH}/layout_files/signing_layout_s.o)
    else()
        set(TFM_S_LAYOUT ${BL2_INSTALL_PATH}/layout_files/signing_layout_s_ns.o)
    endif()
else()
    include(${CMAKE_BINARY_DIR}/bl2/mcuboot_secure_config.cmake)
    set(TFM_S_LAYOUT $<TARGET_OBJECTS:signing_layout_s>)
endif()

find_package(Python3)

add_custom_target(tfm_s_signed_bin
    SOURCES tfm_s_signed.bin
)

add_custom_command(OUTPUT tfm_s_signed.bin
    DEPENDS $<TARGET_FILE_DIR:tfm_s>/tfm_s.bin
    DEPENDS tfm_s_bin ${TFM_S_LAYOUT}
    WORKING_DIRECTORY ${MCUBOOT_PATH}/scripts

    #Sign secure binary image with provided secret key
    COMMAND ${Python3_EXECUTABLE} ${TFM_MCUBOOT_SOURCE_DIR}/scripts/wrapper/wrapper.py
        -v ${MCUBOOT_IMAGE_VERSION_S}
        --layout ${TFM_S_LAYOUT}
        -k ${MCUBOOT_KEY_S}
        --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
        --align ${MCUBOOT_ALIGN_VAL}
        --pad
        --pad-header
        -H ${BL2_HEADER_SIZE}
        -s ${MCUBOOT_SECURITY_COUNTER_S}
        -L ${MCUBOOT_ENC_KEY_LEN}
        -d \"\(1,${MCUBOOT_NS_IMAGE_MIN_VER}\)\"
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
        $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_INSTALL_ENC_KEY}>
        $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
        $<TARGET_FILE_DIR:tfm_s>/tfm_s.bin
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_signed.bin
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_signed.bin $<TARGET_FILE_DIR:tfm_s>
)

add_custom_target(signed_s_images
    ALL
    DEPENDS tfm_s_signed_bin
)
