/*
 * Copyright (c) 2024, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/** \file cc3xx_misc.c
 *
 * This file contains the implementation of the error translation function from CC
 * to PSA status codes
 */

#include "cc3xx_misc.h"

psa_status_t cc3xx_to_psa_err(enum cc3xx_error err)
{
    if (err == CC3XX_ERR_SUCCESS) {
        return PSA_SUCCESS;
    }

    if (err == CC3XX_ERR_INVALID_TAG) {
        return PSA_ERROR_INVALID_SIGNATURE;
    }

    /* ToDo: Map from CC3XX to PSA */
    return PSA_ERROR_HARDWARE_FAILURE;
}
