#-------------------------------------------------------------------------------
# Copyright (c) 2023, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if(NOT TFM_NS_REG_TEST)
    return()
endif()

install(FILES       ${CMAKE_SOURCE_DIR}/secure_fw/include/config_tfm.h
        DESTINATION ${INSTALL_CONFIG_DIR})

if(TEST_NS_ATTESTATION)
    install(DIRECTORY   ${CMAKE_SOURCE_DIR}/secure_fw/partitions/initial_attestation
            DESTINATION ${TFM_INSTALL_PATH}/test
            FILES_MATCHING PATTERN "*.h")
    install(FILES       ${CMAKE_SOURCE_DIR}/secure_fw/spm/include/boot/tfm_boot_status.h
            DESTINATION ${TFM_INSTALL_PATH}/test/initial_attestation)
endif()
