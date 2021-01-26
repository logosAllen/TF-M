/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */
#ifndef __TFM_FF11M_PARTITION_SECURE_API_H__
#define __TFM_FF11M_PARTITION_SECURE_API_H__

#include <stdint.h>
#include "psa/error.h"
#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Makes a psa_call to the ff1.1 partition.
 *
 * \param[in] arg  Example parameter
 *
 * \return Returns error code as specified in \ref psa_status_t
 */
psa_status_t tfm_ffm11_partition_call(uint32_t arg);

#ifdef __cplusplus
}
#endif
#endif /* __TFM_FF11M_PARTITION_SECURE_API_H__ */
