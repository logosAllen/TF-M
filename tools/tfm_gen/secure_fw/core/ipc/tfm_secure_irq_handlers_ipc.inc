/*
 * Copyright (c) 2019, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*********** WARNING: This is an auto-generated file. Do not edit! ***********/

#include "psa_manifest/tfm_secure_storage.h"
#include "psa_manifest/tfm_internal_trusted_storage.h"
#include "psa_manifest/tfm_audit_logging.h"
#include "psa_manifest/tfm_crypto.h"
#include "psa_manifest/tfm_platform.h"
#include "psa_manifest/tfm_initial_attestation.h"
#include "psa_manifest/tfm_test_core.h"
#include "psa_manifest/tfm_test_core_2.h"
#include "psa_manifest/tfm_test_client_service.h"
#include "psa_manifest/tfm_ipc_service_partition.h"
#include "psa_manifest/tfm_ipc_client_partition.h"
#include "psa_manifest/tfm_irq_test_service_1.h"
#include "psa_manifest/tfm_sst_test_service.h"
#include "psa_manifest/tfm_secure_client_2.h"
#include "psa_manifest/tfm_multi_core_test.h"
#include "cmsis_compiler.h"

/* Definitions of the signals of the IRQs (if any) */
const struct tfm_core_irq_signal_data_t tfm_core_irq_signals[] = {
#ifdef TFM_ENABLE_IRQ_TEST
    { TFM_IRQ_TEST_1, SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ, TFM_TIMER0_IRQ, 64 },
#endif /* TFM_ENABLE_IRQ_TEST */
};

const size_t tfm_core_irq_signals_count = sizeof(tfm_core_irq_signals) /
                                          sizeof(*tfm_core_irq_signals);

/* Definitions of privileged IRQ handlers (if any) */
#ifdef TFM_ENABLE_IRQ_TEST
void TFM_TIMER0_IRQ_Handler(void)
{
    __disable_irq();
    /* It is OK to call tfm_irq_handler directly from here, as we are already
     * in handler mode, and we will not be pre-empted as we disabled interrupts
     */
    tfm_irq_handler(TFM_IRQ_TEST_1, SPM_CORE_IRQ_TEST_1_SIGNAL_TIMER_0_IRQ, TFM_TIMER0_IRQ);
    __enable_irq();
}

#endif /* TFM_ENABLE_IRQ_TEST */

