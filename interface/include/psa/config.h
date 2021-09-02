/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* This file "psa/config.h" configs the related preprocessors. */

#ifndef __PSA_CONFIG_H__
#define __PSA_CONFIG_H__

#ifdef NO_CROSS_BOUNDARY_CALL
#define NO_CROSS(fn)            fn ## _direct
#define psa_framework_version   NO_CROSS(psa_framework_version)
#define psa_version             NO_CROSS(psa_version)
#define psa_connect             NO_CROSS(psa_connect)
#define psa_call                NO_CROSS(psa_call)
#define psa_close               NO_CROSS(psa_close)
#define psa_wait                NO_CROSS(psa_wait)
#define psa_get                 NO_CROSS(psa_get)
#define psa_set_rhandle         NO_CROSS(psa_set_rhandle)
#define psa_read                NO_CROSS(psa_read)
#define psa_skip                NO_CROSS(psa_skip)
#define psa_write               NO_CROSS(psa_write)
#define psa_reply               NO_CROSS(psa_reply)
#define psa_notify              NO_CROSS(psa_notify)
#define psa_clear               NO_CROSS(psa_clear)
#define psa_eoi                 NO_CROSS(psa_eoi)
#define psa_panic               NO_CROSS(psa_panic)
#define psa_irq_enable          NO_CROSS(psa_irq_enable)
#define psa_irq_disable         NO_CROSS(psa_irq_disable)
#define psa_reset_signal        NO_CROSS(psa_reset_signal)
#endif

#endif /* __PSA_CONFIG_H__ */
