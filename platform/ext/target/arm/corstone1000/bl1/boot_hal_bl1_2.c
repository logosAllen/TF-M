/*
 * Copyright (c) 2019-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdio.h>
#include "cmsis.h"
#include "region.h"
#include "boot_hal.h"
#include "Driver_Flash.h"
#include "flash_layout.h"
#include "fih.h"
#include "firewall.h"
#include "watchdog.h"
#include "mpu_config.h"
#include "tfm_plat_otp.h"
#include "tfm_plat_provisioning.h"
#include "fwu_agent.h"
#include "uart_stdout.h"
#include "region_defs.h"
#include "log.h"


#if defined(CRYPTO_HW_ACCELERATOR) || \
    defined(CRYPTO_HW_ACCELERATOR_OTP_PROVISIONING)
#include "crypto_hw.h"
#endif

/* Flash device name must be specified by target */
extern ARM_DRIVER_FLASH FLASH_DEV_NAME;

extern ARM_DRIVER_FLASH FLASH_DEV_NAME_SE_SECURE_FLASH;

REGION_DECLARE(Image$$, ER_DATA, $$Base)[];
REGION_DECLARE(Image$$, ARM_LIB_HEAP, $$ZI$$Limit)[];

#define HOST_ADDRESS_SPACE_BASE         0x00000000
#define HOST_SHARED_RAM_BASE            0x02000000
#define HOST_XNVM_BASE                  0x08000000
#define HOST_BASE_SYSTEM_CONTROL_BASE   0x1A010000
#define HOST_FIREWALL_BASE              0x1A800000
#define HOST_INT_APBCOM                 0x1B900000
#define HOST_FPGA_SCC_REGISTERS         0x40000000
#define HOST_AXI_QSPI_CTRL_REG_BASE     0x40050000
#define HOST_ETHERNET_CTRL_REG_BASE     0x40100000
#define HOST_USB_CTRL_REG_BASE          0x40200000

#define HOST_SE_SECURE_FLASH_BASE_FVP       0x60010000
#define HOST_AXI_QSPI_CTRL_REG_BASE_SE_SECURE_FLASH    0x60010000

#define HOST_DRAM_BASE                  0x80000000
#define HOST_DRAM_UEFI_CAPSULE          0x80000000

#define SE_MID                          0

#define CORSTONE1000_HOST_ADDRESS_SPACE_SIZE  0x80000000U



uint32_t bl1_image_get_flash_offset(uint32_t image_id)
{
    /* SE BL2 Offset is equal to bank offset as it is the first think in the Bank */
    uint32_t se_bl2_offset = 0;
    bl1_get_active_bl2_image(&se_bl2_offset);
    switch (image_id) {
        case 0:
            return se_bl2_offset;
        case 1:
            return se_bl2_offset + SE_BL2_PARTITION_SIZE;
        default:
            FIH_PANIC;
    }
}

int32_t boot_platform_init(void)
{
    int32_t result;
    uint32_t image_offset;

#if defined(TFM_BL1_LOGGING) || defined(TEST_BL1_1) || defined(TEST_BL1_2)
    stdio_init();
#endif /* defined(TFM_BL1_LOGGING) || defined(TEST_BL1_1) || defined(TEST_BL1_2) */


#ifdef CRYPTO_HW_ACCELERATOR
    result = crypto_hw_accelerator_init();
    if (result) {
        return 1;
    }
#endif /* CRYPTO_HW_ACCELERATOR */

    return 0;
}

int32_t boot_platform_post_init(void)
{
    int32_t result;
    result = FLASH_DEV_NAME.Initialize(NULL);
    if (result != ARM_DRIVER_OK) {
	return 1;
    }

    return 0;
}

void boot_platform_quit(struct boot_arm_vector_table *vt)
{
    /* Clang at O0, stores variables on the stack with SP relative addressing.
     * When manually set the SP then the place of reset vector is lost.
     * Static variables are stored in 'data' or 'bss' section, change of SP has
     * no effect on them.
     */
    static struct boot_arm_vector_table *vt_cpy;
    int32_t result;

#ifdef CRYPTO_HW_ACCELERATOR
    result = crypto_hw_accelerator_finish();
    if (result) {
        while (1);
    }

    (void)fih_delay_init();
#endif /* CRYPTO_HW_ACCELERATOR */


#if defined(TFM_BL1_LOGGING) || defined(TEST_BL1_1) || defined(TEST_BL1_2)
    stdio_uninit();
#endif /* defined(TFM_BL1_LOGGING) || defined(TEST_BL1_1) || defined(TEST_BL1_2) */

    result = FLASH_DEV_NAME.Uninitialize();
    if (result != ARM_DRIVER_OK) {
	return 1;
    }
    
    result = corstone1000_watchdog_reset_timer();
    if (result != ARM_DRIVER_OK) {
        while (1);
    }

    vt_cpy = vt;

    __set_MSP(vt->msp);
    __DSB();
    __ISB();

    boot_jump_to_next_image(vt_cpy->reset);
}
