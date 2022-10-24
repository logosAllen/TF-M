/*
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_H__
#define __TFM_H__

#ifdef __cplusplus
extern "C" {
#endif


#ifdef PROJECT_CONFIG_HEADER_FILE
#include PROJECT_CONFIG_HEADER_FILE
#endif

/*
 * Platform defined header file for TF-M configs.
 * Path: platform/ext/target/${TFM_PLATFORM}/config_tfm_target.h
 */
#ifdef TFM_TARGET_CONFIG_HEADER_FILE
#include TFM_TARGET_CONFIG_HEADER_FILE
#endif


#ifdef __cplusplus
}
#endif

#endif /* __TFM_H__ */
