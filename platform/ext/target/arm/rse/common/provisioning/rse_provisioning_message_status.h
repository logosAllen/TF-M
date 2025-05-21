/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef __RSE_PROVISIONING_MESSAGE_STATUS_H__
#define __RSE_PROVISIONING_MESSAGE_STATUS_H__

#include <assert.h>
#include <stdint.h>
#include "rse_persistent_data.h"

/**
 * @enum provisioning_staging_status
 * @brief Represents the type of blob currently staged.
 *
 * This enumeration defines the type of blob which is currently
 * staged in the standard SRAM staging area
 *
 * @var PROVISIONING_STAGING_STATUS_NO_MESSAGE
 * Indicates that there is no message present.
 *
 * @var PROVISIONING_STAGING_STATUS_BL1_1_MESSAGE
 * Indicates a message staged by BL1_1.
 *
 * @var PROVISIONING_STAGING_STATUS_BL1_2_MESSAGE
 * Indicates a message staged by BL1_2.
 *
 * @var PROVISIONING_STAGING_STATUS_DM_CHAINED
 * Indicates a message staged by a DM chained provisioning blob.
 */
enum provisioning_staging_status {
    PROVISIONING_STAGING_STATUS_NO_MESSAGE,
    PROVISIONING_STAGING_STATUS_BL1_1_MESSAGE,
    PROVISIONING_STAGING_STATUS_BL1_2_MESSAGE,
    PROVISIONING_STAGING_STATUS_DM_CHAINED,
    PROVISIONING_STAGING_STATUS_MAX,
};

static inline enum provisioning_staging_status rse_get_provisioning_staging_status(void)
{
    uint32_t status = GET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_staging_status);

    assert(status < PROVISIONING_STAGING_STATUS_MAX);

    return (enum provisioning_staging_status)status;
}

static inline void rse_set_provisioning_staging_status(enum provisioning_staging_status value)
{
    /* Occupies 2 bit bitfield */
    assert((uint32_t)value <= ((2 << 1) - 1));

    SET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_staging_status,
                                       (enum provisioning_staging_status)value);
}

/**
 * @enum provisioning_runtime_status
 * @brief Indicates if there is currently a runtime blob staged
 *
 * This enumeration indicates whether or not the runtime currently
 * has a blob staged
 *
 * @var PROVISIONING_RUNTIME_STATUS_NO_MESSAGE
 * Indicates that there is no message present.
 *
 * @var PROVISIONING_RUNTIME_STATUS_RUNTIME_MESSAGE
 * Indicates a message staged by the runtime.
 */
enum provisioning_runtime_status {
    PROVISIONING_RUNTIME_STATUS_NO_MESSAGE,
    PROVISIONING_RUNTIME_STATUS_RUNTIME_MESSAGE,
    PROVISIONING_RUNTIME_STATUS_MAX,
};

static inline enum provisioning_runtime_status rse_get_provisioning_runtime_status(void)
{
    uint32_t status = GET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_runtime_status);

    assert(status < PROVISIONING_RUNTIME_STATUS_MAX);

    return (enum provisioning_runtime_status)status;
}

static inline void rse_set_provisioning_runtime_status(enum provisioning_runtime_status value)
{
    /* Occupies 1 bit bitfield */
    assert((uint32_t)value <= ((1 << 1) - 1));

    SET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_runtime_status,
                                       (enum provisioning_runtime_status)value);
}

#endif /* __RSE_PROVISIONING_MESSAGE_STATUS_H__ */
