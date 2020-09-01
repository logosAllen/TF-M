/*
 * Copyright (c) 2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __ISOLATION_H__
#define __ISOLATION_H__

#define ISOLATION_IDX_VENEER         0 /* Veneer region */
#define ISOLATION_IDX_CODE           1 /* All codes */
#define ISOLATION_IDX_RODATA         2 /* All RO data */
#if TFM_LVL == 1
#define ISOLATION_IDX_RW_DATA        3 /* All RW data */
#elif TFM_LVL == 2
#define ISOLATION_IDX_PRIV_DATA      3 /* RW data with privileged access only */
#define ISOLATION_IDX_UNPRIV_DATA     4 /* RW data with unprivileged access */
#else
#error TFM_LVL 3 is not supported yet!
#endif

#endif /* __ISOLATION_H__ */