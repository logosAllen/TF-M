/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_SPM_HAL_EXTEND_H_
#define __TFM_SPM_HAL_EXTEND_H_

#include <stdint.h>

/**
 * \brief Security lifecycle of the device
 */
enum tfm_spm_security_lifecycle_t {
    ASSEMBLY = 0,
    PROVISONING,
    PROVISIONED,
    CONSTRAINED_DEBUG,
    UNCONSTRAINED_DEBUG,
};

#endif /* __TFM_SPM_HAL_EXTEND_H_ */
