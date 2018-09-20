/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __UTILS_H__
#define __UTILS_H__

/* Memory functions */
void *memset_m(void *dst, uint8_t c, size_t size);
void *memcpy_m(void *dst, const void *src, size_t size);

/* Let's panic */
void panic(void);

#define ASSERT(cond) {if(!(cond)) \
                          printf("Assert:%s:%d", __FUNCTION__, __LINE__);}

#endif
