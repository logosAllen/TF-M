/*
 * Copyright (c) 2021-2024, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_PAL_MUTEX_H
#define CC3XX_PAL_MUTEX_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    SYMMETRIC_ENGINE,
    PKE_ENGINE,
    TRNG
} cc3xx_pal_mutex_type;


#ifdef CC3XX_CONFIG_MUTEX_ENABLE
/**
 * @brief Locks the specified CC3XX PAL mutex.
 *
 * This function is used to acquire and lock a CC3XX PAL mutex of the specified type.
 * The PAL implementation is responsible for allocating the mutex for each type of mutex
 * in the cc3xx_pal_mutex_type enum.
 * The function will until the mutex is available and it will not timeout.
 * If an unknown mutex type is passed, the function should return without taking any action.
 *
 * @param mutex_type The type of CC3XX PAL mutex to lock.
 */
void cc3xx_pal_mutex_lock(cc3xx_pal_mutex_type mutex_type);

/**
 * @brief Unlocks the specified CC3XX PAL mutex.
 *
 * This function releases the lock on the CC3XX PAL mutex of the specified type.
 * The PAL implementation is responsible for allocating the mutex for each type of mutex
 * in the cc3xx_pal_mutex_type enum.
 * If an unknown mutex type is passed, the function should return without taking any action.
 *
 * @param mutex_type The type of CC3XX PAL mutex to unlock.
 */
void cc3xx_pal_mutex_unlock(cc3xx_pal_mutex_type mutex_type);

#define CC3XX_MUTEX_LOCK(pal_mutex)   do {cc3xx_pal_mutex_lock(pal_mutex);} while(0);
#define CC3XX_MUTEX_UNLOCK(pal_mutex) do {cc3xx_pal_mutex_unlock(pal_mutex);} while(0);
#else
#define CC3XX_MUTEX_LOCK(pal_mutex)
#define CC3XX_MUTEX_UNLOCK(pal_mutex)
#endif

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_PAL_MUTEX_H */
