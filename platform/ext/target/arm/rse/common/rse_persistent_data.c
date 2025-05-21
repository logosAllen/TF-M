/*
 * SPDX-License-Identifier: BSD-3-Clause
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 */

#include "rse_persistent_data.h"

#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include "region_defs.h"

#define GP_AON_0_REG_ADDR (OTP_WRAPPER_BASE_S + 0x8)

/*
 * Magic value used to check if the persistent region is initialized.
 *
 * This can also be used to avoid versioning issues. If a change is made to the
 * struct that would break compatibility with older ROMs then the magic value
 * can be changed to make it clear that it is no longer compatible with old
 * ROMs.
 */
#define RSE_PERSISTENT_DATA_MAGIC 0xDA1ABA5E

static bool is_persistent_data_initialized(struct rse_persistent_data *persistent_data)
{
    return persistent_data->bl1_data.initialized_magic == RSE_PERSISTENT_DATA_MAGIC;
}

static void initialize_rse_persistent_data(struct rse_persistent_data *persistent_data)
{
    memset(persistent_data, 0, sizeof(struct rse_persistent_data));

    /* Setup required boot flags before setting magic so that they are
     * only setup once */
    SET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_staging_status, 0);
    SET_RSE_BOOT_FLAGS_PERSISTENT_DATA(provisioning_runtime_status, 0);

    persistent_data->bl1_data.initialized_magic = RSE_PERSISTENT_DATA_MAGIC;
}

void rse_setup_persistent_data(void)
{
    struct rse_persistent_data *rse_persistent_data;

    assert(sizeof(struct rse_persistent_data) <= PERSISTENT_DATA_SIZE);
    assert(PERSISTENT_DATA_BASE % __alignof__(struct rse_persistent_data) == 0);

    rse_persistent_data = rse_get_persistent_data();

    /*
     * If initialization magic is wrong then assume the persistent data is not
     * initialized or corrupted so initialize the persistent data to 0.
     */
    if (!is_persistent_data_initialized(rse_persistent_data)) {
        initialize_rse_persistent_data(rse_persistent_data);
    }
}

struct rse_persistent_data *rse_get_persistent_data(void)
{
    return (struct rse_persistent_data *)PERSISTENT_DATA_BASE;
}

static volatile uint32_t *get_boot_flags_pointer(void)
{
#if RSE_HAS_OTPW
    assert(sizeof(struct rse_boot_flags_persistent_data) <= (sizeof(uint32_t) * 2));

    return (volatile uint32_t *)(GP_AON_0_REG_ADDR);
#else
    volatile uint32_t *ptr;

    ptr = (volatile uint32_t *)(RSE_PERSISTENT_DATA + 1);

    assert((uintptr_t)ptr + sizeof(struct rse_boot_flags_persistent_data) <=
           PERSISTENT_DATA_BASE + PERSISTENT_DATA_SIZE);
    assert((uintptr_t)ptr % __alignof__(struct rse_boot_flags_persistent_data) == 0);

    return ptr;
#endif
}

struct rse_boot_flags_persistent_data rse_get_boot_flags_persistent_data(void)
{
    return *(volatile struct rse_boot_flags_persistent_data *)get_boot_flags_pointer();
}

void rse_set_boot_flags_persistent_data(struct rse_boot_flags_persistent_data boot_flags)
{
    *(volatile struct rse_boot_flags_persistent_data *)get_boot_flags_pointer() = boot_flags;
}
