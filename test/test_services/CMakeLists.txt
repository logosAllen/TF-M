#-------------------------------------------------------------------------------
# Copyright (c) 2020, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_subdirectory(tfm_core_test)
add_subdirectory(tfm_core_test_2)
add_subdirectory(tfm_ps_test_service)
add_subdirectory(tfm_secure_client_service)
add_subdirectory(tfm_secure_client_2)
if(TFM_PSA_API)
    add_subdirectory(tfm_ipc_service)
    add_subdirectory(tfm_ipc_client)
endif()
