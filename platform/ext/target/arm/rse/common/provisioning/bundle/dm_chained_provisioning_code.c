/*
 * SPDX-FileCopyrightText: Copyright The TrustedFirmware-M Contributors
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include <string.h>
#include <stdint.h>

#include "region_defs.h"
#include "tfm_plat_defs.h"
#include "rse_provisioning_message.h"
#include "rse_provisioning_message_handler.h"
#include "rse_provisioning_rotpk.h"
#include "rse_provisioning_tci_key.h"
#include "cc3xx_drv.h"
#include "device_definition.h"
#include "tfm_log.h"
#include "rse_kmu_keys.h"

#ifndef TFM_DUMMY_PROVISIONING
extern const uint8_t pci_rotpk_x[];
extern const uint8_t pci_rotpk_y[];

extern const size_t pci_rotpk_x_len;
extern const size_t pci_rotpk_y_len;
#endif /* TFM_DUMMY_PROVISIONING */

/* For now, use the same key as in the main provisioning flow, but
 * note that there is no reason why this has to be the case. Any
 * key can be passed into provisioning_rotpk_set_key below
 * and it will be memcpyed into a buffer for use by the main
 * provisioning flow on the next reset
 */
static enum tfm_plat_err_t get_rotpk(uint32_t **public_key_x,
                                     size_t *public_key_x_size,
                                     uint32_t **public_key_y,
                                     size_t *public_key_y_size)
{
#ifdef TFM_DUMMY_PROVISIONING
    *public_key_x = (uint32_t *)tci_rotpk_x;
    *public_key_y = (uint32_t *)tci_rotpk_y;
    *public_key_x_size = tci_rotpk_x_len;
    *public_key_y_size = tci_rotpk_y_len;
#else
    enum lcm_tp_mode_t tp_mode;

    lcm_get_tp_mode(&LCM_DEV_S, &tp_mode);

    switch(tp_mode) {
    case LCM_TP_MODE_TCI:
        *public_key_x = (uint32_t *)tci_rotpk_x;
        *public_key_y = (uint32_t *)tci_rotpk_y;
        *public_key_x_size = tci_rotpk_x_len;
        *public_key_y_size = tci_rotpk_y_len;
        break;
    default:
        *public_key_x = (uint32_t *)pci_rotpk_x;
        *public_key_y = (uint32_t *)pci_rotpk_y;
        *public_key_x_size = pci_rotpk_x_len;
        *public_key_y_size = pci_rotpk_y_len;
    }
#endif /* TFM_DUMMY_PROVISIONING */

    return TFM_PLAT_ERR_SUCCESS;
}

__attribute__((section("DO_PROVISION"))) enum tfm_plat_err_t do_provision(void) {
    enum tfm_plat_err_t err;
    uint32_t *public_key_x, *public_key_y;
    size_t public_key_x_size, public_key_y_size;

    INFO("Setting key for next blob verification\n");

    err = get_rotpk(&public_key_x,
                    &public_key_x_size,
                    &public_key_y,
                    &public_key_y_size);
    if (err != TFM_PLAT_ERR_SUCCESS) {
        return err;
    }

    return provisioning_rotpk_set_key(public_key_x,
                                      public_key_x_size,
                                      public_key_y,
                                      public_key_y_size);
}
