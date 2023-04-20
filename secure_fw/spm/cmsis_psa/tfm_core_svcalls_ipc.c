/*
 * Copyright (c) 2017-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include "config_spm.h"
#include "memory_symbols.h"
#include "spm.h"
#include "svc_num.h"
#include "tfm_api.h"
#include "tfm_arch.h"
#include "tfm_core_trustzone.h"
#include "tfm_svcalls.h"
#include "utilities.h"
#include "load/spm_load_api.h"
#include "ffm/interrupt.h"
#include "ffm/tfm_boot_data.h"
#include "ffm/psa_api.h"
#include "tfm_hal_isolation.h"
#include "tfm_hal_spm_logdev.h"
#include "load/partition_defs.h"
#include "psa/client.h"
#include "tfm_hal_platform.h"

#ifdef PLATFORM_SVC_HANDLERS
extern int32_t platform_svc_handlers(uint8_t svc_num,
                                     uint32_t *ctx, uint32_t lr);
#endif

#if CONFIG_TFM_SPM_BACKEND_IPC == 1
typedef psa_status_t (*psa_api_svc_func_t)(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3);

static psa_api_svc_func_t psa_api_svc_func_table[] = {
    /* Client APIs */
    (psa_api_svc_func_t)tfm_spm_client_psa_framework_version,
    (psa_api_svc_func_t)tfm_spm_client_psa_version,
    (psa_api_svc_func_t)tfm_spm_client_psa_call,
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    (psa_api_svc_func_t)tfm_spm_client_psa_connect,
    (psa_api_svc_func_t)tfm_spm_client_psa_close,
#else /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
    NULL,
    NULL,
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
    /* Secure Partition APIs */
    (psa_api_svc_func_t)tfm_spm_partition_psa_wait,
    (psa_api_svc_func_t)tfm_spm_partition_psa_get,
#if CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1
    (psa_api_svc_func_t)tfm_spm_partition_psa_set_rhandle,
#else /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
    NULL,
#endif /* CONFIG_TFM_CONNECTION_BASED_SERVICE_API == 1 */
    (psa_api_svc_func_t)tfm_spm_partition_psa_read,
    (psa_api_svc_func_t)tfm_spm_partition_psa_skip,
    (psa_api_svc_func_t)tfm_spm_partition_psa_write,
    (psa_api_svc_func_t)tfm_spm_partition_psa_reply,
#if CONFIG_TFM_DOORBELL_API == 1
    (psa_api_svc_func_t)tfm_spm_partition_psa_notify,
    (psa_api_svc_func_t)tfm_spm_partition_psa_clear,
#else  /* CONFIG_TFM_DOORBELL_API == 1 */
    NULL,
    NULL,
#endif /* CONFIG_TFM_DOORBELL_API == 1 */
#if CONFIG_TFM_SLIH_API == 1
    (psa_api_svc_func_t)tfm_spm_partition_psa_eoi,
#else /* CONFIG_TFM_SLIH_API == 1 */
    NULL,
#endif /* CONFIG_TFM_SLIH_API == 1 */
    (psa_api_svc_func_t)tfm_spm_partition_psa_panic,
    (psa_api_svc_func_t)tfm_spm_get_lifecycle_state,
#if CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1
    (psa_api_svc_func_t)tfm_spm_partition_psa_irq_enable,
    (psa_api_svc_func_t)tfm_spm_partition_psa_irq_disable,
#else /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */
    NULL,
    NULL,
#endif /* CONFIG_TFM_FLIH_API == 1 || CONFIG_TFM_SLIH_API == 1 */
#if CONFIG_TFM_FLIH_API == 1
    (psa_api_svc_func_t)tfm_spm_partition_psa_reset_signal,
#else /* CONFIG_TFM_FLIH_API == 1 */
    NULL,
#endif /* CONFIG_TFM_FLIH_API == 1 */
};

static int32_t handle_psa_api_requests(uint8_t svc_num, uint32_t *ctx)
{
    psa_status_t status = PSA_SUCCESS;
    uint8_t svc_idx = svc_num & TFM_SVC_NUM_INDEX_MASK;
    psa_api_svc_func_t svc_func = NULL;

    if (svc_idx >= sizeof(psa_api_svc_func_table)) {
        SPMLOG_ERRMSG("Unknown PSA API SVC number requested!\r\n");
        return PSA_ERROR_GENERIC_ERROR;
    }

    svc_func = psa_api_svc_func_table[svc_idx];
    if (!svc_func) {
        return PSA_ERROR_GENERIC_ERROR;
    }
    status = svc_func(ctx[0], ctx[1], ctx[2], ctx[3]);

    spm_handle_programmer_errors(status);
    return status;
}
#endif

static uint32_t handle_spm_svc_requests(uint32_t svc_num, uint32_t exc_return,
                                        uint32_t *svc_args, uint32_t *msp)
{
    switch (svc_num) {
    case TFM_SVC_SPM_INIT:
        exc_return = tfm_spm_init();
        tfm_arch_check_msp_sealing();
        /* The following call does not return */
        tfm_arch_free_msp_and_exc_ret(SPM_BOOT_STACK_BOTTOM, exc_return);
        break;
    case TFM_SVC_GET_BOOT_DATA:
        tfm_core_get_boot_data_handler(svc_args);
        break;
#if (TFM_LVL != 1) && (CONFIG_TFM_FLIH_API == 1)
    case TFM_SVC_PREPARE_DEPRIV_FLIH:
        exc_return = tfm_flih_prepare_depriv_flih((struct partition_t *)svc_args[0],
                                                  (uintptr_t)svc_args[1]);
        break;
    case TFM_SVC_FLIH_FUNC_RETURN:
        exc_return = tfm_flih_return_to_isr(svc_args[0], (struct context_flih_ret_t *)msp);
        break;
#endif
#if TFM_SP_LOG_RAW_ENABLED
    case TFM_SVC_OUTPUT_UNPRIV_STRING:
        svc_args[0] = tfm_hal_output_spm_log((const char *)svc_args[0], svc_args[1]);
        break;
#endif
    default:
        SPMLOG_ERRMSG("Unknown SPM SVC requested!\r\n");
        svc_args[0] = PSA_ERROR_GENERIC_ERROR;
    }

    return exc_return;
}

uint32_t tfm_core_svc_handler(uint32_t *msp, uint32_t exc_return, uint32_t *psp)
{
    uint8_t svc_number = TFM_SVC_PSA_FRAMEWORK_VERSION;
    uint32_t *svc_args = msp;

    if ((exc_return & EXC_RETURN_MODE) && (exc_return & EXC_RETURN_SPSEL)) {
        /* Use PSP when both EXC_RETURN.MODE and EXC_RETURN.SPSEL are set */
        svc_args = psp;
    }

    if (is_return_secure_stack(exc_return)) {
        if (is_default_stacking_rules_apply(exc_return) == false) {
            /* In this case offset the svc_args and only use
             * the caller-saved registers
             */
            svc_args = &svc_args[10];
        }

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

    if (!!(exc_return & EXC_RETURN_MODE) == TFM_SVC_IS_HANDLER_MODE(svc_number)) {
        /* Mode of caller does match mode of the target SVC */
        tfm_core_panic();
    }

    if (!TFM_SVC_IS_PLATFORM(svc_number) && !TFM_SVC_IS_PSA_API(svc_number)) {
        /* SPM SVC */
        return handle_spm_svc_requests(svc_number, exc_return, svc_args, msp);
    }

#if CONFIG_TFM_SPM_BACKEND_IPC == 1
    if (!TFM_SVC_IS_PLATFORM(svc_number) && TFM_SVC_IS_PSA_API(svc_number)) {
        if (((uint32_t)&REGION_NAME(Image$$, ARM_LIB_STACK, $$ZI$$Limit) - (uint32_t)msp) > 0) {
            /* The Main Stack has contents, not calling from Partition thread */
            tfm_core_panic();
        }

        if (TFM_SVC_IS_HANDLER_MODE(svc_number)) {
            /* PSA APIs are not allowed to be called from Handler mode */
            tfm_core_panic();
        }

        svc_args[0] = handle_psa_api_requests(svc_number, svc_args);
        if (THRD_EXPECTING_SCHEDULE()) {
            tfm_arch_trigger_pendsv();
        }

        return exc_return;
    }
#endif

#ifdef PLATFORM_SVC_HANDLERS
    if (TFM_SVC_IS_PLATFORM(svc_number)) {
        svc_args[0] = (platform_svc_handlers(svc_number, ctx, lr));
        return exc_return;
    }
#endif

    SPMLOG_ERRMSG("Unknown SVC number requested!\r\n");
    svc_args[0] = PSA_ERROR_GENERIC_ERROR;

    return exc_return;
}

__attribute__ ((naked)) void tfm_core_handler_mode(void)
{
    __ASM volatile("SVC %0           \n"
                   "BX LR            \n"
                   : : "I" (TFM_SVC_SPM_INIT));
}
