/*
 *  Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 *  SPDX-License-Identifier: Apache-2.0
 */

#ifndef __SECURITY_CNT_H__
#define __SECURITY_CNT_H__

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * Initialises the security counter.
 *
 * @return                  0 on success; nonzero on failure.
 */
int32_t security_counter_init(void);

/**
 * Reads the value of the security counter.
 *
 * @param security_cnt      Pointer to store the security counter value.
 *
 * @return                  0 on success; nonzero on failure.
 */
int32_t security_counter_get(uint32_t *security_cnt);

/**
 * Updates the security counter with an image's security counter value
 * if that is greater.
 *
 * @param img_security_cnt  New security counter value.
 *
 * @return                  0 on success; nonzero on failure.
 */
int32_t security_counter_update(uint32_t img_security_cnt);

#ifdef __cplusplus
}
#endif

#endif /* __SECURITY_CNT_H__ */
