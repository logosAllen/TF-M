/*
 * Copyright (c) 2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <stdint.h>
#ifdef CRYPTO_HW_ACCELERATOR
#include "crypto_hw.h"
#include "fih.h"
#endif /* CRYPTO_HW_ACCELERATOR */

#include "bootutil/bootutil_log.h"
#include "microsecond_timer.h"
#include "psa_adac_platform.h"

static uint8_t rotpk_p256[] = {
  0xf4, 0x0c, 0x8f, 0xbf, 0x12, 0xdb, 0x78, 0x2a, 0xfd, 0xf4, 0x75, 0x96, 0x6a, 0x06, 0x82, 0x36,
  0xe0, 0x32, 0xab, 0x80, 0xd1, 0xb7, 0xf1, 0xbc, 0x9f, 0xe7, 0xd8, 0x7a, 0x88, 0xcb, 0x26, 0xd0
};
static size_t rotpk_p256_len = 32;

int32_t boot_platform_post_init(void)
{
    int32_t result;
#ifdef CRYPTO_HW_ACCELERATOR

    result = crypto_hw_accelerator_init();
    if (result) {
        return 1;
    }

    (void)fih_delay_init();
#endif /* CRYPTO_HW_ACCELERATOR */

    microsecond_timer_init();
    result = tfm_to_psa_adac_musca_b1_secure_debug(rotpk_p256, rotpk_p256_len);
    BOOT_LOG_INF("%s: musca b1 secure_debug is a %s.\r\n", __func__,
            (result == 0) ? "success" : "failure");

    return 0;
}
