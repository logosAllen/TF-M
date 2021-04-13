/*
 * Copyright (c) 2018-2020, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_SVCALLS_H__
#define __TFM_SVCALLS_H__

#include <stdint.h>

/**
 * \brief Gets SVC arguments
 *
 * \param[in] msp               MSP at SVCall entry.
 * \param[in] psp               PSP at SVCall entry.
 * \param[in] exc_return        EXC_RETURN value of the SVC.
 *
 * \returns                     The SVC argument list.
 */
uint32_t* tfm_core_get_svc_args(uint32_t *msp, uint32_t *psp,
                                uint32_t exc_return);

/**
 * \brief The C source of SVCall handlers
 *
 * \param[in] svc_args          The argument list of the SVC, 4 at maximum.
 * \param[in] svc_number        The SVC number
 * \param[in] exc_return        EXC_RETURN value of the SVC.
 *
 * \returns                     EXC_RETURN value indicates where to return.
 */
uint32_t tfm_core_svc_handler(uint32_t *svc_args, uint8_t svc_number,
                              uint32_t exc_return);

#endif
