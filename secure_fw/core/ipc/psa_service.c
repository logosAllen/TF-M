/*
 * Copyright (c) 2018, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <inttypes.h>
#include <stdio.h>
#include "tfm_svc.h"
#include "psa_client.h"
#include "psa_service.h"

/* Secure Partition APIs; trigger SYSCALL always */
__attribute__((naked)) uint32_t psa_wait_any(uint32_t timeout)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_WAIT_ANY));
}

__attribute__((naked))
uint32_t psa_wait_interrupt(psa_signal_t signal_mask, uint32_t timeout)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_WAIT_INTERRUPT));
}

__attribute__((naked)) void psa_get(psa_signal_t signal, psa_msg_t *msg)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_GET));
}

__attribute__((naked)) int32_t psa_identity(psa_handle_t msg_handle)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_IDENTITY));
}

__attribute__((naked))
void psa_set_rhandle(psa_handle_t msg_handle, void *rhandle)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_SET_RHANDLE));
}

__attribute__((naked)) size_t psa_read(psa_handle_t msg_handle,
                                       uint32_t invec_idx,
                                       void *buffer, size_t num_bytes)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_READ));
}

__attribute__((naked)) size_t psa_skip(psa_handle_t msg_handle,
                                       uint32_t invec_idx, size_t num_bytes)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_SKIP));
}

__attribute__((naked)) void psa_write(psa_handle_t msg_handle,
                                      uint32_t outvec_idx,
                                      const void *buffer, size_t num_bytes)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_WRITE));
}

__attribute__((naked)) void psa_end(psa_handle_t msg_handle,
                                    psa_error_t retval)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_END));
}

__attribute__((naked)) void psa_notify(int32_t partition_id)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_NOTIFY));
}

__attribute__((naked)) void psa_clear(void)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_CLEAR));
}

__attribute__((naked)) void psa_eoi(psa_signal_t irq_signal)
{
    __ASM("SVC %0           \n"
          "BX LR            \n"
          : : "I" (TFM_SVC_PSA_EOI));
}
