#-------------------------------------------------------------------------------
# Copyright (c) 2020, Nordic Semiconductor ASA.
# Copyright (c) 2021, Laird Connectivity
# Copyright (c) 2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(NRF_PATH platform/ext/target/${TFM_PLATFORM}/..)
set(TFM_MBEDCRYPTO_PLATFORM_EXTRA_CONFIG_PATH ${CMAKE_SOURCE_DIR}/platform/include/mbedtls_nv_seed_config.h CACHE FILEPATH "Config to append to standard Mbed Crypto config, used by platforms to configure feature support")

include(${NRF_PATH}/common/bl5340/config.cmake)
