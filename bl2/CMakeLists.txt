#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.11)

project("Bootloader" VERSION 0.1.0 LANGUAGES C ASM)

#TODO don't hardcode
set(MCUBOOT_LOG_LEVEL "INFO")
set(MCUBOOT_SIGNATURE_TYPE "RSA")
set(MCUBOOT_SIGNATURE_KEY_LEN 2048)
set(PUBLIC_KEY_FORMAT "hash")
set(MCUBOOT_HW_KEY OFF)
set(MCUBOOT_UPGRADE_STRATEGY "OVERWRITE_ONLY")

set(BL2_KEY_S "${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/root-${MCUBOOT_SIGNATURE_TYPE}-${MCUBOOT_SIGNATURE_KEY_LEN}.pem" CACHE PATH "Path to key with which to sign secure binary")
set(BL2_KEY_NS "${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/root-${MCUBOOT_SIGNATURE_TYPE}-${MCUBOOT_SIGNATURE_KEY_LEN}_1.pem" CACHE PATH "Path to key with which to sign non-secure binary")

add_executable(bl2
    src/security_cnt.c
    src/boot_record.c
    src/flash_map.c
)

add_subdirectory(ext/mcuboot)

get_target_property(scatter_file  platform_bl2 PLATFORM_SCATTER)

target_sources(bl2
    PRIVATE
        $<TARGET_PROPERTY:platform_bl2,PLATFORM_STARTUP>
)

target_add_scatter_file(bl2 ${scatter_file})

target_include_directories(mcuboot
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

set_target_properties(bl2
    PROPERTIES
        SUFFIX ".axf"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

target_include_directories(bl2
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(bl2
    PRIVATE
        mcuboot
        platform_bl2
        tfm_boot_status
        mbedcrypto_bl2
)

target_compile_definitions(bl2
    PUBLIC
        BL2
        MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}
        $<$<BOOL:${MCUBOOT_HW_KEY}>:MCUBOOT_HW_KEY>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA_LEN=${MCUBOOT_SIGNATURE_KEY_LEN}>
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:MCUBOOT_OVERWRITE_ONLY>
)

#TODO this probably shouldn't be here
target_compile_definitions(platform_bl2
    PUBLIC
        BL2
        MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}
        $<$<BOOL:${MCUBOOT_HW_KEY}>:MCUBOOT_HW_KEY>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA>
        $<$<STREQUAL:${MCUBOOT_SIGNATURE_TYPE},RSA>:MCUBOOT_SIGN_RSA_LEN=${MCUBOOT_SIGNATURE_KEY_LEN}>
        $<$<STREQUAL:${MCUBOOT_UPGRADE_STRATEGY},OVERWRITE_ONLY>:MCUBOOT_OVERWRITE_ONLY>
)

add_convert_to_bin_target(bl2)

############################### IMAGE SIGNING ##################################

find_package(Python3)

file(WRITE ${CMAKE_CURRENT_BINARY_DIR}/lastVerNum.txt ${TFM_VERSION})

set(FLASH_AREA_NUM 0)
configure_file(src/signing_layout.c.in signing_layout_s.c @ONLY)

add_library(signing_layout_s OBJECT ${CMAKE_CURRENT_BINARY_DIR}/signing_layout_s.c)
target_compile_options(signing_layout_s
    PRIVATE
        -E
        -xc
)
target_compile_definitions(signing_layout_s
    PRIVATE
        $<$<BOOL:${BL2}>:BL2>
        $<$<BOOL:${MCUBOOT_IMAGE_NUMBER}>:MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}>
)
target_link_libraries(signing_layout_s
    PRIVATE
        platform_bl2
)

add_custom_target(tfm_s_signed_bin
    SOURCES tfm_s_signed.bin
)
add_custom_command(OUTPUT tfm_s_signed.bin
    DEPENDS $<TARGET_FILE_DIR:tfm_s>/tfm_s.bin
    DEPENDS tfm_s_bin signing_layout_s
    #Sign secure binary image with default public key in mcuboot folder
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/scripts/imgtool.py
        sign
        --layout $<TARGET_OBJECTS:signing_layout_s>
        -k ${BL2_KEY_S}
        --public-key-format ${PUBLIC_KEY_FORMAT}
        --align 1
        -H 0x400
        $<TARGET_FILE_DIR:tfm_s>/tfm_s.bin
        tfm_s_signed.bin
    COMMAND ${CMAKE_COMMAND} -E copy tfm_s_signed.bin $<TARGET_FILE_DIR:bl2>
)

if(NS)

    set(FLASH_AREA_NUM 1)
    configure_file(src/signing_layout.c.in signing_layout_ns.c @ONLY)

    add_library(signing_layout_ns OBJECT ${CMAKE_CURRENT_BINARY_DIR}/signing_layout_ns.c)
    target_compile_options(signing_layout_ns
        PRIVATE
            -E
            -xc
    )
    target_compile_definitions(signing_layout_ns
        PRIVATE
            $<$<BOOL:${BL2}>:BL2>
            $<$<BOOL:${MCUBOOT_IMAGE_NUMBER}>:MCUBOOT_IMAGE_NUMBER=${MCUBOOT_IMAGE_NUMBER}>
    )
    target_link_libraries(signing_layout_ns
        PRIVATE
            platform_bl2
    )

    add_custom_target(tfm_ns_signed_bin
        SOURCES tfm_ns_signed.bin
    )
    add_custom_command(OUTPUT tfm_ns_signed.bin
        DEPENDS $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS tfm_ns_bin signing_layout_ns
        #Sign non-secure binary image with default public key in mcuboot folder
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/scripts/imgtool.py
            sign
            --layout $<TARGET_OBJECTS:signing_layout_ns>
            -k ${BL2_KEY_S}
            --public-key-format ${PUBLIC_KEY_FORMAT}
            --align 1
            -H 0x400
            $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
            tfm_ns_signed.bin
        COMMAND ${CMAKE_COMMAND} -E copy tfm_ns_signed.bin $<TARGET_FILE_DIR:bl2>
    )

    add_custom_target(tfm_s_ns_signed_bin
        ALL
        SOURCES tfm_s_ns_signed.bin
    )
    add_custom_command(OUTPUT tfm_s_ns_signed.bin
        DEPENDS tfm_s_signed_bin $<TARGET_FILE_DIR:tfm_s>/tfm_s.bin
        DEPENDS tfm_ns_signed_bin $<TARGET_FILE_DIR:tfm_ns>/tfm_ns.bin
        DEPENDS signing_layout_s
        #Create concatenated binary image from the two independently signed binary file
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/scripts/assemble.py
             --layout $<TARGET_OBJECTS:signing_layout_s>
            -s $<TARGET_FILE_DIR:bl2>/tfm_s_signed.bin
            -n $<TARGET_FILE_DIR:bl2>/tfm_ns_signed.bin
            -o tfm_s_ns_signed.bin
        COMMAND ${CMAKE_COMMAND} -E copy tfm_s_ns_signed.bin $<TARGET_FILE_DIR:bl2>
    )
endif()

add_custom_target(signed_images
    ALL
    DEPENDS tfm_s_signed_bin
    DEPENDS $<$<BOOL:${NS}>:tfm_ns_signed_bin>
    DEPENDS $<$<BOOL:${NS}>:tfm_s_ns_signed_bin>
)

############################### BOOT HAL # #####################################

add_library(bl2_hal INTERFACE)

target_include_directories(bl2_hal
    INTERFACE
        include
)

############################### MBEDCRYPTO #####################################

cmake_policy(SET CMP0079 NEW)

set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(CMAKE_POLICY_DEFAULT_CMP0048 NEW)
set(ENABLE_TESTING OFF)
set(ENABLE_PROGRAMS OFF)
set(ENABLE_DOCS OFF)
set(INSTALL_MBEDTLS OFF)
set(INSTALL_MBEDTLS_HEADERS OFF)

# Current variables
set(mbedcrypto_static_target mbedcrypto_bl2)
set(mbedcrypto_lib_target mbedcrypto_lib_bl2)
# Future variables
set(lib_target lib_bl2)
set(mbedcrypto_target mbedcrypto_bl2)
set(mbedtls_target mbedtls_bl2)
set(mbedx509_target mbedx509_bl2)

add_subdirectory(${MBEDCRYPTO_PATH} ${CMAKE_CURRENT_BINARY_DIR}/mbedcrypto)

target_compile_definitions(mbedcrypto_bl2
    PUBLIC
    MBEDTLS_CONFIG_FILE="$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/ext/mcuboot/include/config-rsa.h>"
)
