/*
 * Copyright (c) 2017-2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "region.h"
#include "spm_ipc.h"
#include "tfm_api.h"
#include "tfm_arch.h"
#include "tfm_core_trustzone.h"
#include "tfm_svcalls.h"
#include "utilities.h"
#include "tfm/tfm_core_svc.h"
#include "ffm/tfm_boot_data.h"
#include "ffm/psa_client_service_apis.h"
#include "tfm_hal_spm_logdev.h"

/* The section names come from the scatter file */
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
REGION_DECLARE(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit);

#ifdef PLATFORM_SVC_HANDLERS
extern int32_t platform_svc_handlers(uint8_t svc_num,
                                     uint32_t *ctx, uint32_t lr);
#endif

uint32_t tfm_core_svc_handler(uint32_t *msp, uint32_t *psp, uint32_t exc_return)
{
    uint8_t svc_number = TFM_SVC_PSA_FRAMEWORK_VERSION;
    uint32_t *svc_args = msp;
    bool ns_caller = false;
    struct partition_t *partition = NULL;
    uint32_t veneer_base =
        (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Base);
    uint32_t veneer_limit =
        (uint32_t)&REGION_NAME(Image$$, TFM_UNPRIV_CODE, $$RO$$Limit);

    if ((exc_return & EXC_RETURN_MODE) && (exc_return & EXC_RETURN_SPSEL)) {
        /* Use PSP when both EXC_RETURN.MODE and EXC_RETURN.SPSEL are set */
        svc_args = psp;
    } else {
        svc_args = msp;
    }

    /*
     * Stack contains:
     * r0, r1, r2, r3, r12, r14 (lr), the return address and xPSR
     * First argument (r0) is svc_args[0]
     */
    if (is_return_secure_stack(exc_return)) {
        /* SV called directly from secure context. Check instruction for
         * svc_number
         */
        svc_number = ((uint8_t *)svc_args[6])[-2];
    } else {
        /* Secure SV executing with NS return.
         * NS cannot directly trigger S SVC so this should not happen. This is
         * an unrecoverable error.
         */
        tfm_core_panic();
    }

    if ((!(exc_return & EXC_RETURN_MODE))
                                     && (svc_number > TFM_SVC_NUMBER_DIVIDER)) {
        /* Calling SVC from Handler Mode with invalid number */
        tfm_core_panic();
    }

    if (svc_number != TFM_SVC_HANDLER_MODE) {
        /*
        * The caller security attribute detection bases on LR of state context.
        * However, if SP calls PSA APIs based on its customized SVC, the LR may be
        * occupied by general purpose value while calling SVC.
        * Check if caller comes from non-secure: return address (ctx[6]) is belongs
        * to veneer section, and the bit0 of LR (ctx[5]) is zero.
        */
        if (svc_args[6] >= veneer_base && svc_args[6] < veneer_limit &&
            !(svc_args[5] & TFM_VENEER_LR_BIT0_MASK)) {
            ns_caller = true;
        }

        partition = tfm_spm_get_running_partition();
        if (!partition) {
            tfm_core_panic();
        }

        tfm_spm_validate_caller(partition, svc_args, exc_return, ns_caller);
    }

    switch (svc_number) {
    case TFM_SVC_HANDLER_MODE:
        tfm_arch_clear_fp_status();
        exc_return = tfm_spm_init();
        break;
    case TFM_SVC_GET_BOOT_DATA:
        tfm_core_get_boot_data_handler(svc_args);
        break;
    case TFM_SVC_PSA_FRAMEWORK_VERSION:
        svc_args[0] = tfm_spm_psa_framework_version();
        break;
    case TFM_SVC_PSA_VERSION:
        svc_args[0] = tfm_spm_psa_version(svc_args, ns_caller);
        break;
    case TFM_SVC_PSA_CONNECT:
        svc_args[0] = tfm_spm_psa_connect(svc_args, ns_caller);
        break;
    case TFM_SVC_PSA_CALL:
        svc_args[0] = tfm_spm_psa_call(svc_args, ns_caller, exc_return);
        break;
    case TFM_SVC_PSA_CLOSE:
        tfm_spm_psa_close(svc_args, ns_caller);
        break;
    case TFM_SVC_PSA_WAIT:
        svc_args[0] = tfm_spm_psa_wait(svc_args);
        break;
    case TFM_SVC_PSA_GET:
        svc_args[0] = tfm_spm_psa_get(svc_args);
        break;
    case TFM_SVC_PSA_SET_RHANDLE:
        tfm_spm_psa_set_rhandle(svc_args);
        break;
    case TFM_SVC_PSA_READ:
        svc_args[0] = tfm_spm_psa_read(svc_args);
        break;
    case TFM_SVC_PSA_SKIP:
        svc_args[0] = tfm_spm_psa_skip(svc_args);
        break;
    case TFM_SVC_PSA_WRITE:
        tfm_spm_psa_write(svc_args);
        break;
    case TFM_SVC_PSA_REPLY:
        tfm_spm_psa_reply(svc_args);
        break;
    case TFM_SVC_PSA_NOTIFY:
        tfm_spm_psa_notify(svc_args);
        break;
    case TFM_SVC_PSA_CLEAR:
        tfm_spm_psa_clear();
        break;
    case TFM_SVC_PSA_EOI:
        tfm_spm_psa_eoi(svc_args);
        break;
    case TFM_SVC_PSA_PANIC:
        tfm_spm_psa_panic();
        break;
    case TFM_SVC_SPM_REQUEST:
        tfm_spm_request_handler((const struct tfm_state_context_t *)svc_args);
        break;
    case TFM_SVC_PSA_LIFECYCLE:
        svc_args[0] = tfm_spm_get_lifecycle_state();
        break;
    case TFM_SVC_PSA_IRQ_ENABLE:
        tfm_spm_irq_enable(svc_args);
        break;
    case TFM_SVC_PSA_IRQ_DISABLE:
        svc_args[0] = tfm_spm_irq_disable(svc_args);
        break;
#if (TFM_SPM_LOG_LEVEL > TFM_SPM_LOG_LEVEL_SILENCE)
    case TFM_SVC_OUTPUT_UNPRIV_STRING:
        svc_args[0] = tfm_hal_output_spm_log((const char *)svc_args[0],
                                             svc_args[1]);
#endif
    default:
#ifdef PLATFORM_SVC_HANDLERS
        svc_args[0] = (platform_svc_handlers(svc_num, svc_args, lr));
#else
        ERROR_MSG("Unknown SVC number requested!");
        svc_args[0] = PSA_ERROR_GENERIC_ERROR;
#endif
        break;
    }

    return exc_return;
}

__attribute__ ((naked)) void tfm_core_handler_mode(void)
{
    __ASM volatile("SVC %0           \n"
                   "BX LR            \n"
                   : : "I" (TFM_SVC_HANDLER_MODE));
}

void tfm_access_violation_handler(void)
{
    while (1) {
        ;
    }
}
