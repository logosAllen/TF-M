/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 * Copyright (c) 2019, Cypress Semiconductor Corporation. All rights reserved
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/* -------------------------------------- Includes ----------------------------------- */
#include <limits.h>
#include <string.h>

#include "cmsis_compiler.h"

#include "cy_ipc_drv.h"
#include "cy_sysint.h"
#include "cy_ipc_sema.h"

#include "ns_ipc_config.h"
#include "os_wrapper/thread.h"
#include "tfm_ns_mailbox.h"
#include "platform_multicore.h"

#define REPLY_THREAD_PRIORITY      32
#define REPLY_EVENT_FLAG           0x1

static void *reply_thread_handle = NULL;

/* -------------------------------------- HAL API ------------------------------------ */

static void mailbox_ipc_init(void)
{
    Cy_IPC_Drv_SetInterruptMask(Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT),
                                0, IPC_RX_INT_MASK);
}

static void mailbox_ipc_config(void)
{
    NVIC_SetPriority(PSA_CLIENT_REPLY_NVIC_IRQn, PSA_CLIENT_REPLY_IRQ_PRIORITY);

    NVIC_EnableIRQ(PSA_CLIENT_REPLY_NVIC_IRQn);
}

int32_t mailbox_notify_peer(void)
{
    cy_en_ipcdrv_status_t status;

    status = Cy_IPC_Drv_SendMsgWord(Cy_IPC_Drv_GetIpcBaseAddress(IPC_TX_CHAN),
                                    IPC_TX_NOTIFY_MASK,
                                    PSA_CLIENT_CALL_REQ_MAGIC);

    if (status == CY_IPC_DRV_SUCCESS) {
        return MAILBOX_SUCCESS;
    } else {
        return MAILBOX_CHAN_BUSY;
    }
}

static int32_t mailbox_sema_init(void)
{
    /* semaphore data */
    static uint32_t tfm_sema;

    if (Cy_IPC_Sema_Init(PLATFORM_MAILBOX_IPC_CHAN_SEMA,
                         sizeof(tfm_sema) * CHAR_BIT,
                         &tfm_sema) != CY_IPC_SEMA_SUCCESS) {
        return PLATFORM_MAILBOX_INIT_ERROR;
    }
    return PLATFORM_MAILBOX_SUCCESS;
}

void mailbox_wait_reply(mailbox_msg_handle_t handle)
{
    void *task_handle = os_wrapper_thread_get_handle();

    mailbox_set_msg_owner(handle, task_handle);

    os_wrapper_thread_wait_flag((uint32_t)handle, OS_WRAPPER_WAIT_FOREVER);
}

static void reply_dispatch_thread(void *queue)
{
    mailbox_msg_handle_t handle;
    void *thread_handle;

    while (1) {
        while (1) {
            handle = mailbox_fetch_replied_msg_handle();
            if (handle == MAILBOX_MSG_NULL_HANDLE) {
                break;
            }

            thread_handle = mailbox_get_msg_owner(handle);
            os_wrapper_thread_set_flag(thread_handle, (uint32_t)handle);
        }

        os_wrapper_thread_wait_flag(REPLY_EVENT_FLAG, OS_WRAPPER_WAIT_FOREVER);
    }
}

int32_t mailbox_hal_init(struct ns_mailbox_queue_t *queue)
{
    uint32_t stage;

    if (!queue) {
        return MAILBOX_INVAL_PARAMS;
    }

    /* Init semaphores used for critical sections */
    if (mailbox_sema_init() != PLATFORM_MAILBOX_SUCCESS)
        return MAILBOX_INIT_ERROR;

    /*
     * FIXME
     * Further verification of mailbox queue address may be required according
     * to diverse NSPE implementations.
     */

    mailbox_ipc_init();

    /*
     * Wait until SPE mailbox library is ready to receive NSPE mailbox queue
     * address.
     */
    while (1) {
        platform_mailbox_wait_for_notify();

        platform_mailbox_fetch_msg_data(&stage);
        if  (stage == NS_MAILBOX_INIT_ENABLE) {
            break;
        }
    }

    /* Send out the address */
    platform_mailbox_send_msg_ptr(queue);

    /* Wait until SPE mailbox service is ready */
    while (1) {
        platform_mailbox_wait_for_notify();

        platform_mailbox_fetch_msg_data(&stage);
        if  (stage == S_MAILBOX_READY) {
            break;
        }
    }

    /*
     * Create a thread to dispatch the replies from SPE and wake up the
     * correspoding sleeping caller threads
     */
    reply_thread_handle = os_wrapper_thread_new("Mailbox Reply Dispatch Thread",
                                                OS_WRAPPER_DEFAULT_STACK_SIZE,
                                                reply_dispatch_thread, queue,
                                                REPLY_THREAD_PRIORITY);

    mailbox_ipc_config();

    return MAILBOX_SUCCESS;
}

void mailbox_enter_critical(void)
{
    while (Cy_IPC_Sema_Set(MAILBOX_SEMAPHORE_NUM, false) !=
           CY_IPC_SEMA_SUCCESS) {
    }
}

void mailbox_exit_critical(void)
{
    while (Cy_IPC_Sema_Clear(MAILBOX_SEMAPHORE_NUM, false) !=
           CY_IPC_SEMA_SUCCESS) {
    }
}

static bool mailbox_clear_intr(void)
{
    uint32_t status;

    status = Cy_IPC_Drv_GetInterruptStatusMasked(
                            Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT));
    status >>= CY_IPC_NOTIFY_SHIFT;
    if ((status & IPC_RX_INT_MASK) == 0) {
        return false;
    }

    Cy_IPC_Drv_ClearInterrupt(Cy_IPC_Drv_GetIntrBaseAddr(IPC_RX_INTR_STRUCT),
                              0, IPC_RX_INT_MASK);
    return true;
}

void cpuss_interrupts_ipc_5_IRQHandler(void)
{
    uint32_t magic;

    if (!mailbox_clear_intr())
        return;

    platform_mailbox_fetch_msg_data(&magic);
    if (magic == PSA_CLIENT_CALL_REPLY_MAGIC) {
        /* Trigger reply dispatch thread to handle the replied message */
        os_wrapper_thread_set_flag_isr(reply_thread_handle, REPLY_EVENT_FLAG);
    }
}
