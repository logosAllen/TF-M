#------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.15)
cmake_policy(SET CMP0079 NEW)

############################### IMAGE SIGNING ##################################

include(${IMAGE_SIGNING_INSTALL_PATH}/image_sign_config.cmake)

find_package(Python3)

add_custom_target(tfm_s_ns_bin
    SOURCES tfm_s_ns.bin
)
add_custom_command(OUTPUT tfm_s_ns.bin
    DEPENDS ${IMAGE_SIGNING_INSTALL_PATH}/bin/tfm_s.bin
    DEPENDS $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
    DEPENDS tfm_s_bin tfm_ns_bin
    DEPENDS signing_layout_s

    COMMAND ${Python3_EXECUTABLE} ${IMAGE_SIGNING_INSTALL_PATH}/scripts/assemble.py
        --layout ${IMAGE_SIGNING_INSTALL_PATH}/layout_files/signing_layout_s.o
        -s ${IMAGE_SIGNING_INSTALL_PATH}/bin/tfm_s.bin
        -n $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        -o tfm_s_ns.bin
    COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns.bin ${CMAKE_BINARY_DIR}/bin
)

set(FLASH_AREA_NUM 1)
set(IMAGE_TYPE "NS_IMAGE")
configure_file(${IMAGE_SIGNING_INSTALL_PATH}/layout_files/signing_layout.c.in signing_layout_ns.c @ONLY)

add_library(signing_layout_ns OBJECT ${CMAKE_CURRENT_BINARY_DIR}/signing_layout_ns.c)
target_compile_options(signing_layout_ns
    PRIVATE
        $<$<C_COMPILER_ID:GNU>:-E\;-xc>
        $<$<C_COMPILER_ID:ARMClang>:-E\;-xc>
        $<$<C_COMPILER_ID:IAR>:--preprocess=ns\;$<TARGET_OBJECTS:signing_layout_ns>>
)
target_compile_definitions(signing_layout_ns
    PRIVATE
        $<$<BOOL:${BL2}>:BL2>
        $<$<BOOL:${MCUBOOT_IMAGE_NUMBER}>:MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}>
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},DIRECT_XIP>:IMAGE_ROM_FIXED>
)
target_link_libraries(signing_layout_ns
    PRIVATE
        platform_ns
)

add_custom_target(tfm_ns_signed_bin
    SOURCES tfm_ns_signed.bin
)
add_custom_command(OUTPUT tfm_ns_signed.bin
    DEPENDS $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
    DEPENDS tfm_ns_bin signing_layout_ns
    WORKING_DIRECTORY ${MCUBOOT_PATH}/scripts

    #Sign non-secure binary image with provided secret key
    COMMAND ${Python3_EXECUTABLE} ${IMAGE_SIGNING_INSTALL_PATH}/scripts/wrapper/wrapper.py
        -v ${MCUBOOT_IMAGE_VERSION_NS}
        --layout $<TARGET_OBJECTS:signing_layout_ns>
        -k ${MCUBOOT_INSTALL_KEY_NS}
        --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
        --align 1
        --pad
        --pad-header
        -H ${BL2_HEADER_SIZE}
        -s ${MCUBOOT_SECURITY_COUNTER_NS}
        -L ${MCUBOOT_ENC_KEY_LEN_NS}
        -d \"\(0, ${MCUBOOT_NS_IMAGE_MIN_VER}\)\"
        $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
        $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_KEY_ENC}>
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
)

add_custom_target(tfm_s_ns_signed_bin
    SOURCES tfm_s_ns_signed.bin
)
if (MCUBOOT_IMAGE_NUMBER GREATER 1)
    add_custom_command(OUTPUT tfm_s_ns_signed.bin
        DEPENDS ${IMAGE_SIGNING_INSTALL_PATH}/bin/tfm_s.bin
        DEPENDS tfm_ns_signed_bin $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS ${IMAGE_SIGNING_INSTALL_PATH}/layout_files/signing_layout_s.o

        # Create concatenated binary image from the two independently signed
        # binary file. This only uses the local assemble.py script (not from
        # upstream mcuboot) because that script is geared towards zephyr
        # support
        COMMAND ${Python3_EXECUTABLE} ${IMAGE_SIGNING_INSTALL_PATH}/scripts/assemble.py
            --layout ${IMAGE_SIGNING_INSTALL_PATH}/layout_files/signing_layout_s.o
            -s ${IMAGE_SIGNING_INSTALL_PATH}/bin/tfm_s_signed.bin
            -n ${CMAKE_CURRENT_BINARY_DIR}/tfm_ns_signed.bin
            -o tfm_s_ns_signed.bin
        COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
    )
else()
    add_custom_command(OUTPUT tfm_s_ns_signed.bin
        WORKING_DIRECTORY ${MCUBOOT_PATH}/scripts
        DEPENDS tfm_s_ns_bin tfm_s_ns.bin
        DEPENDS signing_layout_s

    # Use the non-secure key to sign the combined image if FORWARD_PROT_MSG is set.
    # In such a configuration there is a subsystem with higher privileges controlling the
    # the boot process and current implementation requires to use the non-secure key here.
    COMMAND ${Python3_EXECUTABLE} ${IMAGE_SIGNING_INSTALL_PATH}/scripts/wrapper/wrapper.py
        -v ${MCUBOOT_IMAGE_VERSION_S}
        --layout ${IMAGE_SIGNING_INSTALL_PATH}/layout_files/signing_layout_s.o
        -k ${MCUBOOT_INSTALL_KEY}
        --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
        --align 1
        --pad
        --pad-header
        -H ${BL2_HEADER_SIZE}
        -s ${MCUBOOT_SECURITY_COUNTER_S}
        -L ${MCUBOOT_ENC_KEY_LEN_S}
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
        $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_KEY_ENC}>
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns.bin
        ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_BINARY_DIR}/tfm_s_ns_signed.bin ${CMAKE_BINARY_DIR}/bin
    )
endif()

add_custom_target(signed_images
    ALL
    DEPENDS tfm_s_ns_signed_bin
)
