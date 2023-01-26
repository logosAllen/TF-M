/*
 * Copyright (c) 2021-2023, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cc3xx_init.h"

#include "cc3xx_reg_defs.h"

cc3xx_err_t cc3xx_init(struct cc3xx_dev_t *dev)
{
    struct _cc3xx_reg_map_t *p_cc3xx = (struct _cc3xx_reg_map_t *)dev->cfg->base;

    /* Configure entire system to litte endian */
    p_cc3xx->host_rgf.host_rgf_endian = 0x0U;

    /* Disable the DFA countermeasures since they're unsupported, and lock the
     * config option.
     */
    p_cc3xx->ao.host_ao_lock_bits &= ~(0b1U << 7);
    p_cc3xx->ao.host_ao_lock_bits |= 0b1U << 8;
    p_cc3xx->aes.aes_dfa_is_on = 0b0U;

    /* Set AHB to secure */
    p_cc3xx->ahb.ahbm_hnonsec = 0b00U;

    return CC3XX_ERR_SUCCESS;
}

cc3xx_err_t cc3xx_finish(struct cc3xx_dev_t *dev)
{
    return CC3XX_ERR_SUCCESS;
}
