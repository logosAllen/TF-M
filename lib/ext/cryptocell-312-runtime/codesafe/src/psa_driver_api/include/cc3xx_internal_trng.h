/*
 * Copyright (c) 2001-2019, Arm Limited and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause OR Arm’s non-OSI source license
 */

#ifndef CC3XX_PSA_DRIVER_TRNG_H
#define CC3XX_PSA_DRIVER_TRNG_H

#include "psa/crypto.h"

psa_status_t cc3xx_hardware_poll(unsigned char *output, size_t len,
                                 size_t *olen);

#endif /* CC3XX_PSA_DRIVER_TRNG_H */