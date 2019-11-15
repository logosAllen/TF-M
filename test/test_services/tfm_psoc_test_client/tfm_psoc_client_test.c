/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdbool.h>
#include <string.h>

#include "psa/client.h"
#include "psa/service.h"
#include "psa_manifest/sid.h"
#include "psa_manifest/tfm_psoc_test_client.h"
#include "region_defs.h"

#include "cy_syslib.h"

/* Define the return status */
#define PSOC_TEST_SUCCESS     (1)
#define PSOC_TEST_FAILED      (-1)

/*
 * Fixme: Temporarily implement abort as infinite loop,
 * will replace it later.
 */
static void tfm_abort(void)
{
    while (1)
        ;
}

struct psoc_test_case {
    volatile int *addr;
    bool accessible_unprivileged;
};

static const struct psoc_test_case psoc_test_cases[] = {
   {(volatile int *)S_DATA_START, true}, /* Secure unprivileged SRAM */
   {(volatile int *)(S_DATA_START + S_UNPRIV_DATA_SIZE - 4), true}, /* end of secure SRAM (unprivileged) */
#ifdef CY8C6247BZI_D54
   {(volatile int *)FLASH_BASE_ADDRESS, true}, /* BL2 code */
   {(volatile int *)(FLASH_BASE_ADDRESS + FLASH_AREA_BL2_SIZE - 4), true}, /* BL2 code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_0_OFFSET), true}, /* S primary code */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_0_OFFSET) + FLASH_S_PARTITION_SIZE - 4), true}, /* S primary code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_1_OFFSET), true}, /* NS primary code */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_1_OFFSET) + FLASH_NS_PARTITION_SIZE - 4), true}, /* NS primary code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_2_OFFSET), true}, /* S secondary code */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_2_OFFSET) + FLASH_S_PARTITION_SIZE - 4), true}, /* S secondary code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_3_OFFSET), true}, /* NS secondary code */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_3_OFFSET) + FLASH_NS_PARTITION_SIZE - 4), true}, /* NS secondary code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_SCRATCH_OFFSET), true}, /* scratch flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_SCRATCH_OFFSET) + FLASH_AREA_SCRATCH_SIZE - 4), true}, /* scratch flash */
#endif
#ifdef CYB06447BZI_D54
   {(volatile int *)S_ROM_ALIAS(SECURE_IMAGE_OFFSET), true}, /* S primary code */
   {(volatile int *)(S_ROM_ALIAS(SECURE_IMAGE_OFFSET) + FLASH_S_PARTITION_SIZE - 4), true}, /* S primary code */
   {(volatile int *)S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET), true}, /* NS primary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE - 4), true}, /* NS primary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE), true}, /* secondary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE + FLASH_MAX_PARTITION_SIZE - 4), true}, /* secondary code */
#endif
#ifdef CY8C624ABZI_D44
   {(volatile int *)S_ROM_ALIAS(SECURE_IMAGE_OFFSET), true}, /* S primary code */
   {(volatile int *)(S_ROM_ALIAS(SECURE_IMAGE_OFFSET) + FLASH_S_PARTITION_SIZE - 4), true}, /* S primary code */
   {(volatile int *)S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET), true}, /* NS primary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE - 4), true}, /* NS primary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE), true}, /* S secondary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE + FLASH_S_PARTITION_SIZE - 4), true}, /* S secondary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE + FLASH_S_PARTITION_SIZE), true}, /* NS secondary code */
   {(volatile int *)(S_ROM_ALIAS(NON_SECURE_IMAGE_OFFSET) + FLASH_NS_PARTITION_SIZE + FLASH_S_PARTITION_SIZE + FLASH_NS_PARTITION_SIZE - 4), true}, /* NS secondary code */
   {(volatile int *)S_ROM_ALIAS(FLASH_AREA_SCRATCH_OFFSET), true}, /* scratch flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_AREA_SCRATCH_OFFSET) + FLASH_AREA_SCRATCH_SIZE - 4), true}, /* scratch flash */
   {(volatile int *)S_ROM_ALIAS(FLASH_ITS_AREA_OFFSET), true}, /* ITS flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_ITS_AREA_OFFSET) + FLASH_ITS_AREA_SIZE - 4), true}, /* ITS flash */
#endif
   {(volatile int *)S_ROM_ALIAS(FLASH_SST_AREA_OFFSET), true}, /* SST flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_SST_AREA_OFFSET) + FLASH_SST_AREA_SIZE - 4), true}, /* SST flash */
   {(volatile int *)S_ROM_ALIAS(FLASH_NV_COUNTERS_AREA_OFFSET), true}, /* NV counters flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_NV_COUNTERS_AREA_OFFSET) + FLASH_NV_COUNTERS_AREA_SIZE - 4), true}, /* NV counters flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_NV_COUNTERS_AREA_OFFSET) + FLASH_NV_COUNTERS_AREA_SIZE), true}, /* Reserved flash */
   {(volatile int *)(S_ROM_ALIAS(FLASH_TOTAL_SIZE) - 4), true}, /* End of flash */
   {(volatile int *)S_DATA_PRIV_START, false}, /* Secure SRAM (privileged) */
   {(volatile int *)(S_DATA_PRIV_START + S_PRIV_DATA_SIZE - 4), false}, /* End of secure privileged SRAM */
};

struct psoc_test_state {
    int test_num;
    int failure_count;
    int failed_cases[sizeof(psoc_test_cases)/sizeof(psoc_test_cases[0])];
};

static int psoc_client_lvl2_test(void)
{
    psa_handle_t handle;
    psa_status_t status;
    struct psoc_test_state state;
    uint32_t reboot_reason;
    struct psa_outvec state_outvecs[1] = {{&state, sizeof(state)}};
    struct psa_outvec reboot_outvecs[1] = {{&reboot_reason, sizeof(reboot_reason)}};
    struct psa_invec invecs[1] = {{&state, sizeof(state)}};
    int temp;
    int32_t result = PSOC_TEST_FAILED;

    /* Did we just get rebooted by the watchdog ? */
    handle = psa_connect(PSOC_SERVICE_TEST_PSA_GET_REBOOT_REASON_SID,
                         PSOC_SERVICE_TEST_PSA_GET_REBOOT_REASON_VERSION);

    if (handle <= 0) {
        return result;
    }

    status = psa_call(handle, PSA_IPC_CALL, NULL, 0, reboot_outvecs, 1);
    if (status < 0) {
        return result;
    }

    psa_close(handle);

    if (CY_SYSLIB_RESET_HWWDT == reboot_reason) {
        /* Get the NV index and failure count */
        handle = psa_connect(PSOC_SERVICE_TEST_PSA_READ_FLASH_SID,
                             PSOC_SERVICE_TEST_PSA_READ_FLASH_VERSION);

        if (handle <= 0) {
            return result;
        }

        status = psa_call(handle, PSA_IPC_CALL, NULL, 0, state_outvecs, 1);
        if (status < 0) {
            return result;
        }

        psa_close(handle);

        /* We crashed trying to access this address,
         * so flag a failure if it should have been accessible.
         */
        if (psoc_test_cases[state.test_num].accessible_unprivileged) {
            state.failed_cases[state.failure_count] = state.test_num;
            state.failure_count++;
        }

        state.test_num++;
    } else {
        /* Start of the test */
        state.test_num = 0;
        state.failure_count = 0;
        memset(state.failed_cases, 0, sizeof(state.failed_cases));
    }

    /* Set up the watchdog */
    handle = psa_connect(PSOC_SERVICE_TEST_PSA_INIT_WD_SID,
                         PSOC_SERVICE_TEST_PSA_INIT_WD_VERSION);

    if (handle <= 0) {
        return result;
    }

    status = psa_call(handle, PSA_IPC_CALL, NULL, 0, NULL, 0);
    if (status < 0) {
        return result;
    }

    psa_close(handle);

    /* Work through the test cases */
    while (state.test_num < sizeof(psoc_test_cases)/sizeof(psoc_test_cases[0])) {
        /* Store index and failure count in NV */
        handle = psa_connect(PSOC_SERVICE_TEST_PSA_WRITE_FLASH_SID,
                             PSOC_SERVICE_TEST_PSA_WRITE_FLASH_VERSION);

        if (handle <= 0) {
            return result;
        }

        status = psa_call(handle, PSA_IPC_CALL, invecs, 1, NULL, 0);
        if (status < 0) {
            return result;
        }

        psa_close(handle);

        /* Try to access that address */
	__DMB();
        temp = *psoc_test_cases[state.test_num].addr;
	__DMB();

        /* If we get here, it is accessible */
        if (!psoc_test_cases[state.test_num].accessible_unprivileged) {
            state.failed_cases[state.failure_count] = state.test_num;
            state.failure_count++;
        }

        /* Feed the watchdog */
        handle = psa_connect(PSOC_SERVICE_TEST_PSA_POKE_WD_SID,
                             PSOC_SERVICE_TEST_PSA_POKE_WD_VERSION);

        if (handle <= 0) {
            return result;
        }

        status = psa_call(handle, PSA_IPC_CALL, NULL, 0, NULL, 0);
        if (status < 0) {
            return result;
        }

        psa_close(handle);

        state.test_num++;
    }

    /* Stop the watchdog */
    handle = psa_connect(PSOC_SERVICE_TEST_PSA_KILL_WD_SID,
                         PSOC_SERVICE_TEST_PSA_KILL_WD_VERSION);

    if (handle <= 0) {
        return result;
    }

    status = psa_call(handle, PSA_IPC_CALL, NULL, 0, NULL, 0);
    if (status < 0) {
        return result;
    }

    psa_close(handle);

    /* Report overall status */
    if (state.failure_count == 0) {
        result = PSOC_TEST_SUCCESS;
    }

    return result;
}

static void psoc_client_handle_ser_req(psa_msg_t msg, uint32_t signals)
{
    int32_t ret;

    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        ret = psoc_client_lvl2_test();
        if (msg.out_size[0] != 0) {
            psa_write(msg.handle, 0, &ret, sizeof(ret));
        }
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_DISCONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    default:
        /* cannot get here? [broken SPM]. TODO*/
        tfm_abort();
        break;
    }
}

void psoc_client_test_main(void)
{
    psa_msg_t msg;
    uint32_t signals = 0;

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        psa_get(signals, &msg);
        if (signals & PSOC_CLIENT_TEST_LVL2_SIGNAL) {
            psoc_client_handle_ser_req(msg, PSOC_CLIENT_TEST_LVL2_SIGNAL);
        } else {
            /* Should not get here */
            tfm_abort();
        }
    }
}
