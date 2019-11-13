/*
 * Copyright (c) 2018-2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __TFM_PLAT_NS_H__
#define __TFM_PLAT_NS_H__

#include <stdint.h>
#ifdef TFM_MULTI_CORE_TOPOLOGY
#include "tfm_mailbox.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Platform peripherals and devices initialization.
 *
 * \return  ARM_DRIVER_OK if the initialization succeeds
*/
int32_t tfm_ns_platform_init(void);

#ifdef TFM_MULTI_CORE_TOPOLOGY
__attribute__((weak))
const void *tfm_ns_mailbox_get_task_handle(void)
{
    return NULL;
}

__attribute__((weak))
void tfm_ns_mailbox_hal_enter_critical_isr(void)
{
}

__attribute__((weak))
void tfm_ns_mailbox_hal_exit_critical_isr(void)
{
}

__attribute__((weak))
void tfm_ns_mailbox_hal_wait_reply(mailbox_msg_handle_t handle)
{
    (void)handle;
}
#endif

#ifdef __cplusplus
}
#endif

#endif /* __TFM_PLAT_NS_H__ */
