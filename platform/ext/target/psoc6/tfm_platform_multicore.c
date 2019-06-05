/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/* -------------------------------------- Includes ----------------------------------- */
#include <stdio.h>
#include <string.h>

#include "cmsis.h"
#include "cmsis_compiler.h"

#include "cy_ipc_drv.h"
#include "cy_sysint.h"

#include "ns_ipc_config.h"
#include "tfm_platform_api.h"
#include "tfm_platform_multicore.h"
#include "tfm_peripherals_def.h"

enum tfm_platform_err_t tfm_platform_ns_ipc_init(void)
{
    Cy_IPC_Drv_SetInterruptMask(Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT),
                                0, IPC_RX_INT_MASK);
    return TFM_PLATFORM_ERR_SUCCESS;
}

enum tfm_platform_err_t tfm_platform_ns_ipc_wait_for_message(uint32_t message)
{
    uint32_t data = 0;
    uint32_t status = 0;

    while (1) {
        status = Cy_IPC_Drv_GetInterruptStatusMasked(
                            Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT));
        status >>= CY_IPC_NOTIFY_SHIFT;
        if (status & IPC_RX_INT_MASK) {
            Cy_IPC_Drv_ClearInterrupt(Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT),
                                      0, IPC_RX_INT_MASK);

            status = Cy_IPC_Drv_ReadMsgWord(Cy_IPC_Drv_GetIpcBaseAddress(IPC_RX_CHAN),
                                            &data);
            if (status != CY_IPC_DRV_SUCCESS) {
                 return TFM_PLATFORM_ERR_SYSTEM_ERROR;
            }

            Cy_IPC_Drv_ReleaseNotify(Cy_IPC_Drv_GetIpcBaseAddress(IPC_RX_CHAN),
                                     IPC_RX_RELEASE_MASK);
            if(data == message)
            {
                printf("ns: received 0x%x - OK\r\n", data);
                break;
            }

        }
    }
    return TFM_PLATFORM_ERR_SUCCESS;
}

enum tfm_platform_err_t tfm_platform_ns_ipc_send_message(uint32_t message)
{
    cy_en_ipcdrv_status_t status;
    status = Cy_IPC_Drv_SendMsgWord(Cy_IPC_Drv_GetIpcBaseAddress(IPC_TX_CHAN),
                                    IPC_TX_NOTIFY_MASK,
                                    message);
    if(status != CY_IPC_DRV_SUCCESS)
        return TFM_PLATFORM_ERR_SYSTEM_ERROR;
    else
        return TFM_PLATFORM_ERR_SUCCESS;
}

enum tfm_platform_err_t tfm_platform_ns_wait_for_s_cpu_ready(void)
{
    if (tfm_platform_ns_ipc_init() != TFM_PLATFORM_ERR_SUCCESS) {
        return TFM_PLATFORM_ERR_SYSTEM_ERROR;
    }
    if (tfm_platform_ns_ipc_wait_for_message(IPC_SYNC_MAGIC) !=
        TFM_PLATFORM_ERR_SUCCESS) {
        return TFM_PLATFORM_ERR_SYSTEM_ERROR;
    }
    if (tfm_platform_ns_ipc_send_message(~IPC_SYNC_MAGIC) !=
        TFM_PLATFORM_ERR_SUCCESS) {
        return TFM_PLATFORM_ERR_SYSTEM_ERROR;
    }
    return TFM_PLATFORM_ERR_SUCCESS;
}
