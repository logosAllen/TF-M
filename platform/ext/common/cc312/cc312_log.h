/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_CC312_LOG_H__
#define __TFM_CC312_LOG_H__

#include "inttypes.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

void CC_PalLog(int level, const char* format, ...);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* __TFM_CC312_LOG_H__ */
