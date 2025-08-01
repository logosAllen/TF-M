/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __BOOT_MEASUREMENT_H__
#define __BOOT_MEASUREMENT_H__

#include "stdint.h"

enum boot_measurement_slot_t {
    BOOT_MEASUREMENT_SLOT_BL2,
    BOOT_MEASUREMENT_SLOT_RT_0,
    BOOT_MEASUREMENT_SLOT_RT_1,
    BOOT_MEASUREMENT_SLOT_RT_2,
    BOOT_MEASUREMENT_SLOT_MAX = 32,
    BOOT_MEASUREMENT_SLOT_MAX_THEORETICAL = 63  /* Slot index is stored in
                                                 * 6 bits in the shared
                                                 * memory area.
                                                 */
};

int init_pcr_index_for_boot_measurement(void);

int8_t get_pcr_index_for_boot_measurement(uint8_t slot);

#endif /* __BOOT_MEASUREMENT_H__ */
