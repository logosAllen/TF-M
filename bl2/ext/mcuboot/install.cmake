#-------------------------------------------------------------------------------
# Copyright (c) 2021-2022, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/scripts
        DESTINATION ${BL2_INSTALL_PATH})

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/signing/image_ns_signing.cmake
        DESTINATION ${BL2_INSTALL_PATH})

if(MCUBOOT_IMAGE_NUMBER EQUAL 1)
    get_filename_component(INSTALL_KEY_NAME ${MCUBOOT_KEY_S} NAME)
    set(MCUBOOT_INSTALL_KEY ${BL2_INSTALL_PATH}/keys/${INSTALL_KEY_NAME})
    install(FILES ${MCUBOOT_KEY_S}
            DESTINATION ${BL2_INSTALL_PATH}/keys)

    set(MCUBOOT_INSTALL_IMAGE_VERSION_S ${MCUBOOT_IMAGE_VERSION_S})
    set(MCUBOOT_INSTALL_SECURITY_COUNTER_S ${MCUBOOT_SECURITY_COUNTER_S})
endif()

get_filename_component(INSTALL_KEY_NS_NAME ${MCUBOOT_KEY_NS} NAME)
set(MCUBOOT_INSTALL_KEY_NS ${BL2_INSTALL_PATH}/keys/${INSTALL_KEY_NS_NAME})
install(FILES ${MCUBOOT_KEY_NS}
        DESTINATION ${BL2_INSTALL_PATH}/keys)

if(MCUBOOT_ENC_IMAGES)
    get_filename_component(INSTALL_ENC_KEY_NAME ${MCUBOOT_KEY_ENC} NAME)
    set(MCUBOOT_INSTALL_ENC_KEY ${BL2_INSTALL_PATH}/keys/${INSTALL_ENC_KEY_NAME})
    install(FILES ${MCUBOOT_KEY_ENC}
            DESTINATION ${BL2_INSTALL_PATH}/keys)
endif()

configure_file(${CMAKE_CURRENT_LIST_DIR}/config/mcuboot_secure_config.cmake.in
               ${CMAKE_BINARY_DIR}/bl2/mcuboot_secure_config.cmake @ONLY)

configure_file(${CMAKE_CURRENT_LIST_DIR}/config/mcuboot_ns_config.cmake.in
               ${CMAKE_BINARY_DIR}/bl2/mcuboot_ns_config.cmake @ONLY)

install(FILES ${CMAKE_BINARY_DIR}/bl2/mcuboot_ns_config.cmake
        DESTINATION ${BL2_INSTALL_PATH})

install(FILES $<TARGET_OBJECTS:signing_layout_s>
        DESTINATION ${BL2_INSTALL_PATH}/layout_files)

install(FILES $<TARGET_OBJECTS:signing_layout_ns>
        DESTINATION ${BL2_INSTALL_PATH}/layout_files)

if (NOT TFM_CODE_SHARING)
    configure_file(${CMAKE_CURRENT_LIST_DIR}/config/mcuboot_secure_config.cmake.in
                   ${CMAKE_BINARY_DIR}/bl2/mcuboot_secure_config.cmake @ONLY)

    install(FILES  ${CMAKE_BINARY_DIR}/bl2/mcuboot_secure_config.cmake
            DESTINATION ${BL2_INSTALL_PATH})

    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/mcuboot_config/mcuboot_config.h
            DESTINATION ${BL2_INSTALL_PATH}/mcuboot_config)

    install(FILES $<TARGET_OBJECTS:signing_layout_s>
            DESTINATION ${BL2_INSTALL_PATH}/layout_files)
endif()
