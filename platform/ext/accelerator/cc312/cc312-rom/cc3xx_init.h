/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_INIT_H
#define CC3XX_INIT_H

#include "cc3xx_error.h"
#include "cc3xx_dev.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

cc3xx_err_t cc3xx_init(struct cc3xx_dev_t *dev);
cc3xx_err_t cc3xx_finish(struct cc3xx_dev_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_INIT_H */
