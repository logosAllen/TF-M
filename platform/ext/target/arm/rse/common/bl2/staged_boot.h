/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __STAGED_BOOT_H__
#define __STAGED_BOOT_H__

#include <stdint.h>

/**
 * \brief               Staged boot initialisation
 *
 * \return              0 if success, non-zero otherwise
 */
int32_t staged_boot_init(void);

#endif /* __STAGED_BOOT_H__ */
