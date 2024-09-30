/*
 * Copyright (c) 2024, The TrustedFirmware-M Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CC3XX_DCU_H
#define CC3XX_DCU_H

#include <stdint.h>
#include "cc3xx_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Applies the Host DCU enable bits specified through \a permissions_mask
 *        of length \a len on the DCU. The length must always be equal to 16,
 *        which is the entire size of the host_en array, i.e. it can't be partial
 *
 * @param[in] permissions_mask Array containing the permissions bits to be applied
 * @param[in] len              Length of the \a permissions_mask array
 *
 * @return cc3xx_err_t CC3XX_ERR_SUCESS or CC3XX_ERR_DCU_APPLY_FAILURE
 */
cc3xx_err_t cc3xx_dcu_apply_debug_permissions(uint8_t *permissions_mask, uint32_t len);

#ifdef __cplusplus
}
#endif

#endif /* CC3XX_DCU_H */
