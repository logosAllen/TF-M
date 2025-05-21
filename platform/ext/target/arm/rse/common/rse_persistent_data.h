/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */

#ifndef __RSE_PERSISTENT_DATA_H__
#define __RSE_PERSISTENT_DATA_H__

/*
 * The persistent data region is for information that is expected to persist
 * resets. This is not expected to have a value on a cold boot. This can be
 * used to communicate between resets such as when debug is enabled or whether
 * the last boot was successful.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "region_defs.h"

#define RSE_PERSISTENT_DATA (rse_get_persistent_data())

#define GET_RSE_BOOT_FLAGS_PERSISTENT_DATA(_field) (rse_get_boot_flags_persistent_data()._field)
#define SET_RSE_BOOT_FLAGS_PERSISTENT_DATA(_field, _value)                                \
    do {                                                                                  \
        struct rse_boot_flags_persistent_data tmp = rse_get_boot_flags_persistent_data(); \
        tmp._field = (_value);                                                            \
        rse_set_boot_flags_persistent_data(tmp);                                          \
    } while (0)

/*
 * Data in this struct is expected to persist until PoR resets it.
 * The values are stored in a different location to struct rse_persistent_data.
 * It is intended to be used only for boot specific flags and can only be
 * a maximum of 8 bytes in size
 */
struct rse_boot_flags_persistent_data {
    struct {
        uint32_t provisioning_staging_status : 2;
        uint32_t provisioning_runtime_status : 1;
    };
};

/* Data in this struct is expected to persist over multiple RSE cold resets */
struct rse_persistent_data {
    /* Data in this part of the struct is used by ROM */
    struct rse_bl1_persistent_data {
        /* Used to verify that the data has been initialized as expected */
        uint32_t initialized_magic;
        /* Provisioning blob buffer pointer */
        uint32_t *provisioning_blob_buf;
        size_t provisioning_blob_buf_size;
    } bl1_data;
    /* Data shared between bootloaders and runtime */
    struct rse_persistent_shared_data {
        uint32_t shared_boot_measurement[SHARED_BOOT_MEASUREMENT_SIZE / sizeof(uint32_t)];
        uint32_t runtime_to_boot_data[RUNTIME_SERVICE_TO_BOOT_SHARED_REGION_SIZE / sizeof(uint32_t)];
    } shared_data;
};

void rse_setup_persistent_data(void);

struct rse_persistent_data *rse_get_persistent_data(void);

struct rse_boot_flags_persistent_data rse_get_boot_flags_persistent_data(void);

void rse_set_boot_flags_persistent_data(struct rse_boot_flags_persistent_data boot_flags);

#endif /* __RSE_PERSISTENT_DATA_H__ */
