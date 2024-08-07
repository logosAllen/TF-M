
/*
 * Copyright (c) 2021-2024, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_pal_mutex.h"
#include <zephyr/kernel.h>

K_MUTEX_DEFINE(cc3xx_sym_engine_mutex);
K_MUTEX_DEFINE(cc3xx_pke_engine_mutex);
K_MUTEX_DEFINE(cc3xx_trng_engine_mutex);

void cc3xx_pal_mutex_lock(cc3xx_pal_mutex_type mutex_type){
        switch (mutex_type)
        {
        case SYMMETRIC_ENGINE:
            k_mutex_lock(&cc3xx_sym_engine_mutex, K_FOREVER);
            break;
        case PKE_ENGINE:
            k_mutex_lock(&cc3xx_pke_engine_mutex, K_FOREVER);
            break;
        case TRNG:
            k_mutex_lock(&cc3xx_trng_engine_mutex, K_FOREVER);
            break;
        default:
                break;
        }
}

void cc3xx_pal_mutex_unlock(cc3xx_pal_mutex_type mutex_type){
        switch (mutex_type)
        {
        case SYMMETRIC_ENGINE:
            k_mutex_lock(&cc3xx_sym_engine_mutex, K_FOREVER);
            break;
        case PKE_ENGINE:
            k_mutex_lock(&cc3xx_pke_engine_mutex, K_FOREVER);
            break;
        case TRNG:
            k_mutex_lock(&cc3xx_trng_engine_mutex, K_FOREVER);
            break;
        default:
                break;
        }
}