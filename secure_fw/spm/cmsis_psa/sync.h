/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __M_SYNC_H__
#define __M_SYNC_H__

/* One public Critical-section instance initially. */

void cs_lock(void);
void cs_unlock(void);

#endif /* __M_SYNC_H__ */
