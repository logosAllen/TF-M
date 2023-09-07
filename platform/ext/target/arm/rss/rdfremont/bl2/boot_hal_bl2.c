/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "boot_hal.h"

#include <string.h>

#include "bootutil/bootutil_log.h"
#include "device_definition.h"
#include "flash_map/flash_map.h"
#include "host_base_address.h"
#include "platform_base_address.h"
#include "platform_regs.h"

#ifdef CRYPTO_HW_ACCELERATOR
#include "crypto_hw.h"
#include "fih.h"
#endif /* CRYPTO_HW_ACCELERATOR */

int32_t boot_platform_post_init(void)
{
#ifdef CRYPTO_HW_ACCELERATOR
    int32_t result;

    result = crypto_hw_accelerator_init();
    if (result) {
        return 1;
    }

    (void)fih_delay_init();
#endif /* CRYPTO_HW_ACCELERATOR */

    return 0;
}

/*
 * ================================ Secure ====================================
 */

static int boot_platform_pre_load_secure()
{
    enum atu_error_t atu_err;

    /* Configure RSS ATU to access AP SRAM region for MHU Outband Msg Buffer */
    atu_err = atu_initialize_region(&ATU_DEV_S, HOST_AP_RSS_MAILBOX_ATU_ID,
            HOST_AP_RSS_MAILBOX_BASE_S, HOST_AP_RSS_MAILBOX_PHYS_BASE,
            HOST_AP_RSS_MAILBOX_ATU_SIZE);

    if (atu_err != ATU_ERR_NONE)
    {
        BOOT_LOG_ERR("BL2: Failed to map AP<->RSS MHU Outband msg region in ATU"
                ": error: %d", atu_err);
        return 1;
    }

    /*
     * Configure output bus attribute for the ATU region to set the PAS
     * security level of the atu region to ROOT access.
     */
    atu_err = set_axnsc(&ATU_DEV_S, ATU_ROBA_SET_1, HOST_AP_RSS_MAILBOX_ATU_ID);
    if (atu_err != ATU_ERR_NONE) {
        BOOT_LOG_ERR("BL2: Failed to set AP<->RSS MHU Outband msg region as "
                "root in ATU mapping: error: %d", atu_err);
        atu_uninitialize_region(&ATU_DEV_S, HOST_AP_RSS_MAILBOX_ATU_ID);
        return 1;
    }

    BOOT_LOG_INF("BL2: Mapped AP<->RSS MHU Outband msg region in ATU");
    return 0;
}

static int boot_platform_post_load_secure()
{
    return 0;
}

/*
 * ============================ Non-Secure ====================================
 */

static int boot_platform_pre_load_non_secure()
{
    return 0;
}

static int boot_platform_post_load_non_secure()
{
    return 0;
}

/*
 * ================================= VECTORS ==================================
 */

/*
 * Array of function pointers to call before each image is loaded indexed by
 * image id
 */
static int (*boot_platform_pre_load_vector[RSS_FIRMWARE_COUNT]) (void) = {
    [RSS_FIRMWARE_SECURE_ID]        = boot_platform_pre_load_secure,
#ifndef RSS_LOAD_NS_IMAGE
    [RSS_FIRMWARE_NON_SECURE_ID]    = boot_platform_pre_load_non_secure,
#endif /* RSS_LOAD_NS_IMAGE */
};

/*
 * Array of function pointers to call after each image is loaded indexed by
 * image id
 */
static int (*boot_platform_post_load_vector[RSS_FIRMWARE_COUNT]) (void) = {
    [RSS_FIRMWARE_SECURE_ID]        = boot_platform_post_load_secure,
#ifndef RSS_LOAD_NS_IMAGE
    [RSS_FIRMWARE_NON_SECURE_ID]    = boot_platform_post_load_non_secure,
#endif /* RSS_LOAD_NS_IMAGE */
};

/*
 * ============================== LOAD FUNCTIONS ==============================
 */

int boot_platform_pre_load(uint32_t image_id)
{
    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: no pre load for image %d", image_id);
        return 0;
    }

    return boot_platform_pre_load_vector[image_id]();
}

int boot_platform_post_load(uint32_t image_id)
{
    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: no post load for image %d", image_id);
        return 0;
    }

    return boot_platform_post_load_vector[image_id]();
}

bool boot_platform_should_load_image(uint32_t image_id)
{
#ifndef RSS_LOAD_NS_IMAGE
    if (image_id == RSS_FIRMWARE_NON_SECURE_ID) {
        return false;
    }
#endif /* RSS_LOAD_NS_IMAGE */

    if (image_id >= RSS_FIRMWARE_COUNT) {
        BOOT_LOG_WRN("BL2: Image %d beyond expected Firmware count: %d",
                image_id, RSS_FIRMWARE_COUNT);
        return false;
    }

    return true;
}
