#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)

find_package(Python3)

# This CMake script is installed by TF-M for signing and combining images.

# SPE_INSTALL_DIR stores the path of TF-M install folder.
# This image_signing.cmake is installed under ${SPE_INSTALL_DIR}/image_signing by default.
# This path variable is used in default_image_signing() below. It SHALL not be used outside
# this file.
set(SPE_INSTALL_DIR    ${CMAKE_CURRENT_LIST_DIR}/../)

# Default image signing
#
# Arguments:
#   [in]  NS_TARGET        - the NS target to generate NS binary. It should be the same one used in
#                            scatter file setting via toolchain.
#   [in]  binary_dir       - Optional. If `binary_dir` is specified, binaries will be eventually
#                            output to `binary_dir`. Otherwise, binaries will be output to
#                            ${CMAKE_BUILD_DIR}/bin by default.
function(default_image_signing NS_TARGET)

    if(NOT BL2 OR NOT PLATFORM_DEFAULT_IMAGE_SIGNING)
        message(FATAL_ERROR
            " Default image signing is only supported when BL2 and PLATFORM_DEFAULT_IMAGE_SIGNING are both selected\n"
            " Current config flags:\n"
            "   - BL2=${BL2}\n"
            "   - PLATFORM_DEFAULT_IMAGE_SIGNING=${PLATFORM_DEFAULT_IMAGE_SIGNING}")
    endif()

    if(NOT TARGET ${NS_TARGET})
        message(FATAL_ERROR "NS target ${NS_TARGET} is not created yet")
    endif()

    set(BINARY_DIR ${ARGN})
    list(LENGTH BINARY_DIR nr_extra_arg)
    if(nr_extra_arg GREATER 1)
        message(FATAL_ERROR
            " Too many arguments.\n"
            " Usage of default_image_signing():\n"
            "     default_image_signing(<NS target name>, [binary output dir])")
    endif()
    # Output binaries to ${CMAKE_BINARY_DIR}/bin by default if NS doesn't specify it.
    if(nr_extra_arg EQUAL 0)
        set(BINARY_DIR "${CMAKE_BINARY_DIR}/bin")
    endif()

    add_custom_target(tfm_s_ns_signed_bin
        ALL
        SOURCES tfm_s_ns_signed.bin
    )

    if (MCUBOOT_IMAGE_NUMBER GREATER 1)

        add_custom_target(tfm_ns_signed_bin
            SOURCES tfm_ns_signed.bin
        )
        add_custom_command(OUTPUT tfm_ns_signed.bin
            DEPENDS ${NS_TARGET}_bin $<TARGET_FILE_DIR:${NS_TARGET}>/${NS_TARGET}.bin
            DEPENDS $<IF:$<BOOL:${MCUBOOT_GENERATE_SIGNING_KEYPAIR}>,generated_private_key,>
            DEPENDS ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_ns.o
            WORKING_DIRECTORY ${SPE_INSTALL_DIR}/image_signing/scripts

            #Sign non-secure binary image with provided secret key
            COMMAND ${Python3_EXECUTABLE} ${SPE_INSTALL_DIR}/image_signing/scripts/wrapper/wrapper.py
                --version ${MCUBOOT_IMAGE_VERSION_NS}
                --layout ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_ns.o
                --key ${SPE_INSTALL_DIR}/image_signing/keys/image_ns_signing_private_key.pem
                --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
                --align ${MCUBOOT_ALIGN_VAL}
                --pad
                --pad-header
                -H ${BL2_HEADER_SIZE}
                -s ${MCUBOOT_SECURITY_COUNTER_NS}
                -L ${MCUBOOT_ENC_KEY_LEN}
                -d \"\(0, ${MCUBOOT_S_IMAGE_MIN_VER}\)\"
                $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
                $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
                $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${CMAKE_CURRENT_SOURCE_DIR}/image_signing/keys/image_enc_key.pem>
                $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
                $<TARGET_FILE_DIR:${NS_TARGET}>/${NS_TARGET}.bin
                tfm_ns_signed.bin
            COMMAND ${CMAKE_COMMAND} -E copy tfm_ns_signed.bin ${BINARY_DIR}
        )

        # Create concatenated binary image from the two independently signed
        # binary file. This only uses the local assemble.py script (not from
        # upstream mcuboot) because that script is geared towards zephyr
        # support
        add_custom_command(OUTPUT tfm_s_ns_signed.bin
            DEPENDS ${SPE_INSTALL_DIR}/bin/tfm_s_signed.bin
            DEPENDS tfm_ns_signed_bin tfm_ns_signed.bin
            DEPENDS ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s.o
            WORKING_DIRECTORY ${SPE_INSTALL_DIR}/image_signing/scripts

            COMMAND ${Python3_EXECUTABLE} ${SPE_INSTALL_DIR}/image_signing/scripts/assemble.py
                --layout ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s.o
                --secure ${SPE_INSTALL_DIR}/bin/tfm_s_signed.bin
                --non_secure tfm_ns_signed.bin
                --output tfm_s_ns_signed.bin
            COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns_signed.bin ${BINARY_DIR}
        )
    else()
        add_custom_target(tfm_s_ns_bin
            SOURCES tfm_s_ns.bin
        )
        add_custom_command(OUTPUT tfm_s_ns.bin
            DEPENDS ${SPE_INSTALL_DIR}/bin/tfm_s.bin
            DEPENDS ${NS_TARGET}_bin $<TARGET_FILE_DIR:${NS_TARGET}>/${NS_TARGET}.bin
            DEPENDS ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s_ns.o
            WORKING_DIRECTORY ${SPE_INSTALL_DIR}/image_signing/scripts

            # concatenate S + NS binaries into tfm_s_ns.bin
            COMMAND ${Python3_EXECUTABLE} ${SPE_INSTALL_DIR}/image_signing/scripts/assemble.py
                --layout ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s_ns.o
                --secure ${SPE_INSTALL_DIR}/bin/tfm_s.bin
                --non_secure $<TARGET_FILE_DIR:${NS_TARGET}>/${NS_TARGET}.bin
                --output tfm_s_ns.bin
            COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns.bin ${${BINARY_DIR}}
        )

        add_custom_command(OUTPUT tfm_s_ns_signed.bin
            DEPENDS tfm_s_ns_bin tfm_s_ns.bin
            DEPENDS ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s_ns.o
            DEPENDS $<IF:$<BOOL:${MCUBOOT_GENERATE_SIGNING_KEYPAIR}>,generated_private_key,>
            WORKING_DIRECTORY ${SPE_INSTALL_DIR}/image_signing/scripts

            # sign the combined tfm_s_ns.bin file
            COMMAND ${Python3_EXECUTABLE}
                ${SPE_INSTALL_DIR}/image_signing/scripts/wrapper/wrapper.py
                --version ${MCUBOOT_IMAGE_VERSION_S}
                --layout ${SPE_INSTALL_DIR}/image_signing/layout_files/signing_layout_s_ns.o
                --key ${SPE_INSTALL_DIR}/image_signing/keys/image_s_signing_private_key.pem
                --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
                --align ${MCUBOOT_ALIGN_VAL}
                --pad
                --pad-header
                -H ${BL2_HEADER_SIZE}
                -s ${MCUBOOT_SECURITY_COUNTER_S}
                -L ${MCUBOOT_ENC_KEY_LEN}
                $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
                $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
                $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${CMAKE_CURRENT_SOURCE_DIR}/image_signing/keys/image_enc_key.pem>
                $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
                tfm_s_ns.bin
                tfm_s_ns_signed.bin
            COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns_signed.bin ${BINARY_DIR}
        )
    endif()
endfunction()
