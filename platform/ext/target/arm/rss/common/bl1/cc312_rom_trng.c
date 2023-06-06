/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "trng.h"
#include "device_definition.h"
#include "cc3xx_rng.h"

int32_t bl1_trng_generate_random(uint8_t *output, size_t output_size)
{
    if (output_size == 0) {
        return 0;
    }

    if (output == NULL) {
        return -1;
    }

    return cc3xx_rng_get_random(output, output_size);
}

static inline void kmu_delay(void) {
    uint32_t foo;
    volatile uint32_t *p_delay_reg = (uint32_t *)(KMU_DEV_S.cfg->base + 0x538);

    foo = *p_delay_reg;
}


unsigned char fih_delay_random_uchar(void) {

    /* Since we have a hardware delay, perform it here and then return 0 */
    kmu_delay();
    return 0;
}
