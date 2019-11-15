/*
 * Copyright (c) 2019, Cypress Semiconductor Corporation
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdbool.h>
#include <stdio.h>

#include "psa/client.h"
#include "psa/service.h"
#include "psa_manifest/tfm_psoc_test_service.h"

#include "cy_sysclk.h"
#include "cy_syslib.h"
#include "cy_wdt.h"
#include "Driver_Flash.h"
#include "flash_layout.h"

extern ARM_DRIVER_FLASH FLASH_DEV_NAME;
/* Store test data in the unused flash just beyond the NV counters */
#define NV_COUNTERS_LIMIT MAX(FLASH_NV_COUNTERS_AREA_SIZE, FLASH_AREA_IMAGE_SECTOR_SIZE)
#define FLASH_LOC (FLASH_NV_COUNTERS_AREA_OFFSET + NV_COUNTERS_LIMIT)
/* Maximum number of uint32_t to store/retrieve */
#define BUFFER_SIZE 25
/* This test assumes that the unused space is the last thing in flash */
#if FLASH_LOC + BUFFER_SIZE > FLASH_TOTAL_SIZE
#error Not enough space in flash
#endif

/*
 * Fixme: Temporarily implement abort as infinite loop,
 * will replace it later.
 */
static void tfm_abort(void)
{
    while (1)
        ;
}

static void psoc_service_psa_init_psoc_wd(void)
{
    psa_msg_t msg;

    psa_get(PSOC_SERVICE_TEST_PSA_INIT_WD_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        Cy_WDT_Init();
        Cy_SysClk_IloEnable();
        Cy_WDT_Enable();
        Cy_WDT_Lock();
        printf("Enabled Watchdog\n");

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

static void psoc_service_psa_poke_psoc_wd(void)
{
    psa_msg_t msg;

    psa_get(PSOC_SERVICE_TEST_PSA_POKE_WD_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        Cy_WDT_ClearWatchdog();
        printf("Poked Watchdog\n");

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

static void psoc_service_psa_kill_psoc_wd(void)
{
    psa_msg_t msg;

    psa_get(PSOC_SERVICE_TEST_PSA_KILL_WD_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        Cy_WDT_Unlock();
        Cy_WDT_Disable();
        Cy_WDT_Lock();
        printf("Killed Watchdog\n");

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

static void psoc_service_psa_write_psoc_flash(void)
{
    psa_msg_t msg;
    psa_status_t r;
    uint32_t buffer[BUFFER_SIZE] = {};
    int32_t f_status;

    psa_get(PSOC_SERVICE_TEST_PSA_WRITE_FLASH_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        if (msg.in_size[0] > sizeof(buffer)) {
            r = PSA_ERROR_INSUFFICIENT_STORAGE;
        } else {
            r = PSA_SUCCESS;

            if (msg.in_size[0] != 0) {

                psa_read(msg.handle, 0, buffer,
                         msg.in_size[0]);

                /* Write the test status to flash */
                printf("Writing %d bytes to flash\n", msg.in_size[0]);
                for (int i=0; i < msg.in_size[0] / 4; i++) {
                    printf(" - buffer[%d] = %d\n", i, buffer[i]);
                }
                f_status = Driver_FLASH0.EraseSector(FLASH_LOC);
                f_status = Driver_FLASH0.ProgramData(FLASH_LOC, buffer, msg.in_size[0]);
            }
        }

        psa_reply(msg.handle, r);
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

static void psoc_service_psa_read_psoc_flash(void)
{
    psa_msg_t msg;
    psa_status_t r;
    uint32_t buffer[BUFFER_SIZE] = {};
    int32_t f_status;

    psa_get(PSOC_SERVICE_TEST_PSA_READ_FLASH_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        if (msg.out_size[0] > sizeof(buffer)) {
            /* This isn't actually a caller error, but this is only a test */
            r = PSA_ERROR_BUFFER_TOO_SMALL;
        } else {
            r = PSA_SUCCESS;

            if (msg.out_size[0] != 0) {

                /* Read the test status from flash */
                printf("Reading %d bytes from flash\n", msg.out_size[0]);
                f_status = Driver_FLASH0.ReadData(FLASH_LOC, buffer, msg.out_size[0]);
                for (int i=0; i < msg.out_size[0] / 4; i++) {
                    printf(" - buffer[%d] = %d\n", i, buffer[i]);
                }

                psa_write(msg.handle, 0, buffer,
                          msg.out_size[0]);
            }
        }

        psa_reply(msg.handle, r);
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

static void psoc_service_psa_get_psoc_reboot_reason(void)
{
    psa_msg_t msg;
    psa_status_t r;
    uint32_t reason;

    psa_get(PSOC_SERVICE_TEST_PSA_GET_REBOOT_REASON_SIGNAL, &msg);
    switch (msg.type) {
    case PSA_IPC_CONNECT:
        psa_reply(msg.handle, PSA_SUCCESS);
        break;
    case PSA_IPC_CALL:
        if (msg.in_size[0] > sizeof(reason)) {
            r = PSA_ERROR_BUFFER_TOO_SMALL;
        }
        if (msg.out_size[0] != 0) {

            /* Get the reboot reason */
            reason = Cy_SysLib_GetResetReason();

            printf("Reboot reason = %#x\n", reason);

            psa_write(msg.handle, 0, &reason,
                      sizeof(reason));

            r = PSA_SUCCESS;
        }

        psa_reply(msg.handle, r);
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

/* Test thread */
void psoc_service_test_main(void *param)
{
    uint32_t signals = 0;

    while (1) {
        signals = psa_wait(PSA_WAIT_ANY, PSA_BLOCK);
        if (signals & PSOC_SERVICE_TEST_PSA_INIT_WD_SIGNAL) {
            psoc_service_psa_init_psoc_wd();
        } else if (signals & PSOC_SERVICE_TEST_PSA_POKE_WD_SIGNAL) {
            psoc_service_psa_poke_psoc_wd();
        } else if (signals & PSOC_SERVICE_TEST_PSA_KILL_WD_SIGNAL) {
            psoc_service_psa_kill_psoc_wd();
        } else if (signals & PSOC_SERVICE_TEST_PSA_WRITE_FLASH_SIGNAL) {
            psoc_service_psa_write_psoc_flash();
        } else if (signals & PSOC_SERVICE_TEST_PSA_READ_FLASH_SIGNAL) {
            psoc_service_psa_read_psoc_flash();
        } else if (signals & PSOC_SERVICE_TEST_PSA_GET_REBOOT_REASON_SIGNAL) {
            psoc_service_psa_get_psoc_reboot_reason();
        } else {
            printf("%s() got unexpected signal. signals = %#x\n", __func__, signals);
            /* Should not get here */
            tfm_abort();
        }
    }
}
