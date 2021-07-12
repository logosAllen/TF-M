#-------------------------------------------------------------------------------
# Copyright (c) 2020-2021, Arm Limited. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(TFM_MBEDCRYPTO_PLATFORM_EXTRA_CONFIG_PATH ${CMAKE_SOURCE_DIR}/platform/include/mbedtls_nv_seed_config.h CACHE FILEPATH "Config to append to standard Mbed Crypto config, used by platforms to configure feature support")
