#------------------------------------------------------------------------------
# Copyright (c) 2020-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

################# NON-SECURE IMAGE SIGNING AND IMAGE ASSEMBLE ##################

include(${BL2_INSTALL_PATH}/mcuboot_ns_config.cmake)

if (MCUBOOT_IMAGE_NUMBER GREATER 1)
    set(TFM_S_LAYOUT ${BL2_INSTALL_PATH}/layout_files/signing_layout_s.o)
else()
    set(TFM_S_LAYOUT ${BL2_INSTALL_PATH}/layout_files/signing_layout_s_ns.o)
endif()

find_package(Python3)

add_custom_target(tfm_s_ns_signed_bin
    SOURCES tfm_s_ns_signed.bin
)

if(MCUBOOT_IMAGE_NUMBER GREATER 1)
    set(TFM_NS_LAYOUT    ${BL2_INSTALL_PATH}/layout_files/signing_layout_ns.o)
    set(TFM_S_SIGNED_BIN ${TFM_INSTALL_PATH}/outputs/tfm_s_signed.bin)

    add_custom_target(tfm_ns_signed_bin
        SOURCES tfm_ns_signed.bin
    )
    add_custom_command(OUTPUT tfm_ns_signed.bin
        DEPENDS $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS tfm_ns_bin ${TFM_NS_LAYOUT}
        WORKING_DIRECTORY ${MCUBOOT_PATH}/scripts

        #Sign non-secure binary image with provided secret key
        COMMAND ${Python3_EXECUTABLE} ${BL2_INSTALL_PATH}/scripts/wrapper/wrapper.py
            -v ${MCUBOOT_IMAGE_VERSION_NS}
            --layout ${TFM_NS_LAYOUT}
            -k ${MCUBOOT_INSTALL_KEY_NS}
            --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
            --align ${MCUBOOT_ALIGN_VAL}
            --pad
            --pad-header
            -H ${BL2_HEADER_SIZE}
            -s ${MCUBOOT_SECURITY_COUNTER_NS}
            -L ${MCUBOOT_ENC_KEY_LEN}
            -d \"\(0, ${MCUBOOT_S_IMAGE_MIN_VER}\)\"
            $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
            $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
            $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
            $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_INSTALL_ENC_KEY}>
            $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
            ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
    )

    add_custom_command(OUTPUT tfm_s_ns_signed.bin
        DEPENDS ${TFM_S_SIGNED_BIN}
        DEPENDS tfm_ns_signed_bin $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS ${TFM_S_LAYOUT}

        # Create concatenated binary image from the two independently signed
        # binary file. This only uses the local assemble.py script (not from
        # upstream mcuboot) because that script is geared towards zephyr
        # support
        COMMAND ${Python3_EXECUTABLE} ${BL2_INSTALL_PATH}/scripts/assemble.py
            --layout ${TFM_S_LAYOUT}
            -s ${TFM_S_SIGNED_BIN}
            -n ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin
            -o tfm_s_ns_signed.bin
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
    )
else()
    set(TFM_S_BIN        ${TFM_INSTALL_PATH}/outputs/tfm_s.bin)

    add_custom_target(tfm_s_ns_bin
        SOURCES tfm_s_ns.bin
    )
    add_custom_command(OUTPUT tfm_s_ns.bin
        DEPENDS $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS ${TFM_S_BIN} tfm_ns_bin
        DEPENDS ${TFM_S_LAYOUT}

        COMMAND ${Python3_EXECUTABLE} ${BL2_INSTALL_PATH}/scripts/assemble.py
            --layout ${TFM_S_LAYOUT}
            -s ${TFM_S_BIN}
            -n $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
            -o tfm_s_ns.bin
        COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns.bin ${CMAKE_BINARY_DIR}/bin
    )
    add_custom_command(OUTPUT tfm_s_ns_signed.bin
        WORKING_DIRECTORY ${MCUBOOT_PATH}/scripts
        DEPENDS tfm_s_ns_bin
        DEPENDS ${TFM_S_LAYOUT}

    COMMAND ${Python3_EXECUTABLE} ${BL2_INSTALL_PATH}/scripts/wrapper/wrapper.py
        -v ${MCUBOOT_INSTALL_IMAGE_VERSION_S}
        --layout ${TFM_S_LAYOUT}
        -k ${MCUBOOT_INSTALL_KEY}
        --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
        --align ${MCUBOOT_ALIGN_VAL}
        --pad
        --pad-header
        -H ${BL2_HEADER_SIZE}
        -s ${MCUBOOT_INSTALL_SECURITY_COUNTER_S}
        -L ${MCUBOOT_ENC_KEY_LEN}
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
        $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
        $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_INSTALL_ENC_KEY}>
        $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns.bin
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
    )
endif()

add_custom_target(signed_images
    ALL
    DEPENDS tfm_s_ns_signed_bin
)
