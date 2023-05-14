#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.15)

# This CMake script is prepard by TF-M for building the non-secure side
# application and not used in secure build a tree being for export only.
# This file is renamed to spe/CMakeList.txt during installation phase

# These options are temporary hardcoded. Need a mechanism for
set(TFM_VERSION "1.8.0+1234123")
set(MCUBOOT_MEASURED_BOOT ON)

set(MCUBOOT_KEY_S    "${CMAKE_CURRENT_SOURCE_DIR}/image_signing/keys/root-RSA-3072.pem" CACHE FILEPATH "Path to key with which to sign secure binary")
set(MCUBOOT_KEY_NS   "${CMAKE_CURRENT_SOURCE_DIR}/image_signing/keys/root-RSA-3072_1.pem" CACHE FILEPATH "Path to key with which to sign non-secure binary")

include(mcuboot_default_config.cmake)

add_library(spe)

file(GLOB spe_sources "interface/src/*.c")

target_sources(spe
    PRIVATE
        ${spe_sources}
)

target_include_directories(spe
    PUBLIC
        interface/include
)

add_subdirectory(platform)

target_link_libraries(spe platform_ns)
target_link_libraries(spe ${CMAKE_CURRENT_SOURCE_DIR}/interface/lib/s_veneers.o)

target_add_scatter_file()

set(bin_dir ${CMAKE_BINARY_DIR})

add_custom_target(tfm_ns_binaries
    DEPENDS tfm_ns
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:tfm_ns> ${bin_dir}/tfm_ns.bin
    COMMAND ${CMAKE_OBJCOPY} -O elf32-littlearm $<TARGET_FILE:tfm_ns>  ${bin_dir}/tfm_ns.elf
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:tfm_ns> ${bin_dir}/tfm_ns.hex

    #Sign non-secure binary image with provided secret key
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/scripts/wrapper/wrapper.py
        -v ${MCUBOOT_IMAGE_VERSION_NS}
        --layout ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/layout_files/signing_layout_ns.o
        -k ${MCUBOOT_KEY_NS}
        --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
        --align ${MCUBOOT_ALIGN_VAL}
        --pad
        --pad-header
        -H ${BL2_HEADER_SIZE}
        -s ${MCUBOOT_SECURITY_COUNTER_NS}
        -L ${MCUBOOT_ENC_KEY_LEN}
        -d \"\(0, ${MCUBOOT_S_IMAGE_MIN_VER}\)\"
        ${bin_dir}/tfm_ns.bin
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
        $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
        $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_KEY_ENC}>
        $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
        ${bin_dir}/tfm_ns_signed.bin
)


if (MCUBOOT_IMAGE_NUMBER GREATER 1)

    add_custom_target(tfm_app_binaries
        DEPENDS tfm_ns_binaries

        # Create concatenated binary image from the two independently signed
        # binary file. This only uses the local assemble.py script (not from
        # upstream mcuboot) because that script is geared towards zephyr
        # support
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/scripts/assemble.py
            --layout ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/layout_files/signing_layout_s.o
            --secure ${CMAKE_CURRENT_SOURCE_DIR}/outputs/tfm_s_signed.bin
            --non_secure ${bin_dir}/tfm_ns_signed.bin
            --output ${bin_dir}/tfm_s_ns_signed.bin
        # merge bootloader and application into Hex image for upload
        COMMAND srec_cat ${CMAKE_CURRENT_SOURCE_DIR}/outputs/bl2.bin -Binary -offset 0xA000000
            ${bin_dir}/tfm_s_ns_signed.bin -Binary -offset 0xA020000
            -o ${bin_dir}/tfm.hex -Intel
    )
else()
    add_custom_target(tfm_app_binaries
        DEPENDS tfm_ns_binaries

        # concatenate S + NS binaries into tfm_s_ns.bin
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/scripts/assemble.py
            --layout ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/layout_files/signing_layout_s.o
            --secure ${CMAKE_CURRENT_SOURCE_DIR}/outputs/tfm_s.bin
            --non_secure ${bin_dir}/tfm_ns.bin
            --output ${bin_dir}/tfm_s_ns.bin

        # sign the combined tfm_s_ns.bin file
        COMMAND ${Python3_EXECUTABLE}
            ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/scripts/wrapper/wrapper.py
            -v ${MCUBOOT_IMAGE_VERSION_S}
            --layout ${CMAKE_CURRENT_SOURCE_DIR}/image_signing/layout_files/signing_layout_s.o
            -k ${MCUBOOT_KEY_S}
            --public-key-format $<IF:$<BOOL:${MCUBOOT_HW_KEY}>,full,hash>
            --align ${MCUBOOT_ALIGN_VAL}
            --pad
            --pad-header
            -H ${BL2_HEADER_SIZE}
            -s ${MCUBOOT_SECURITY_COUNTER_S}
            -L ${MCUBOOT_ENC_KEY_LEN}
            $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:--overwrite-only>
            $<$<BOOL:${MCUBOOT_CONFIRM_IMAGE}>:--confirm>
            $<$<BOOL:${MCUBOOT_ENC_IMAGES}>:-E${MCUBOOT_KEY_ENC}>
            $<$<BOOL:${MCUBOOT_MEASURED_BOOT}>:--measured-boot-record>
            ${bin_dir}/tfm_s_ns.bin
            ${bin_dir}/tfm_s_ns_signed.bin
    )
endif()

