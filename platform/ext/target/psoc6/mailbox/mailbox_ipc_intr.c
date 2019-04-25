/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>

#include "cmsis.h"
#include "cmsis_compiler.h"

#include "cy_ipc_drv.h"
#include "spe_ipc_config.h"
#include "platform_mailbox.h"

__STATIC_INLINE void tfm_trigger_pendsv(void)
{
    SCB->ICSR = SCB_ICSR_PENDSVSET_Msk;
}

int32_t mailbox_clear_intr(void)
{
    uint32_t status = 0;

    status = Cy_IPC_Drv_GetInterruptStatusMasked(
                            Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT));
    status >>= CY_IPC_NOTIFY_SHIFT;
    if ((status & IPC_RX_INT_MASK) == 0)
        return -1;

    Cy_IPC_Drv_ClearInterrupt(Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT),
                              0, IPC_RX_INT_MASK);

    return 0;
}

void PSA_Client_Call_IRQHandler(void)
{
    int32_t ret;
    uint32_t magic = 0x0;

    ret = mailbox_clear_intr();
    if (ret)
        return;

    platform_mailbox_fetch_msg_data(&magic);
    if (magic == PSA_CLIENT_CALL_REQ_MAGIC) {
        tfm_trigger_pendsv();
    }
}
