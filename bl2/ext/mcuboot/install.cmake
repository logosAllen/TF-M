#-------------------------------------------------------------------------------
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/scripts
        DESTINATION ${IMAGE_SIGNING_INSTALL_PATH})

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/image_signing_assemble.cmake
        DESTINATION ${IMAGE_SIGNING_INSTALL_PATH})

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/signing_layout.c.in
        DESTINATION ${IMAGE_SIGNING_INSTALL_PATH}/layout_files)

if(MCUBOOT_IMAGE_NUMBER EQUAL 1)
    if(FORWARD_PROT_MSG)
        set(INSTALL_KEY ${MCUBOOT_KEY_NS})
    else()
        set(INSTALL_KEY ${MCUBOOT_KEY_S})
    endif()

    get_filename_component(INSTALL_KEY_NAME ${INSTALL_KEY} NAME)
    set(MCUBOOT_INSTALL_KEY ${IMAGE_SIGNING_INSTALL_PATH}/keys/${INSTALL_KEY_NAME})
    install(FILES ${INSTALL_KEY}
            DESTINATION ${IMAGE_SIGNING_INSTALL_PATH}/keys)
endif()

get_filename_component(INSTALL_KEY_NS_NAME ${MCUBOOT_KEY_NS} NAME)
set(MCUBOOT_INSTALL_KEY_NS ${IMAGE_SIGNING_INSTALL_PATH}/keys/${INSTALL_KEY_NS_NAME})
install(FILES ${MCUBOOT_KEY_NS}
        DESTINATION ${IMAGE_SIGNING_INSTALL_PATH}/keys)

if(MCUBOOT_ENC_IMAGES)
    get_filename_component(INSTALL_KEY_ENC_NAME ${MCUBOOT_KEY_ENC} NAME)
    set(MCUBOOT_INSTALL_KEY_ENC ${IMAGE_SIGNING_INSTALL_PATH}/keys/${INSTALL_KEY_ENC_NAME})
    install(FILES ${MCUBOOT_KEY_ENC}
            DESTINATION ${IMAGE_SIGNING_INSTALL_PATH}/keys)
endif()

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/image_sign_config.cmake.in
               ${IMAGE_SIGNING_INSTALL_PATH}/image_sign_config.cmake @ONLY)

if (NOT TFM_CODE_SHARING)
    install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/mcuboot_config
            DESTINATION ${CMAKE_BINARY_DIR}/install/ext/mcuboot/)
endif()
